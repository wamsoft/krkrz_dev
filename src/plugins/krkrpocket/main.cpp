// krkrpocket: PocketJS (QuickJS + Rust コア) の UI を吉里吉里Z のレイヤに描く試作プラグイン
//
// 構成:
//   - PocketJS の組み込みはエンジン共通部 kzpocket (kzpocket::PocketView) に任せる。ランタイムの組み立て・
//     CPU 版のラスタ・入力・"pocket.overlay" サービス (JSON 1 行のチャネル)・GPU 版の描画部はそちら
//   - このプラグインが持つのは吉里吉里Z 固有の部分だけ:
//       TJS のクラス (PocketUI)、.pkb をストレージから読む、flush された矩形をレイヤの画素へ写して Layer.update、
//       文字 (PocketText = glyphware。kzpocket::TextSource を実装)、ログ、GPU 版の関数表 (TVPGpuGetHostApi)
//
// TJS:
//   var ui = new PocketUI(layer, "hello.pkb", ""); // layer は事前に表示サイズへ合わせておく
//                                                  // 第 3 引数は文字に使うフォント (カンマ区切り、"" で既定)
//   ui.setPointer(x, y, down);                    // レイヤ座標 (論理 px)
//   ui.buttons = mask;                            // PocketUI.BUTTON_* の論理和
//   ui.post(jsonText);                            // UI へ 1 行送る (state などは呼び側が JSON 化)
//   ui.tick();                                    // 1 フレーム進めて描く (Continuous ハンドラなどから)
//   var line = ui.receive();                      // UI から届いたコマンド 1 行 (無ければ void)
//   invalidate ui;
//
// GPU モード (本体が KRKRZ_CANVAS_GPU のビルド。SDL_GPU) では、DrawList を 2D メッシュとして Canvas へ描ける:
//   var ui = new PocketUI(null, "hello.pkb", "");  // layer に null を渡すと CPU のラスタは動かさず GPU 版だけで描く
//   ui.gpuRecord = true;                           // layer を渡したうえで GPU 版も使うとき (作った直後、最初の tick より前に)
//   ui.drawGPU(x, y, scale);                       // Canvas の描画中 (DrawDevice の onDraw) に呼ぶ。scale 倍で描く
//   PocketUI.isGpuAvailable()                      // GPU モードの本体か
// GPU 版は本体の kzgpu の関数表 (TVPGpuGetHostApi) を使うので、それを持たない本体では使えない。
// そのため GPU 版は明示したときだけ動かす (既定は CPU 版だけ)

#include "ncbind.hpp"
#include "krkrz_log.h"

#include <kzpocket/PocketView.h>
#include <kzpocket/PocketGpu.h>
#include "pocket_profile.h"
#include "PocketText.h"
#include "PocketUtf.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// 本体の GPU (kzgpu の純 C 関数表)。GPU モードでない本体、表の口が無い古い本体では nullptr
static const kzgpu_host_api *PocketKrkrzGpuApi() {
#ifdef TVP_HAS_GPU_MESH2D_API
	try {
		const kzgpu_host_api *api = (const kzgpu_host_api *)TVPGpuGetHostApi();
		return kzpocket::PocketView::GpuUsable(api) ? api : nullptr;
	} catch (...) {
		return nullptr;   // 古い本体 (TVPGpuGetHostApi が無い)
	}
#else
	return nullptr;
#endif
}

// kzpocket のログ → 吉里吉里のログ
static void PocketKrkrzLog(int level, const char *message) {
	ttstr line = PocketUtf8ToTtstr(message);
	// 0 = 致命, 1 = 重要, 2 以上 = 通常 (途中経過なので既定では出さない)
	if (level <= 0) KRKRZ_LOG_ERROR(line);
	else if (level == 1) KRKRZ_LOG_WARNING(line);
	else KRKRZ_LOG_DEBUG(line);
}

class PocketUI {
public:
	enum {
		BUTTON_SELECT = POCKET_BUTTON_SELECT,
		BUTTON_START = POCKET_BUTTON_START,
		BUTTON_UP = POCKET_BUTTON_UP,
		BUTTON_RIGHT = POCKET_BUTTON_RIGHT,
		BUTTON_DOWN = POCKET_BUTTON_DOWN,
		BUTTON_LEFT = POCKET_BUTTON_LEFT,
		BUTTON_CIRCLE = POCKET_BUTTON_CIRCLE,
		BUTTON_CROSS = POCKET_BUTTON_CROSS,
	};

