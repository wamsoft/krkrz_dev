// PocketJS の DrawList を、吉里吉里Z の GPU モード (SDL_GPU) の 2D メッシュ描画 (TVPGpuDrawMesh2D) で描く
//
// - Record: レンダラーの Render から呼ぶ。DrawList の命令を複製して持ち、使われている画像を GPU のテクスチャへ載せる
//   (DrawList と画像は Render の間しか借りられないため)
// - Draw: Canvas の描画中 (DrawDevice の onDraw など) に呼ぶ。持っている命令を頂点にして、今の Canvas の描画先へ描く。
//   scale 倍の大きさで描き、文字はその大きさでラスタライズし直す (拡大しても文字がぼけない)
//
// GPU モードでない本体では、何もせず false を返す
#pragma once

#include "tp_stub.h"
#include <cstdint>
#include <unordered_map>
#include <vector>

struct pocket_frame_input;
struct pocket_draw_op;
struct pocket_render_resources;
class PocketText;

#ifdef TVP_HAS_GPU_MESH2D_API
class PocketGpu {
public:
	explicit PocketGpu(PocketText *text);
	~PocketGpu();

	// 本体が GPU モードか
	static bool Available();

	void Record(const pocket_frame_input *frame);
	// 今の Canvas の描画先へ (x, y) を左上に scale 倍で描く。width/height は論理画面の大きさ (背景の黒に使う)
	bool Draw(float x, float y, float scale, uint32_t width, uint32_t height);

	// 直近の Draw の統計
	uint32_t lastItems = 0, lastVertices = 0, lastSkipped = 0;

private:
	PocketText *text;

	// ---- 複製した命令列
	struct RecOp { uint32_t start, count; int clip[4]; };
	std::vector<uint32_t> words;
	std::vector<RecOp> ops;
	uint64_t generation = 0;
	static int32_t RecordOp(void *context, const pocket_draw_op *op);

	// ---- 画像 (DrawList のテクスチャハンドル → GPU テクスチャ)
	struct Texture { void *tex = nullptr; uint64_t revision = 0; bool hasRevision = false; uint32_t width = 0, height = 0; bool used = false; };
	std::unordered_map<int32_t, Texture> textures;
	void SyncTexture(const pocket_render_resources *res, int32_t handle);

	// ---- 文字のアトラス (棚詰め。グレーは白 + α、絵文字は α を外した色)
	struct AtlasEntry { int x, y, w, h; };
	void *atlas = nullptr;
	int atlasShelfX = 0, atlasShelfY = 0, atlasShelfH = 0;
	std::unordered_map<uint64_t, AtlasEntry> atlasMap;
	bool atlasFull = false;
	const AtlasEntry *AtlasGet(uint64_t key, const void *glyphImage);
	void AtlasReset();

	// ---- 組み立て中のメッシュ
	std::vector<float> positions, texCoords;
	std::vector<uint32_t> colors, indices;
	std::vector<tTVPGpuMesh2DItem> items, drawItems;
	// 組み立て済みのメッシュの元 (命令列の世代と倍率が同じなら組み立て直さない)
	uint64_t builtGeneration = ~0ull;
	float builtScale = 0;
	void BeginItem(void *tex, const float clip[4]);
	void Quad(const float p[8], const float uv[8], const uint32_t c[4]);
	void Tri(const float p[6], const float uv[6], const uint32_t c[3]);
	bool Build(float scale, uint32_t width, uint32_t height);
};
#else
// 2D メッシュ描画 (TVPGpuDrawMesh2D) を持たない本体向け。GPU 版は使えないので常に何もしない
class PocketGpu {
public:
	explicit PocketGpu(PocketText *) {}
	static bool Available() { return false; }
	void Record(const pocket_frame_input *) {}
	bool Draw(float, float, float, uint32_t, uint32_t) { return false; }
	uint32_t lastItems = 0, lastVertices = 0, lastSkipped = 0;
};
#endif
