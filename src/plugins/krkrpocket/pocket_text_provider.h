// PocketJS アーカイブに追加した「ホストの文字計測・折り返し」の口 (研究用の拡張)。
// 対応するアーカイブ側は pocketjs の programs/sdk/archive/src/text.rs。
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <pocket/runtime.h>

#ifdef __cplusplus
extern "C" {
#endif

// (context, utf8, length, slot, tracking, line_height, out[2]) -> status
// out[0] = いちばん広い行の幅、out[1] = 全体の高さ (論理 px)。line_height が NaN ならスロットの既定値
typedef int32_t (*pocket_text_measure_fn)(void *context, const uint8_t *text, size_t length, uint32_t slot,
	float tracking, float line_height, float *out);
// (context, utf8, length, slot, max_width, breaks, capacity, count) -> status
// 折り返し位置 (UTF-16 単位、昇順) を書く。count が capacity を超えたら呼び出し側が広げて再呼び出しする
typedef int32_t (*pocket_text_wrap_fn)(void *context, const uint8_t *text, size_t length, uint32_t slot,
	float max_width, uint32_t *breaks, size_t capacity, size_t *count);

typedef struct pocket_text_provider_v1 {
	size_t struct_size;
	pocket_text_measure_fn measure;
	pocket_text_wrap_fn wrap;
} pocket_text_provider_v1;

int32_t pocket_runtime_set_text_provider(pocket_runtime *runtime, const pocket_text_provider_v1 *provider, void *context);

#ifdef __cplusplus
}
#endif