	PocketUI(tTJSVariant layer, ttstr storage, ttstr fontNames)
		: layerObj(layer.Type() == tvtObject ? layer.AsObjectNoAddRef() : nullptr), text(new PocketText(fontNames)) {
		kzpocket::SetLogFunc(&PocketKrkrzLog);
		const kzgpu_host_api *gpuApi = nullptr;
		if (!layerObj) {
			gpuApi = PocketKrkrzGpuApi();
			if (!gpuApi) TVPThrowExceptionMessage(TJS_W("PocketUI: layer object required (GPU mode not available)"));
		}
		std::vector<uint8_t> package = LoadPackage(storage);
		kzpocket::PocketView::FlushFunc flush;
		if (layerObj) flush = [this](int x, int y, int w, int h, const uint8_t *pixels, size_t stride) { CopyToLayer(x, y, w, h, pixels, stride); };
		try {
			view.reset(new kzpocket::PocketView(KZPOCKET_PROFILE(pocket_profile), text.get(), std::move(package), std::move(flush), gpuApi));
		} catch (const std::exception &e) {
			TVPThrowExceptionMessage(PocketUtf8ToTtstr(e.what()).c_str());
		}
		if (layerObj) layerObj->AddRef();
	}

	~PocketUI() {
		view.reset();
		if (layerObj) layerObj->Release();
	}

	void setPointer(double x, double y, bool down) { view->SetPointer((float)x, (float)y, down); }
	void setButtons(tjs_int mask) { view->SetButtons((uint32_t)mask); }
	tjs_int getButtons() const { return (tjs_int)view->Buttons(); }
	void post(ttstr line) { view->Post(PocketTtstrToUtf8(line)); }

	tTJSVariant receive() {
		std::string line;
		if (!view->Receive(line)) return tTJSVariant();
		return tTJSVariant(PocketUtf8ToTtstr(line));
	}

	bool tick() { ticked = true; return view->Tick(); }

	// 透過 (背景を塗らずにゲーム画面へ重ねる)。最初の tick より前に決める。
	// レイヤを渡しているときは、そのレイヤの type を ltAddAlpha (前乗算アルファ) にする
	bool getTransparent() const { return view->Transparent(); }
	void setTransparent(bool on) {
		if (on == view->Transparent()) return;
		if (ticked) TVPThrowExceptionMessage(TJS_W("PocketUI: transparent must be set before the first tick"));
		view->SetTransparent(on);
		if (layerObj && on) {
			tTJSVariant lt;
			iTJSDispatch2 *global = TVPGetScriptDispatch();
			if (global) {
				if (TJS_SUCCEEDED(global->PropGet(0, TJS_W("ltAddAlpha"), nullptr, &lt, global)))
					layerObj->PropSet(0, TJS_W("type"), nullptr, &lt, layerObj);
				global->Release();
			}
		}
	}

	bool drawGPU(double x, double y, double scale) { return view->DrawGpu((float)x, (float)y, (float)scale); }
	static bool isGpuAvailable() { return (PocketKrkrzGpuApi() != nullptr); }
	// GPU 版へ命令を写すか (layer に null を渡したときは常に true)
	bool getGpuRecord() const { return view->Gpu() != nullptr; }
	void setGpuRecord(bool on) {
		if (on && !view->Gpu()) {
			if (!view->EnableGpu(PocketKrkrzGpuApi())) TVPThrowExceptionMessage(TJS_W("PocketUI: GPU mode not available"));
		} else if (!on && view->Gpu() && layerObj) {
			view->DisableGpu();
		}
	}
	// 直近の drawGPU の描画項目数・頂点数・描かなかった命令の数
	tjs_int getGpuItems() const { return view->Gpu() ? (tjs_int)view->Gpu()->lastItems : 0; }
	tjs_int getGpuVertices() const { return view->Gpu() ? (tjs_int)view->Gpu()->lastVertices : 0; }
	tjs_int getGpuSkipped() const { return view->Gpu() ? (tjs_int)view->Gpu()->lastSkipped : 0; }

	tjs_int getWidth() const { return (tjs_int)view->Width(); }
	tjs_int getHeight() const { return (tjs_int)view->Height(); }

private:
	iTJSDispatch2 *layerObj = nullptr;
	bool ticked = false;
	std::unique_ptr<PocketText> text;
	std::unique_ptr<kzpocket::PocketView> view;

