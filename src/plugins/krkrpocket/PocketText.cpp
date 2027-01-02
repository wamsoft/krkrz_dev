#include "PocketText.h"
#include "PocketUtf.h"

#include <cstring>
#include <vector>
#include "krkrz_log.h"

PocketText::PocketText(const ttstr &fontNames) {
	chain = TVPFontAcquireFaceChain(fontNames);
	if (!chain || TVPFontChainCount(chain) <= 0)
		KRKRZ_LOG_WARNING(TJS_W("no font face resolved for PocketJS text"));
}

PocketText::~PocketText() {
	if (chain) TVPFontReleaseFaceChain(chain);
}

namespace {
class ShapeSink : public iTVPFontShapeSink {
public:
	std::vector<tTVPFontShapedGlyph> glyphs;
	float width = 0, ascent = 0, descent = 0;
	void TJS_INTF_METHOD Begin(tjs_int count, float w, float a, float d) override {
		glyphs.reserve(count); width = w; ascent = a; descent = d;
	}
	void TJS_INTF_METHOD Glyph(const tTVPFontShapedGlyph &g) override { glyphs.push_back(g); }
};
} // namespace

bool PocketText::ShapeLine(const std::string &utf8line, int px, ShapedLine &out) {
	out = ShapedLine();
	if (!chain) return false;
	if (utf8line.empty()) {
		if (TVPFontChainCount(chain) > 0) {
			tTVPFontLineMetrics m;
			if (TVPFontGetLineMetrics(TVPFontChainFaceAt(chain, 0), px, &m)) { out.ascent = m.Ascent; out.descent = m.Descent; }
		}
		return true;
	}
	ShapeSink sink;
	if (!TVPFontShapeLine(chain, PocketUtf8ToTtstr(utf8line), px, TVP_FONT_BASEDIR_AUTO, &sink)) return false;
	out.width = sink.width; out.ascent = sink.ascent; out.descent = sink.descent;
	out.glyphs.reserve(sink.glyphs.size());
	for (const auto &g : sink.glyphs)
		out.glyphs.push_back(ShapedGlyph{ g.GlyphId, (int)g.FaceIndexInChain, g.X + g.XOffset, g.Y + g.YOffset, g.Advance, g.Cluster });
	return true;
}

bool PocketText::RenderGlyph(int face, uint32_t gid, int px, bool bold, GlyphBitmap &out) {
	tTVPFontFaceHandle handle = chain ? TVPFontChainFaceAt(chain, face) : nullptr;
	tTVPFontGlyphBitmap bmp;
	if (!handle || !TVPFontGetGlyphBitmap(handle, gid, px, true, bold, false, &bmp)) return false;
	out.color = bmp.Format == TVP_FONT_BITMAP_BGRA;
	int bpp = out.color ? 4 : 1;
	out.left = bmp.Left; out.top = bmp.Top; out.width = bmp.Width; out.height = bmp.Height;
	out.pixels.resize((size_t)bmp.Width * bmp.Height * bpp);
	for (int r = 0; r < bmp.Height; r++) {
		const uint8_t *src = bmp.Pitch >= 0 ? bmp.Buffer + (size_t)r * bmp.Pitch
			: bmp.Buffer + (size_t)(bmp.Height - 1 - r) * (size_t)(-bmp.Pitch);
		memcpy(out.pixels.data() + (size_t)r * bmp.Width * bpp, src, (size_t)bmp.Width * bpp);
	}
	return true;
}
