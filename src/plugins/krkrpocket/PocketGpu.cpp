#include "PocketGpu.h"
#include "PocketText.h"

#ifdef TVP_HAS_GPU_MESH2D_API

#include <pocket/runtime.h>
#include <pocket/spec.h>

#include <algorithm>
#include <cmath>
#include <cstring>

// 文字アトラスの大きさ (BGRA)
static const int ATLAS_SIZE = 2048;

// spec.ts の PSM (テクスチャの画素形式) と GradDir
enum { PSM_5650 = 0, PSM_4444 = 2, PSM_8888 = 3, PSM_T8 = 5 };
enum { GRAD_TO_TOP = 0, GRAD_TO_BOTTOM = 1, GRAD_TO_LEFT = 2, GRAD_TO_RIGHT = 3 };

static inline float F32(uint32_t w) { float f; memcpy(&f, &w, 4); return f; }
static inline int16_t XY_X(uint32_t w) { return (int16_t)(w & 0xffff); }
static inline int16_t XY_Y(uint32_t w) { return (int16_t)(w >> 16); }
static inline uint16_t WH_W(uint32_t w) { return (uint16_t)(w & 0xffff); }
static inline uint16_t WH_H(uint32_t w) { return (uint16_t)(w >> 16); }

PocketGpu::PocketGpu(PocketText *t) : text(t) {}

PocketGpu::~PocketGpu() {
	for (auto &kv : textures) if (kv.second.tex) TVPGpuReleaseMesh2DTexture(kv.second.tex);
	if (atlas) TVPGpuReleaseMesh2DTexture(atlas);
}

bool PocketGpu::Available() { return TVPGpuGetDevice() != nullptr; }

// ---------------------------------------------------------------------------
// 記録 (Render の中)

struct RecordContext { PocketGpu *self; const pocket_render_resources *res; };

int32_t PocketGpu::RecordOp(void *context, const pocket_draw_op *op) {
	RecordContext *rc = (RecordContext *)context;
	PocketGpu *self = rc->self;
	if (!op->word_count) return POCKET_STATUS_OK;
	uint32_t code = op->words[0];
	if (code == POCKET_DRAW_OP_SCISSOR || code == POCKET_DRAW_OP_SCISSOR_POP) return POCKET_STATUS_OK; // clip に反映済み
	RecOp r;
	r.start = (uint32_t)self->words.size();
	r.count = (uint32_t)op->word_count;
	r.clip[0] = op->clip->x0; r.clip[1] = op->clip->y0; r.clip[2] = op->clip->x1; r.clip[3] = op->clip->y1;
	self->words.insert(self->words.end(), op->words, op->words + op->word_count);
	self->ops.push_back(r);
	if ((code == POCKET_DRAW_OP_TEX_QUAD || code == POCKET_DRAW_OP_TEX_TRI) && op->word_count >= 2)
		self->SyncTexture(rc->res, (int32_t)op->words[1]);
	return POCKET_STATUS_OK;
}

void PocketGpu::Record(const pocket_frame_input *frame) {
	if (!Available()) return;
	words.clear();
	ops.clear();
	for (auto &kv : textures) kv.second.used = false;
	RecordContext rc{ this, frame->resources };
	pocket_draw_list_visit(frame->list, frame->resources, 1, &PocketGpu::RecordOp, &rc);
	// 使われなくなった画像を手放す (ハンドルは世代付きなので、再利用されても別のキーになる)
	for (auto it = textures.begin(); it != textures.end();) {
		if (!it->second.used) {
			if (it->second.tex) TVPGpuReleaseMesh2DTexture(it->second.tex);
			it = textures.erase(it);
		} else ++it;
	}
	generation++;
}

