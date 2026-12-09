// krkrpocket: PocketJS (QuickJS + Rust コア) の UI を吉里吉里Z のレイヤに描く試作プラグイン
//
// 構成:
//   - PocketJS の C SDK (no_std の Rust アーカイブ pocket_runtime + C ゲスト guest.c) をリンクする
//   - 描画は SDK 内蔵のソフトウェアラスタ (renderer 0) に CPU バッファを渡し、
//     flush された矩形だけをレイヤの画素へ写して Layer.update する
//   - 文字はホストの計測器 (pocket_runtime_set_text_provider、アーカイブへの研究用拡張) を入れ、
//     レイアウトの計測・折り返しを吉里吉里Z のフォント機構 (glyphware) で行う。core は文字を TEXT_RUN で
//     出すので、自前レンダラーで TEXT_RUN だけ glyphware で描き、それ以外の命令は SDK のラスタに任せる
//   - 入力はボタン (十字・決定・取消) とポインタを input source として渡す
//   - TJS との受け渡しは service op (svcOpen / svcPoll / svcSend) を "pocket.overlay" として実装し、
//     JSON 1 行単位で行き来させる (UI 側は @pocketjs/framework/overlay-host の connectOverlay)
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
// GPU 版は本体の 2D メッシュ描画 (TVPGpuDrawMesh2D) を使うので、それを持たない本体では使えない。
// そのため GPU 版は明示したときだけ動かす (既定は CPU 版だけ)

#include "ncbind.hpp"

#include <pocket/runtime.h>
#include <pocket/pocket_guest_quickjs.h>
#include "pocket_profile.h"
#include "pocket_text_provider.h"
#include "PocketGpu.h"

// 本体の GPU (kzgpu の純 C 関数表)。GPU モードでない本体、表の口が無い古い本体では nullptr
static const kzgpu_host_api *PocketKrkrzGpuApi() {
#ifdef TVP_HAS_GPU_MESH2D_API
	try {
		const kzgpu_host_api *api = (const kzgpu_host_api *)TVPGpuGetHostApi();
		return PocketGpu::Usable(api) ? api : nullptr;
	} catch (...) {
		return nullptr;   // 古い本体 (TVPGpuGetHostApi が無い)
	}
#else
	return nullptr;
#endif
}
#include "PocketText.h"
#include "PocketUtf.h"

#include <memory>

#include <cstdlib>
#include <cstring>
#include <deque>
#ifdef _WIN32
#include <malloc.h>
#endif
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// PocketJS アーカイブが要求するホストフック 6 個

extern "C" {

#ifdef _WIN32
void *pocket_host_alloc(size_t size, size_t align) {
	if (align < sizeof(void *)) align = sizeof(void *);
	return _aligned_malloc(size ? size : 1, align);
}

void pocket_host_free(void *pointer, size_t, size_t) {
	if (pointer) _aligned_free(pointer);
}

void *pocket_host_realloc(void *pointer, size_t, size_t align, size_t new_size) {
	if (align < sizeof(void *)) align = sizeof(void *);
	return _aligned_realloc(pointer, new_size ? new_size : 1, align);
}
#else
// aligned_alloc はサイズが align の倍数である必要がある
static size_t PocketRoundUp(size_t size, size_t align) { return (size + align - 1) / align * align; }

void *pocket_host_alloc(size_t size, size_t align) {
	if (align < sizeof(void *)) align = sizeof(void *);
	return aligned_alloc(align, PocketRoundUp(size ? size : 1, align));
}

void pocket_host_free(void *pointer, size_t, size_t) {
	free(pointer);
}

void *pocket_host_realloc(void *pointer, size_t old_size, size_t align, size_t new_size) {
	void *grown = pocket_host_alloc(new_size, align);
	if (grown && pointer) {
		memcpy(grown, pointer, old_size < new_size ? old_size : new_size);
		free(pointer);
	}
	return grown;
}
#endif

void pocket_host_panic(const char *message, size_t length) {
	std::string text(message, length);
	TVPAddImportantLog(ttstr(TJS_W("krkrpocket: panic: ")) + ttstr(text.c_str()));
	std::abort();
}

void pocket_host_log(int32_t level, const char *message, size_t length) {
	std::string text(message, length);
	ttstr line = ttstr(TJS_W("krkrpocket: ")) + ttstr(text.c_str());
	if (level <= 1) TVPAddImportantLog(line); else TVPAddLog(line);
}

void pocket_host_boot_stage(int32_t) {}

} // extern "C"

