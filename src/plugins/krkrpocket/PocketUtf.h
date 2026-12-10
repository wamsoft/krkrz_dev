// UTF-8 と吉里吉里の文字列 (UTF-16) の相互変換 (中身は kzpocket/Utf.h)
#pragma once

#include "tp_stub.h"
#include <kzpocket/Utf.h>
#include <string>

inline uint32_t PocketNextCodepoint(const std::string &s, size_t &pos) { return kzpocket::NextCodepoint(s, pos); }

inline ttstr PocketUtf8ToTtstr(const std::string &s) {
	std::u16string w = kzpocket::Utf8ToUtf16(s);
	return ttstr((const tjs_char *)w.c_str());
}

inline std::string PocketTtstrToUtf8(const ttstr &s) {
	return kzpocket::Utf16ToUtf8((const char16_t *)s.c_str());
}