// DrawList の画像を RGBA8888 (色は α を掛けていないまま) にして GPU へ載せる。版が同じなら載せ直さない
void PocketGpu::SyncTexture(const pocket_render_resources *res, int32_t handle) {
	Texture &t = textures[handle];
	t.used = true;
	uint64_t rev = 0;
	bool hasRev = res->texture_revision && res->texture_revision(res->context, handle, &rev) == POCKET_STATUS_OK;
	if (t.tex && hasRev && t.hasRevision && t.revision == rev) return;
	if (t.tex && !hasRev && t.hasRevision == false && t.revision == generation + 1) return; // 同じ記録の中で 2 度目

	pocket_texture_view view{};
	view.struct_size = sizeof(view);
	if (!res->texture || res->texture(res->context, handle, &view) != POCKET_STATUS_OK || !view.pixels || !view.width || !view.height) return;
	const uint32_t w = view.width, h = view.height;
	std::vector<uint8_t> rgba((size_t)w * h * 4);
	const uint8_t *p = view.pixels;
	for (size_t i = 0, n = (size_t)w * h; i < n; i++) {
		uint8_t *d = &rgba[i * 4];
		switch (view.psm) {
		case PSM_8888:
			if (view.byte_length < (i + 1) * 4) { d[0] = d[1] = d[2] = d[3] = 0; break; }
			memcpy(d, p + i * 4, 4);
			break;
		case PSM_5650: {
			uint32_t v = p[i * 2] | (p[i * 2 + 1] << 8);
			uint32_t r5 = v & 0x1f, g6 = (v >> 5) & 0x3f, b5 = (v >> 11) & 0x1f;
			d[0] = (uint8_t)((r5 << 3) | (r5 >> 2)); d[1] = (uint8_t)((g6 << 2) | (g6 >> 4)); d[2] = (uint8_t)((b5 << 3) | (b5 >> 2)); d[3] = 255;
			break;
		}
		case PSM_4444: {
			uint32_t v = p[i * 2] | (p[i * 2 + 1] << 8);
			d[0] = (uint8_t)((v & 0xf) * 17); d[1] = (uint8_t)(((v >> 4) & 0xf) * 17);
			d[2] = (uint8_t)(((v >> 8) & 0xf) * 17); d[3] = (uint8_t)(((v >> 12) & 0xf) * 17);
			break;
		}
		case PSM_T8:
			if (view.palette && view.palette_byte_length >= 1024) memcpy(d, view.palette + p[i] * 4, 4);
			else d[0] = d[1] = d[2] = d[3] = 0;
			break;
		default:
			d[0] = d[1] = d[2] = d[3] = 0;
			break;
		}
	}
	if (t.tex && (t.width != w || t.height != h)) { TVPGpuReleaseMesh2DTexture(t.tex); t.tex = nullptr; }
	if (!t.tex) t.tex = TVPGpuCreateMesh2DTexture(w, h, 0);
	if (!t.tex) return;
	TVPGpuUpdateMesh2DTexture(t.tex, 0, 0, w, h, rgba.data(), (tjs_int)(w * 4), TVP_MESH2D_PIXEL_RGBA);
	t.width = w; t.height = h;
	t.hasRevision = hasRev;
	t.revision = hasRev ? rev : generation + 1;
}

// ---------------------------------------------------------------------------
// 文字のアトラス

void PocketGpu::AtlasReset() {
	atlasMap.clear();
	atlasShelfX = atlasShelfY = atlasShelfH = 0;
	atlasFull = false;
}

