// PocketJS の文字を吉里吉里Z のフォント機構 (glyphware: HarfBuzz シェイピング + フォールバック連鎖) で
// 計測・折り返し・描画する
#pragma once

#include "tp_stub.h"
#include "PocketGlyphSource.h"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

struct pocket_surface;
struct pocket_draw_op;

class PocketText : public PocketGlyphSource {
public:
	explicit PocketText(const ttstr &fontNames);
	~PocketText();

	// PocketJS のフォントスロット → ピクセルサイズ・太字
	static void SlotStyle(uint32_t slot, int &px, bool &bold);

	// 文字列 (改行を含みうる) の最大行幅と全体の高さ
	void Measure(const std::string &utf8, uint32_t slot, float tracking, float lineHeight, float &w, float &h);
	// 折り返し位置 (UTF-16 単位、昇順)
	void Wrap(const std::string &utf8, uint32_t slot, float maxWidth, std::vector<uint32_t> &breaks);
	// TEXT_RUN / TEXT_RUN_XF を RGBA8888 の面へ描く。clip は物理 px の矩形 [x0,y0,x1,y1)
	void Paint(const pocket_draw_op *op, pocket_surface *surface, const int clip[4]);

	// グリフ画像 (GRAY = 1 byte/px のカバレッジ、BGRA = 前乗算のカラー)
	struct GlyphImage { int format = 0, left = 0, top = 0, width = 0, height = 0; std::vector<uint8_t> pixels; bool valid = false; };
	// 配置済みのグリフ 1 つ。x, y は画像の左上 (物理 px)。img は次の LayoutRun まで有効
	struct PlacedGlyph { uint64_t key; const GlyphImage *img; int x, y; };
	// TEXT_RUN / TEXT_RUN_XF を、scale 倍の物理 px でグリフの並びにする (TEXT_RUN_XF の変形は無視)。
	// color は文字色 (ABGR)。命令が壊れていれば false
	bool LayoutRun(const pocket_draw_op *op, float scale, std::vector<PlacedGlyph> &out, uint32_t &color);
	// GPU 版の描画部 (PocketGpu) 向け: LayoutRun の結果を PocketGlyphSource の形にする
	bool LayoutGlyphs(const pocket_draw_op *op, float scale, std::vector<PocketGlyphSource::Glyph> &out, uint32_t &color) override;

private:
	struct Glyph { uint32_t gid; int face; float x, y, advance; uint32_t cluster; };
	struct Line { std::vector<Glyph> glyphs; float width = 0, ascent = 0, descent = 0; };

	tTVPFontFaceChainHandle chain = nullptr;
	// シェイピング結果のキャッシュ (キー = ピクセルサイズ + 行の UTF-8)。毎フレーム描き直すので必須
	std::unordered_map<std::string, Line> cache;
	// グリフ画像のキャッシュ (キー = face 番号, gid, px, bold)。glyphware の Buffer は次の取得で無効になるので複製して持つ
	std::unordered_map<uint64_t, GlyphImage> glyphCache;
	std::vector<PlacedGlyph> placedTmp;   // LayoutGlyphs の作業用
	const GlyphImage &GetGlyph(int face, uint32_t gid, int px, bool bold, uint64_t &key);

	void Shape(const std::string &utf8line, int px, Line &out);
	void ShapeUncached(const std::string &utf8line, int px, Line &out);
	float DefaultLineHeight(int px);
};