// service op のコード (contracts/spec/ui-ops.ts)
static const uint16_t OP_SVC_OPEN = 30;
static const uint16_t OP_SVC_POLL = 31;
static const uint16_t OP_SVC_SEND = 32;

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
		: layerObj(layer.Type() == tvtObject ? layer.AsObjectNoAddRef() : nullptr), width(POCKET_PROFILE_WIDTH), height(POCKET_PROFILE_HEIGHT),
		  text(new PocketText(fontNames)) {
		if (layerObj) layerObj->AddRef();
		else if (!(PocketKrkrzGpuApi() != nullptr)) TVPThrowExceptionMessage(TJS_W("PocketUI: layer object required (GPU mode not available)"));
		else gpu.reset(new PocketGpu(PocketKrkrzGpuApi(), text.get()));
		pixels.assign((size_t)width * height * 4, 0);
		LoadPackage(storage);
		Boot();
	}

	~PocketUI() {
		if (runtime) pocket_runtime_destroy(runtime);
		if (guest) pocket_guest_quickjs_destroy(guest);
		gpu.reset();
		if (layerObj) layerObj->Release();
	}

	void setPointer(double x, double y, bool down) { pointerX = (float)x; pointerY = (float)y; pointerDown = down; pointerValid = true; }
	void setButtons(tjs_int mask) { buttons = (uint32_t)mask; }
	tjs_int getButtons() const { return (tjs_int)buttons; }
	void post(ttstr line) { inbox.push_back(PocketTtstrToUtf8(line)); }

	tTJSVariant receive() {
		if (outbox.empty()) return tTJSVariant();
		std::string line = outbox.front();
		outbox.pop_front();
		return tTJSVariant(PocketUtf8ToTtstr(line));
	}

	bool tick() {
		if (!runtime) return false;
		int32_t status = pocket_runtime_tick(runtime);
		if (status != POCKET_STATUS_OK) {
			TVPAddImportantLog(ttstr(TJS_W("krkrpocket: tick failed status=")) + ttstr((tjs_int)status));
			return false;
		}
		return true;
	}

	bool drawGPU(double x, double y, double scale) {
		if (!gpu) return false;
		return gpu->Draw((float)x, (float)y, (float)scale, width, height);
	}
	static bool isGpuAvailable() { return (PocketKrkrzGpuApi() != nullptr); }
	// GPU 版へ命令を写すか (layer に null を渡したときは常に true)
	bool getGpuRecord() const { return (bool)gpu; }
	void setGpuRecord(bool on) {
		if (on && !gpu) {
			if (!(PocketKrkrzGpuApi() != nullptr)) TVPThrowExceptionMessage(TJS_W("PocketUI: GPU mode not available"));
			gpu.reset(new PocketGpu(PocketKrkrzGpuApi(), text.get()));
		} else if (!on && gpu && layerObj) {
			gpu.reset();
		}
	}
	// 直近の drawGPU の描画項目数・頂点数・描かなかった命令の数
	tjs_int getGpuItems() const { return gpu ? (tjs_int)gpu->lastItems : 0; }
	tjs_int getGpuVertices() const { return gpu ? (tjs_int)gpu->lastVertices : 0; }
	tjs_int getGpuSkipped() const { return gpu ? (tjs_int)gpu->lastSkipped : 0; }

	tjs_int getWidth() const { return (tjs_int)width; }
	tjs_int getHeight() const { return (tjs_int)height; }