const PocketGpu::AtlasEntry *PocketGpu::AtlasGet(uint64_t key, const void *glyphImage) {
	auto hit = atlasMap.find(key);
	if (hit != atlasMap.end()) return &hit->second;
	const PocketText::GlyphImage &img = *(const PocketText::GlyphImage *)glyphImage;
	if (!atlas) {
		atlas = TVPGpuCreateMesh2DTexture(ATLAS_SIZE, ATLAS_SIZE, 0);
		if (!atlas) return nullptr;
	}
	// 1px の隙間を空けて棚に詰める (線形補間で隣のグリフを拾わないように)
	int w = img.width + 1, h = img.height + 1;
	if (w > ATLAS_SIZE || h > ATLAS_SIZE) return nullptr;
	if (atlasShelfX + w > ATLAS_SIZE) { atlasShelfX = 0; atlasShelfY += atlasShelfH; atlasShelfH = 0; }
	if (atlasShelfY + h > ATLAS_SIZE) { atlasFull = true; return nullptr; }
	AtlasEntry e{ atlasShelfX, atlasShelfY, img.width, img.height };
	atlasShelfX += w;
	if (h > atlasShelfH) atlasShelfH = h;

	std::vector<uint8_t> bgra((size_t)img.width * img.height * 4);
	for (size_t i = 0, n = (size_t)img.width * img.height; i < n; i++) {
		uint8_t *d = &bgra[i * 4];
		if (img.format == TVP_FONT_BITMAP_BGRA) {
			// カラー絵文字は α 掛け済みで来るので外す (2D メッシュは «そのままの α» で合成する)
			const uint8_t *s = &img.pixels[i * 4];
			uint32_t a = s[3];
			if (a) { d[0] = (uint8_t)std::min(255u, s[0] * 255u / a); d[1] = (uint8_t)std::min(255u, s[1] * 255u / a); d[2] = (uint8_t)std::min(255u, s[2] * 255u / a); }
			else d[0] = d[1] = d[2] = 0;
			d[3] = (uint8_t)a;
		} else {
			d[0] = d[1] = d[2] = 255;
			d[3] = img.pixels[i];
		}
	}
	TVPGpuUpdateMesh2DTexture(atlas, e.x, e.y, img.width, img.height, bgra.data(), img.width * 4, TVP_MESH2D_PIXEL_BGRA);
	return &(atlasMap[key] = e);
}

// ---------------------------------------------------------------------------
// メッシュの組み立て

void PocketGpu::BeginItem(void *tex, const float clip[4]) {
	if (!items.empty()) {
		tTVPGpuMesh2DItem &last = items.back();
		if (last.texture == tex && !memcmp(last.clip, clip, sizeof(float) * 4)) return;
	}
	tTVPGpuMesh2DItem it{};
	it.type = TVP_MESH2D_ITEM_DRAW;
	it.flags = TVP_MESH2D_FLAG_CLIP;
	it.texture = tex;
	it.blend = TVP_MESH2D_BLEND_ALPHA;
	it.stencil = TVP_MESH2D_STENCIL_NONE;
	it.firstIndex = (uint32_t)indices.size();
	it.colorScale = 1.0f;
	it.alphaMul = 1.0f;
	memcpy(it.clip, clip, sizeof(float) * 4);
	items.push_back(it);
}

void PocketGpu::Quad(const float p[8], const float uv[8], const uint32_t c[4]) {
	uint32_t base = (uint32_t)(positions.size() / 2);
	positions.insert(positions.end(), p, p + 8);
	texCoords.insert(texCoords.end(), uv, uv + 8);
	colors.insert(colors.end(), c, c + 4);
	const uint32_t idx[6] = { base, base + 1, base + 2, base + 2, base + 1, base + 3 };
	indices.insert(indices.end(), idx, idx + 6);
	items.back().indexCount += 6;
}

void PocketGpu::Tri(const float p[6], const float uv[6], const uint32_t c[3]) {
	uint32_t base = (uint32_t)(positions.size() / 2);
	positions.insert(positions.end(), p, p + 6);
	texCoords.insert(texCoords.end(), uv, uv + 6);
	colors.insert(colors.end(), c, c + 3);
	const uint32_t idx[3] = { base, base + 1, base + 2 };
	indices.insert(indices.end(), idx, idx + 3);
	items.back().indexCount += 3;
}

// 2 色を f で混ぜる (ABGR。RGB と α を別々に線形補間)
static uint32_t LerpColor(uint32_t a, uint32_t b, float f) {
	uint32_t out = 0;
	for (int s = 0; s < 32; s += 8) {
		float ca = (float)((a >> s) & 0xff), cb = (float)((b >> s) & 0xff);
		out |= (uint32_t)(int)(ca + (cb - ca) * f + 0.5f) << s;
	}
	return out;
}