	static std::vector<uint8_t> LoadPackage(const ttstr &storage) {
		iTJSBinaryStream *in = TVPCreateStream(storage, TJS_BS_READ);
		if (!in) TVPThrowExceptionMessage(TJS_W("PocketUI: cannot open %1"), storage);
		std::vector<uint8_t> package;
		try {
			tjs_uint64 size = in->GetSize();
			package.resize((size_t)size);
			in->Read(package.data(), (tjs_uint)size);
		} catch (...) {
			in->Destruct();
			throw;
		}
		in->Destruct();
		return package;
	}

	// RGBA8888 → 吉里吉里のレイヤ (メモリ上 BGRA)。レイヤの外は切る。透過なら画素は前乗算アルファ (レイヤは ltAddAlpha)
	void CopyToLayer(int x, int y, int w, int h, const uint8_t *pixels, size_t stride) {
		tTJSVariant v;
		if (TJS_FAILED(layerObj->PropGet(0, TJS_W("imageWidth"), nullptr, &v, layerObj))) return;
		tjs_int lw = v;
		layerObj->PropGet(0, TJS_W("imageHeight"), nullptr, &v, layerObj);
		tjs_int lh = v;
		layerObj->PropGet(0, TJS_W("mainImageBufferForWrite"), nullptr, &v, layerObj);
		uint8_t *dst = (uint8_t *)(tjs_intptr_t)(tjs_int64)v;
		layerObj->PropGet(0, TJS_W("mainImageBufferPitch"), nullptr, &v, layerObj);
		tjs_int pitch = v;
		if (!dst) return;
		tjs_int x0 = x, y0 = y, x1 = x + w, y1 = y + h;
		if (x1 > lw) x1 = lw;
		if (y1 > lh) y1 = lh;
		if (x0 >= x1 || y0 >= y1) return;
		for (tjs_int yy = y0; yy < y1; yy++) {
			const uint8_t *s = pixels + (size_t)yy * stride + (size_t)x0 * 4;
			uint8_t *d = dst + (tjs_intptr_t)yy * pitch + x0 * 4;
			for (tjs_int xx = x0; xx < x1; xx++, s += 4, d += 4) { d[0] = s[2]; d[1] = s[1]; d[2] = s[0]; d[3] = s[3]; }
		}
		tTJSVariant args[4] = { (tjs_int)x0, (tjs_int)y0, (tjs_int)(x1 - x0), (tjs_int)(y1 - y0) };
		tTJSVariant *argp[4] = { &args[0], &args[1], &args[2], &args[3] };
		layerObj->FuncCall(0, TJS_W("update"), nullptr, nullptr, 4, argp, layerObj);
	}
};

NCB_REGISTER_CLASS(PocketUI) {
	NCB_CONSTRUCTOR((tTJSVariant, ttstr, ttstr));
	NCB_METHOD(setPointer);
	NCB_METHOD(post);
	NCB_METHOD(receive);
	NCB_METHOD(tick);
	NCB_PROPERTY(buttons, getButtons, setButtons);
	NCB_PROPERTY_RO(width, getWidth);
	NCB_METHOD(drawGPU);
	NCB_METHOD(isGpuAvailable);
	NCB_PROPERTY(gpuRecord, getGpuRecord, setGpuRecord);
	NCB_PROPERTY(transparent, getTransparent, setTransparent);
	NCB_PROPERTY_RO(gpuItems, getGpuItems);
	NCB_PROPERTY_RO(gpuVertices, getGpuVertices);
	NCB_PROPERTY_RO(gpuSkipped, getGpuSkipped);
	NCB_PROPERTY_RO(height, getHeight);
	Variant(TJS_W("BUTTON_SELECT"), (tjs_int)ClassT::BUTTON_SELECT);
	Variant(TJS_W("BUTTON_START"), (tjs_int)ClassT::BUTTON_START);
	Variant(TJS_W("BUTTON_UP"), (tjs_int)ClassT::BUTTON_UP);
	Variant(TJS_W("BUTTON_RIGHT"), (tjs_int)ClassT::BUTTON_RIGHT);
	Variant(TJS_W("BUTTON_DOWN"), (tjs_int)ClassT::BUTTON_DOWN);
	Variant(TJS_W("BUTTON_LEFT"), (tjs_int)ClassT::BUTTON_LEFT);
	Variant(TJS_W("BUTTON_CIRCLE"), (tjs_int)ClassT::BUTTON_CIRCLE);
	Variant(TJS_W("BUTTON_CROSS"), (tjs_int)ClassT::BUTTON_CROSS);
}