private:
	iTJSDispatch2 *layerObj = nullptr;
	uint32_t width, height;
	std::vector<uint8_t> package;
	std::vector<uint8_t> pixels; // RGBA8888 (SDK のソフトウェアラスタの出力)
	pocket_rect region{};
	pocket_surface surface{};
	uint64_t flushToken = 0;

	std::unique_ptr<PocketText> text;
	std::unique_ptr<PocketGpu> gpu;
	pocket_runtime *runtime = nullptr;
	pocket_guest_quickjs *guest = nullptr;

	uint32_t buttons = 0;
	float pointerX = 0, pointerY = 0;
	bool pointerDown = false, pointerValid = false;

	bool serviceOpen = false;
	std::deque<std::string> inbox;  // TJS → UI
	std::deque<std::string> outbox; // UI → TJS
	std::string pollResult;         // svcPoll の戻り値 (次の呼び出しまで有効)

	void LoadPackage(const ttstr &storage) {
		iTJSBinaryStream *in = TVPCreateStream(storage, TJS_BS_READ);
		if (!in) TVPThrowExceptionMessage(TJS_W("PocketUI: cannot open %1"), storage);
		tjs_uint64 size = in->GetSize();
		package.resize((size_t)size);
		in->Read(package.data(), (tjs_uint)size);
		in->Destruct();
	}

	// ---- package source (メモリ上の .pkb 全体)
	static int32_t PkgLength(void *self, size_t *out) { *out = ((PocketUI *)self)->package.size(); return POCKET_STATUS_OK; }
	static int32_t PkgAll(void *self, const uint8_t **out, size_t *length) {
		PocketUI *ui = (PocketUI *)self; *out = ui->package.data(); *length = ui->package.size(); return POCKET_STATUS_OK;
	}
	static int32_t PkgRange(void *self, size_t offset, uint8_t *out, size_t capacity, size_t *read) {
		PocketUI *ui = (PocketUI *)self;
		if (offset > ui->package.size()) return POCKET_STATUS_INVALID;
		size_t remaining = ui->package.size() - offset;
		*read = remaining < capacity ? remaining : capacity;
		if (*read) memcpy(out, ui->package.data() + offset, *read);
		return POCKET_STATUS_OK;
	}

	// ---- display (CPU から見えるバッファ 1 枚)
	static int32_t Descriptor(void *self, pocket_display_descriptor *out) {
		PocketUI *ui = (PocketUI *)self;
		memset(out, 0, sizeof(*out));
		out->struct_size = sizeof(*out);
		out->role = POCKET_DISPLAY_ROLE_PRIMARY;
		out->width = ui->width; out->height = ui->height;
		out->pixel_format = POCKET_PIXEL_FORMAT_RGBA8888;
		out->stride_bytes = (size_t)ui->width * 4;
		out->target_kind = POCKET_TARGET_CPU_VISIBLE;
		out->flags = POCKET_DISPLAY_FRAME_STORAGE | POCKET_DISPLAY_PARTIAL_REFRESH;
		out->refresh_width = out->refresh_height = out->window_x_alignment = out->window_y_alignment = 1;
		return POCKET_STATUS_OK;
	}
	static int32_t Acquire(void *self, const pocket_rect *requested, pocket_target *out) {
		PocketUI *ui = (PocketUI *)self;
		ui->region = *requested;
		ui->surface = pocket_surface{ sizeof(pocket_surface), ui->pixels.data(), ui->pixels.size(), &ui->region, (size_t)ui->width * 4, POCKET_PIXEL_FORMAT_RGBA8888 };
		*out = pocket_target{ sizeof(pocket_target), POCKET_TARGET_CPU_VISIBLE, &ui->region, POCKET_PIXEL_FORMAT_RGBA8888, &ui->surface, 0 };
		return POCKET_STATUS_OK;
	}
	static int32_t Flush(void *self, const pocket_rect *regions, size_t count, uint64_t *token) {
		PocketUI *ui = (PocketUI *)self;
		try {
			for (size_t i = 0; i < count; i++) ui->CopyToLayer(regions[i]);
		} catch (...) {
			return POCKET_STATUS_FAILED; // Rust 側から呼ばれるので例外を外へ出さない
		}
		*token = ++ui->flushToken;
		return POCKET_STATUS_OK;
	}
	static int32_t WaitDisplay(void *, uint64_t) { return POCKET_STATUS_OK; }

	// RGBA8888 → 吉里吉里のレイヤ (メモリ上 BGRA)。範囲外は切る
	void CopyToLayer(const pocket_rect &r) {
		if (!layerObj) return;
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
		tjs_int x0 = r.x, y0 = r.y, x1 = r.x + (tjs_int)r.width, y1 = r.y + (tjs_int)r.height;
		if (x1 > lw) x1 = lw;
		if (y1 > lh) y1 = lh;
		if (x0 >= x1 || y0 >= y1) return;
		for (tjs_int y = y0; y < y1; y++) {
			const uint8_t *s = pixels.data() + ((size_t)y * width + x0) * 4;
			uint8_t *d = dst + (tjs_intptr_t)y * pitch + x0 * 4;
			for (tjs_int x = x0; x < x1; x++, s += 4, d += 4) { d[0] = s[2]; d[1] = s[1]; d[2] = s[0]; d[3] = s[3]; }
		}
		tTJSVariant args[4] = { (tjs_int)x0, (tjs_int)y0, (tjs_int)(x1 - x0), (tjs_int)(y1 - y0) };
		tTJSVariant *argp[4] = { &args[0], &args[1], &args[2], &args[3] };
		layerObj->FuncCall(0, TJS_W("update"), nullptr, nullptr, 4, argp, layerObj);
	}

	// ---- 文字の計測・折り返し (core のレイアウトから呼ばれる)
	static int32_t TextMeasure(void *self, const uint8_t *utf8, size_t length, uint32_t slot, float tracking, float lineHeight, float *out) {
		try {
			((PocketUI *)self)->text->Measure(std::string((const char *)utf8, length), slot, tracking, lineHeight, out[0], out[1]);
		} catch (...) {
			return POCKET_STATUS_FAILED;
		}
		return POCKET_STATUS_OK;
	}
	static int32_t TextWrap(void *self, const uint8_t *utf8, size_t length, uint32_t slot, float maxWidth, uint32_t *breaks, size_t capacity, size_t *count) {
		std::vector<uint32_t> list;
		try {
			((PocketUI *)self)->text->Wrap(std::string((const char *)utf8, length), slot, maxWidth, list);
		} catch (...) {
			return POCKET_STATUS_FAILED;
		}
		*count = list.size();
		if (list.size() <= capacity && !list.empty()) memcpy(breaks, list.data(), list.size() * sizeof(uint32_t));
		return POCKET_STATUS_OK;
	}

	// ---- レンダラー: 取得領域を消して DrawList を頭から描く。TEXT_RUN 系だけ自前、他は SDK のラスタ
	static int32_t RendererDescriptor(void *, pocket_renderer_descriptor *out) {
		static const uint32_t formats[] = { POCKET_PIXEL_FORMAT_RGBA8888 };
		memset(out, 0, sizeof(*out));
		out->struct_size = sizeof(*out);
		out->pixel_formats = formats;
		out->pixel_format_count = 1;
		out->target_kind = POCKET_TARGET_CPU_VISIBLE;
		out->synchronization = POCKET_SYNC_IMMEDIATE;
		out->draw_list_version = POCKET_DRAW_LIST_VERSION;
		out->zero_copy = 0;
		return POCKET_STATUS_OK;
	}
	// damage 矩形 1 つ分の再生。clip はその矩形 (物理 px)。各命令の clip をこれで絞ってから描く
	struct VisitContext { PocketUI *ui; pocket_surface *surface; const pocket_render_resources *resources; int clip[4]; };
	static int32_t VisitOp(void *context, const pocket_draw_op *op) {
		VisitContext *vc = (VisitContext *)context;
		int scale = (int)(op->scale ? op->scale : 1);
		int clip[4] = { op->clip->x0 * scale, op->clip->y0 * scale, op->clip->x1 * scale, op->clip->y1 * scale };
		for (int k = 0; k < 2; k++) if (clip[k] < vc->clip[k]) clip[k] = vc->clip[k];
		for (int k = 2; k < 4; k++) if (clip[k] > vc->clip[k]) clip[k] = vc->clip[k];
		if (clip[0] >= clip[2] || clip[1] >= clip[3]) return POCKET_STATUS_OK;
		uint32_t code = op->words[0];
		if (code == POCKET_DRAW_OP_TEXT_RUN || code == POCKET_DRAW_OP_TEXT_RUN_XF) {
			vc->ui->text->Paint(op, vc->surface, clip);
			return POCKET_STATUS_OK;
		}
		pocket_logical_clip narrowed{ sizeof(pocket_logical_clip), clip[0] / scale, clip[1] / scale, clip[2] / scale, clip[3] / scale };
		pocket_draw_op local = *op;
		local.clip = &narrowed;
		return pocket_raster_draw_op(vc->surface, &local, vc->resources);
	}
	static int32_t Render(void *self, const pocket_frame_input *frame, uint64_t *submission) {
		PocketUI *ui = (PocketUI *)self;
		*submission = 0;
		// GPU 版の描画部へ命令を写す (描くのは drawGPU)。この関数は Rust 側から呼ばれるので、
		// 例外を外へ出さない (出すと Rust のフレームを越えてしまう)。失敗したら GPU 版を止める
		if (ui->gpu) {
			try {
				ui->gpu->Record(frame);
			} catch (...) {
				TVPAddImportantLog(TJS_W("krkrpocket: GPU recording failed; GPU drawing disabled"));
				ui->gpu.reset();
			}
		}
		if (!ui->layerObj) return POCKET_STATUS_OK;
		if (frame->target->kind != POCKET_TARGET_CPU_VISIBLE || !frame->target->surface) return POCKET_STATUS_UNSUPPORTED;
		pocket_surface *surface = frame->target->surface;
		const pocket_rect *r = frame->target->region;
		// damage が空なら取得領域全体を描く (SDK のソフトウェアラスタと同じ扱い)
		size_t count = frame->damage_count ? frame->damage_count : 1;
		for (size_t i = 0; i < count; i++) {
			const pocket_rect &d = frame->damage_count ? frame->damage[i] : *r;
			VisitContext vc{ ui, surface, frame->resources,
				{ (int)d.x, (int)d.y, (int)(d.x + d.width), (int)(d.y + d.height) } };
			if (vc.clip[0] < (int)r->x) vc.clip[0] = (int)r->x;
			if (vc.clip[1] < (int)r->y) vc.clip[1] = (int)r->y;
			if (vc.clip[2] > (int)(r->x + r->width)) vc.clip[2] = (int)(r->x + r->width);
			if (vc.clip[3] > (int)(r->y + r->height)) vc.clip[3] = (int)(r->y + r->height);
			if (vc.clip[0] >= vc.clip[2] || vc.clip[1] >= vc.clip[3]) continue;
			for (int y = vc.clip[1]; y < vc.clip[3]; y++) {
				uint8_t *row = surface->pixels + (size_t)y * surface->stride_bytes + (size_t)vc.clip[0] * 4;
				for (int x = vc.clip[0]; x < vc.clip[2]; x++, row += 4) { row[0] = row[1] = row[2] = 0; row[3] = 255; }
			}
			int32_t s = pocket_draw_list_visit(frame->list, frame->resources, 1, &PocketUI::VisitOp, &vc);
			if (s != POCKET_STATUS_OK) return s;
		}
		return POCKET_STATUS_OK;
	}
	static int32_t RenderWait(void *, uint64_t) { return POCKET_STATUS_OK; }
	static void RenderRetire(void *, uint64_t) {}

	// ---- input source
	static uint32_t InputClasses(void *) { return POCKET_INPUT_CLASS_BUTTONS | POCKET_INPUT_CLASS_POINTER; }
	static int32_t InputPoll(void *self, pocket_input_frame_builder *builder) {
		PocketUI *ui = (PocketUI *)self;
		pocket_pointer pointer{};
		pointer.struct_size = sizeof(pointer);
		pointer.surface = 0;
		pointer.x = ui->pointerX; pointer.y = ui->pointerY;
		pointer.buttons = ui->pointerDown ? 1u : 0u;
		pocket_input_frame frame{};
		frame.struct_size = sizeof(frame);
		frame.buttons = ui->buttons;
		frame.pointer = ui->pointerValid ? &pointer : nullptr;
		return builder->append(builder->context, &frame);
	}

	// ---- service op (TJS との JSON 1 行チャネル)
	static int32_t Dispatch(void *self, uint16_t op, const pocket_op_arg *args, size_t argc, pocket_result *out) {
		PocketUI *ui = (PocketUI *)self;
		memset(out, 0, sizeof(*out));
		out->struct_size = sizeof(*out);
		switch (op) {
		case OP_SVC_OPEN: {
			std::string name = argc > 0 && args[0].tag == POCKET_ARG_BYTES ? std::string((const char *)args[0].bytes, args[0].byte_length) : std::string();
			ui->serviceOpen = (name == "pocket.overlay");
			out->tag = POCKET_RESULT_I64; out->integer = ui->serviceOpen ? 1 : 0;
			return POCKET_STATUS_OK;
		}
		case OP_SVC_POLL:
			if (!ui->serviceOpen || ui->inbox.empty()) { out->tag = POCKET_RESULT_NONE; return POCKET_STATUS_OK; }
			ui->pollResult.clear();
			while (!ui->inbox.empty()) { ui->pollResult += ui->inbox.front(); ui->pollResult += '\n'; ui->inbox.pop_front(); }
			out->tag = POCKET_RESULT_BYTES;
			out->bytes = (const uint8_t *)ui->pollResult.data();
			out->byte_length = ui->pollResult.size();
			return POCKET_STATUS_OK;
		case OP_SVC_SEND:
			if (argc > 0 && args[0].tag == POCKET_ARG_BYTES) ui->outbox.emplace_back((const char *)args[0].bytes, args[0].byte_length);
			out->tag = POCKET_RESULT_NONE;
			return POCKET_STATUS_OK;
		}
		return POCKET_STATUS_UNSUPPORTED;
	}

	void Fail(const tjs_char *what, int32_t status) {
		ttstr msg = ttstr(TJS_W("PocketUI: ")) + what + TJS_W(" failed status=") + ttstr((tjs_int)status);
		TVPThrowExceptionMessage(msg.c_str());
	}

	void Boot() {
		pocket_runtime_config config{};
		config.struct_size = sizeof(config);
		memcpy(config.profile_hash, pocket_profile.profile_hash, sizeof(config.profile_hash));
		config.host_abi = POCKET_BINDING_GENERATION;
		config.tick_hz = pocket_profile.tick_hz;
		config.heap_limit = 64u * 1024 * 1024;
		config.frame_buffer_budget = (size_t)width * height * 4;
		config.profile = pocket_profile.facts;
		runtime = pocket_runtime_create(&config);
		if (!runtime) TVPThrowExceptionMessage(TJS_W("PocketUI: pocket_runtime_create failed"));

		guest = pocket_guest_quickjs_create(POCKET_QJS_CANONICAL);
		if (!guest) TVPThrowExceptionMessage(TJS_W("PocketUI: guest create failed"));
		int32_t s;
		if ((s = pocket_runtime_set_guest(runtime, pocket_guest_quickjs_vtable(), guest)) != POCKET_STATUS_OK) Fail(TJS_W("set_guest"), s);

		static const pocket_op_provider_v1 provider = { sizeof(pocket_op_provider_v1), &PocketUI::Dispatch };
		static const uint16_t ops[] = { OP_SVC_OPEN, OP_SVC_POLL, OP_SVC_SEND };
		if ((s = pocket_runtime_add_op_provider(runtime, &provider, this, ops, 3)) != POCKET_STATUS_OK) Fail(TJS_W("add_op_provider"), s);

		static const pocket_package_source_v1 source = { sizeof(pocket_package_source_v1), PkgLength, PkgAll, PkgRange, nullptr, nullptr };
		if ((s = pocket_runtime_set_package_source(runtime, &source, this)) != POCKET_STATUS_OK) Fail(TJS_W("set_package_source"), s);

		static const pocket_text_provider_v1 textProvider = { sizeof(pocket_text_provider_v1), &PocketUI::TextMeasure, &PocketUI::TextWrap };
		if ((s = pocket_runtime_set_text_provider(runtime, &textProvider, this)) != POCKET_STATUS_OK) Fail(TJS_W("set_text_provider"), s);

		static const pocket_renderer_v1 renderer = { sizeof(pocket_renderer_v1), &PocketUI::RendererDescriptor, &PocketUI::Render,
			&PocketUI::RenderWait, &PocketUI::RenderRetire, nullptr };
		pocket_renderer_id rendererId = pocket_runtime_add_renderer(runtime, &renderer, this);

		static pocket_display_output_v1 display = [] {
			pocket_display_output_v1 d{};
			d.struct_size = sizeof(d);
			d.descriptor = &PocketUI::Descriptor;
			d.acquire = &PocketUI::Acquire;
			d.flush = &PocketUI::Flush;
			d.wait = &PocketUI::WaitDisplay;
			return d;
		}();
		if ((s = pocket_runtime_add_display(runtime, &display, this, rendererId)) != POCKET_STATUS_OK) Fail(TJS_W("add_display"), s);

		static const pocket_input_source_v1 input = { sizeof(pocket_input_source_v1), &PocketUI::InputClasses, &PocketUI::InputPoll };
		if ((s = pocket_runtime_add_input_source(runtime, &input, this)) != POCKET_STATUS_OK) Fail(TJS_W("add_input_source"), s);

		if ((s = pocket_runtime_boot(runtime)) != POCKET_STATUS_OK) Fail(TJS_W("boot"), s);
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