bool PocketGpu::Build(float s, uint32_t width, uint32_t height) {
	positions.clear(); texCoords.clear(); colors.clear(); indices.clear(); items.clear();
	lastSkipped = 0;
	static const float zeroUV[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };

	// 背景: 不透明な黒 (CPU 版と同じ)
	{
		const float full[4] = { 0, 0, width * s, height * s };
		BeginItem(nullptr, full);
		const float p[8] = { 0, 0, width * s, 0, 0, height * s, width * s, height * s };
		const uint32_t c[4] = { 0xff000000, 0xff000000, 0xff000000, 0xff000000 };
		Quad(p, zeroUV, c);
	}

	std::vector<PocketText::PlacedGlyph> placed;
	for (const RecOp &r : ops) {
		const uint32_t *w = &words[r.start];
		const float clip[4] = { r.clip[0] * s, r.clip[1] * s, r.clip[2] * s, r.clip[3] * s };
		switch (w[0]) {
		case POCKET_DRAW_OP_RECT: {
			if (r.count < 4) break;
			float x = XY_X(w[1]) * s, y = XY_Y(w[1]) * s, x1 = x + WH_W(w[2]) * s, y1 = y + WH_H(w[2]) * s;
			BeginItem(nullptr, clip);
			const float p[8] = { x, y, x1, y, x, y1, x1, y1 };
			const uint32_t c[4] = { w[3], w[3], w[3], w[3] };
			Quad(p, zeroUV, c);
			break;
		}
		case POCKET_DRAW_OP_GRAD_RECT: {
			if (r.count < 6) break;
			float x = XY_X(w[1]) * s, y = XY_Y(w[1]) * s, x1 = x + WH_W(w[2]) * s, y1 = y + WH_H(w[2]) * s;
			uint32_t dir = w[5];
			bool reversed = dir == GRAD_TO_TOP || dir == GRAD_TO_LEFT;
			uint32_t a = reversed ? w[4] : w[3], b = reversed ? w[3] : w[4];
			// 頂点を矩形の端に置けば、画素の中心での補間値はソフトウェアラスタ ((px + 0.5) / len) と一致する
			bool horizontal = dir == GRAD_TO_LEFT || dir == GRAD_TO_RIGHT;
			uint32_t ca = a, cb = b;
			BeginItem(nullptr, clip);
			const float p[8] = { x, y, x1, y, x, y1, x1, y1 };
			uint32_t c[4];
			if (horizontal) { c[0] = c[2] = ca; c[1] = c[3] = cb; }
			else { c[0] = c[1] = ca; c[2] = c[3] = cb; }
			Quad(p, zeroUV, c);
			break;
		}
		case POCKET_DRAW_OP_TRI: {
			if (r.count < 7) break;
			BeginItem(nullptr, clip);
			const float p[6] = { XY_X(w[1]) * s, XY_Y(w[1]) * s, XY_X(w[2]) * s, XY_Y(w[2]) * s, XY_X(w[3]) * s, XY_Y(w[3]) * s };
			const uint32_t c[3] = { w[4], w[5], w[6] };
			Tri(p, zeroUV, c);
			break;
		}
		case POCKET_DRAW_OP_TEX_QUAD: {
			if (r.count < 9) break;
			auto it = textures.find((int32_t)w[1]);
			if (it == textures.end() || !it->second.tex) { lastSkipped++; break; }
			float x = XY_X(w[2]) * s, y = XY_Y(w[2]) * s, x1 = x + WH_W(w[3]) * s, y1 = y + WH_H(w[3]) * s;
			float u0 = F32(w[4]), v0 = F32(w[5]), u1 = F32(w[6]), v1 = F32(w[7]);
			BeginItem(it->second.tex, clip);
			const float p[8] = { x, y, x1, y, x, y1, x1, y1 };
			const float uv[8] = { u0, v0, u1, v0, u0, v1, u1, v1 };
			const uint32_t c[4] = { w[8], w[8], w[8], w[8] };
			Quad(p, uv, c);
			break;
		}
		case POCKET_DRAW_OP_TEX_TRI: {
			if (r.count < 12) break;
			auto it = textures.find((int32_t)w[1]);
			if (it == textures.end() || !it->second.tex) { lastSkipped++; break; }
			BeginItem(it->second.tex, clip);
			const float p[6] = { XY_X(w[2]) * s, XY_Y(w[2]) * s, XY_X(w[5]) * s, XY_Y(w[5]) * s, XY_X(w[8]) * s, XY_Y(w[8]) * s };
			const float uv[6] = { F32(w[3]), F32(w[4]), F32(w[6]), F32(w[7]), F32(w[9]), F32(w[10]) };
			const uint32_t c[3] = { w[11], w[11], w[11] };
			Tri(p, uv, c);
			break;
		}
		case POCKET_DRAW_OP_TEXT_RUN:
		case POCKET_DRAW_OP_TEXT_RUN_XF: {
			pocket_draw_op op{ sizeof(pocket_draw_op), w, r.count, nullptr, 1 };
			uint32_t color;
			if (!text->LayoutRun(&op, s, placed, color)) break;
			bool xf = w[0] == POCKET_DRAW_OP_TEXT_RUN_XF && r.count >= 12;
			float ox = F32(w[2]) * s, oy = F32(w[3]) * s;
			float ma = 1, mb = 0, mc = 0, md = 1;
			if (xf) { ma = F32(w[8]); mb = F32(w[9]); mc = F32(w[10]); md = F32(w[11]); }
			for (const auto &g : placed) {
				const AtlasEntry *e = AtlasGet(g.key, g.img);
				if (!e) { lastSkipped++; continue; }
				BeginItem(atlas, clip);
				float gx0 = (float)g.x, gy0 = (float)g.y, gx1 = gx0 + e->w, gy1 = gy0 + e->h;
				float p[8] = { gx0, gy0, gx1, gy0, gx0, gy1, gx1, gy1 };
				if (xf) {
					for (int k = 0; k < 8; k += 2) {
						float dx = p[k] - ox, dy = p[k + 1] - oy;
						p[k] = ox + ma * dx + mc * dy;
						p[k + 1] = oy + mb * dx + md * dy;
					}
				}
				const float inv = 1.0f / ATLAS_SIZE;
				float u0 = e->x * inv, v0 = e->y * inv, u1 = (e->x + e->w) * inv, v1 = (e->y + e->h) * inv;
				const float uv[8] = { u0, v0, u1, v0, u0, v1, u1, v1 };
				// カラー絵文字は文字色の α だけ掛ける (CPU 版と同じ)
				uint32_t c0 = g.img->format == TVP_FONT_BITMAP_BGRA ? (color | 0x00ffffff) : color;
				const uint32_t c[4] = { c0, c0, c0, c0 };
				Quad(p, uv, c);
			}
			break;
		}
		default:
			// GLYPH_RUN (core の内蔵ビットマップフォント) は試作では描かない。文字はすべて TEXT_RUN で来る構成で使う
			lastSkipped++;
			break;
		}
	}
	return true;
}

