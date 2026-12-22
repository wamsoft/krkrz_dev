// PocketJS の文字を吉里吉里Z のフォント機構 (glyphware: HarfBuzz シェイピング + フォールバック連鎖) で扱う
//
// 計測・折り返し・配置の規則は kzpocket の ShapedTextSource (エンジン共通) が持つ。ここは 1 行のシェイピングと
// グリフ画像を本体のフォント機構 (TVPFont*) から取るだけ
#pragma once

#include "tp_stub.h"
#include <kzpocket/ShapedTextSource.h>

class PocketText : public kzpocket::ShapedTextSource {
public:
	explicit PocketText(const ttstr &fontNames);
	~PocketText();

protected:
	bool ShapeLine(const std::string &utf8, int px, ShapedLine &out) override;
	bool RenderGlyph(int face, uint32_t gid, int px, bool bold, GlyphBitmap &out) override;

private:
	tTVPFontFaceChainHandle chain = nullptr;
};
