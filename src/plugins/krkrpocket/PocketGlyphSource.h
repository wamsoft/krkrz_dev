// PocketJS の文字 (TEXT_RUN / TEXT_RUN_XF) をグリフ画像の並びにする口
//
// GPU 版の描画部 (PocketGpu) はエンジンに依らず、文字だけはエンジンのフォント機構に頼る。
// エンジンごとにこれを実装して渡す (吉里吉里Z は PocketText = glyphware)。
#pragma once

#include <cstdint>
#include <vector>

struct pocket_draw_op;

class PocketGlyphSource {
public:
	// 配置済みのグリフ 1 つ。x, y は画像の左上 (物理 px)
	struct Glyph {
		uint64_t key;            // 同じ画像なら同じ値 (アトラスのキー。フォント・グリフ・大きさ・太さを含める)
		int x, y;
		int width, height;
		const uint8_t *pixels;   // color = false: 1 byte/px のカバレッジ、true: B,G,R,A (α 掛け済み)。次の LayoutGlyphs まで有効
		bool color;              // カラー絵文字
	};
	// op を scale 倍の物理 px でグリフの並びにする (TEXT_RUN_XF の変形は呼ぶ側が掛ける)。
	// color は文字色 (ABGR)。命令が壊れていれば false
	virtual bool LayoutGlyphs(const pocket_draw_op *op, float scale, std::vector<Glyph> &out, uint32_t &color) = 0;

protected:
	~PocketGlyphSource() = default;
};