bool PocketGpu::Draw(float x, float y, float scale, uint32_t width, uint32_t height) {
	if (!Available()) return false;
	if (scale <= 0) scale = 1;
	if (builtGeneration != generation || builtScale != scale) {
		Build(scale, width, height);
		if (atlasFull) {
			// アトラスが溢れたら空にして組み立て直す (1 フレームに入りきらない量は試作では考えない)
			AtlasReset();
			Build(scale, width, height);
		}
		// 空の描画項目を除く
		drawItems.clear();
		for (auto &it : items) if (it.indexCount) drawItems.push_back(it);
		builtGeneration = generation;
		builtScale = scale;
	}

	tTVPGpuMesh2DBatch batch{};
	batch.size = sizeof(batch);
	batch.itemSize = sizeof(tTVPGpuMesh2DItem);
	batch.matrix[0] = 1; batch.matrix[1] = 0; batch.matrix[2] = 0; batch.matrix[3] = 1; batch.matrix[4] = x; batch.matrix[5] = y;
	batch.opacity = 1.0f;
	batch.positions = positions.data();
	batch.texCoords = texCoords.data();
	batch.colors = colors.data();
	batch.vertexCount = (tjs_uint32)(positions.size() / 2);
	batch.indices = indices.data();
	batch.indexCount = (tjs_uint32)indices.size();
	batch.items = drawItems.data();
	batch.itemCount = (tjs_uint32)drawItems.size();
	lastItems = batch.itemCount;
	lastVertices = batch.vertexCount;
	return TVPGpuDrawMesh2D(&batch);
}

#endif // TVP_HAS_GPU_MESH2D_API
