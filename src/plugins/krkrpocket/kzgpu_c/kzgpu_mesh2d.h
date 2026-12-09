/*---------------------------------------------------------------------------
 * kzgpu: 2D メッシュ描画の構造体と定数 (純 C)
 *
 * «テクスチャ付き 2D メッシュ + 合成モード + ステンシルのマスク» の列。
 * 吉里吉里Z の tTVPGpuMesh2DBatch / tTVPGpuMesh2DItem (GpuPluginIntf.h) と
 * メモリ配置・定数値とも同じ (tjs_uint32 = uint32_t、tjs_int32 = int32_t)。
 * モーション系・Live2D・PocketJS などの描画部はこの形で組み立てて渡す。
 *-------------------------------------------------------------------------*/
#ifndef KZGPU_MESH2D_H
#define KZGPU_MESH2D_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define KZGPU_MESH2D_ITEM_DRAW            0   /* メッシュを描く */
#define KZGPU_MESH2D_ITEM_CLEAR_STENCIL   1   /* ステンシルを stencilRef で塗りつぶす (マスクを作り始める) */

#define KZGPU_MESH2D_FLAG_CLIP            0x00000001   /* clip の矩形で切る */
#define KZGPU_MESH2D_FLAG_ALPHA_MULADD    0x00000002   /* マスクの形を書くとき α = α * alphaMul + alphaAdd */
#define KZGPU_MESH2D_FLAG_TRIANGLE_STRIP  0x00000004   /* インデックスを三角形の帯として読む (無ければ三角形の列) */

#define KZGPU_MESH2D_BLEND_ALPHA          0   /* 通常 */
#define KZGPU_MESH2D_BLEND_OPAQUE         1   /* 合成しない (上書き) */
#define KZGPU_MESH2D_BLEND_ADD_ALPHA      2   /* 加算 (src * a + dst) */
#define KZGPU_MESH2D_BLEND_ADD            3   /* 加算 (src + dst) */
#define KZGPU_MESH2D_BLEND_SUBTRACT       4   /* 減算 (dst - src * a) */
#define KZGPU_MESH2D_BLEND_MULTIPLY       5   /* 乗算。post に MUL_ALPHA を組み合わせる */
#define KZGPU_MESH2D_BLEND_SCREEN         6   /* スクリーン。post に MUL_ALPHA を組み合わせる */
#define KZGPU_MESH2D_BLEND_EMBED          7   /* 描画先の不透明な部分の隙間へ流し込む */
#define KZGPU_MESH2D_BLEND_PREMULTIPLIED  8   /* α を掛け済みの画素の通常合成 */

#define KZGPU_MESH2D_STENCIL_NONE         0   /* 使わない */
#define KZGPU_MESH2D_STENCIL_WRITE        1   /* 形を書く: ステンシルを stencilRef にする (色は書かない) */
#define KZGPU_MESH2D_STENCIL_INCREMENT    2   /* 形を書く: stencilRef と同じところを +1 */
#define KZGPU_MESH2D_STENCIL_DECREMENT    3   /* 形を書く: stencilRef と同じところを -1 */
#define KZGPU_MESH2D_STENCIL_TEST         4   /* stencilRef と同じところにだけ色を書く */

#define KZGPU_MESH2D_FILTER_NONE          0
#define KZGPU_MESH2D_FILTER_BLEND         1   /* filterColor へ寄せる */
#define KZGPU_MESH2D_FILTER_ADD           2
#define KZGPU_MESH2D_FILTER_SUBTRACT      3
#define KZGPU_MESH2D_FILTER_NEGATE        4   /* 色を反転する */
#define KZGPU_MESH2D_FILTER_GRAYSCALE     5   /* 頂点色を掛ける前にグレースケールにする */

#define KZGPU_MESH2D_POST_NONE            0
#define KZGPU_MESH2D_POST_INVERT          1   /* rgb = 1 - rgb */
#define KZGPU_MESH2D_POST_MUL_ALPHA       2   /* rgb *= a */
#define KZGPU_MESH2D_POST_ALPHA_CUTOFF    3   /* a が 0 の画素を捨てる */

#define KZGPU_MESH2D_TEXTURE_MIPMAPS      0x00000001   /* ミップマップを持つ (書き換えるたびに作り直す) */
#define KZGPU_MESH2D_TEXTURE_RGBA         0x00000002   /* R,G,B,A の実テクスチャで持つ (RGBA で更新するとき並べ替えが要らない)。kzgpu で追加 */

#define KZGPU_MESH2D_PIXEL_BGRA           0   /* B,G,R,A */
#define KZGPU_MESH2D_PIXEL_RGBA           1   /* R,G,B,A */

typedef struct kzgpu_mesh2d_item {
	uint32_t type;             /* KZGPU_MESH2D_ITEM_* */
	uint32_t flags;            /* KZGPU_MESH2D_FLAG_* */
	void *texture;             /* Mesh2DRenderer::CreateTexture の戻り値。NULL なら白 */
	uint32_t blend;            /* KZGPU_MESH2D_BLEND_* */
	uint32_t stencil;          /* KZGPU_MESH2D_STENCIL_* */
	uint32_t stencilRef;       /* ステンシルの参照値 (CLEAR_STENCIL では塗りつぶす値) */
	uint32_t firstIndex;       /* インデックス配列の開始位置 */
	uint32_t indexCount;
	int32_t baseVertex;        /* インデックスに足す値 */
	uint32_t filter;           /* KZGPU_MESH2D_FILTER_* */
	uint32_t post;             /* KZGPU_MESH2D_POST_* */
	float colorScale;          /* 頂点色の rgb の倍率 (頂点色 2 倍なら 2) */
	float filterColor[4];      /* 色フィルタの色 (0〜1)。a が強さ */
	float screenColor[3];      /* スクリーン色 (0〜1)。使わなければ 0 */
	float alphaMul, alphaAdd;  /* KZGPU_MESH2D_FLAG_ALPHA_MULADD のとき */
	float clip[4];             /* left, top, right, bottom (メッシュの座標。KZGPU_MESH2D_FLAG_CLIP のとき) */
} kzgpu_mesh2d_item;

typedef struct kzgpu_mesh2d_batch {
	uint32_t size;             /* = sizeof(kzgpu_mesh2d_batch) */
	uint32_t itemSize;         /* = sizeof(kzgpu_mesh2d_item) */
	float matrix[6];           /* x' = m0*x + m2*y + m4, y' = m1*x + m3*y + m5 */
	float opacity;             /* 全体の不透明度 (0〜1) */
	float maskThreshold;       /* マスクの形に入れる α の下限 (0 なら 64/255) */
	const float *positions;    /* x, y を vertexCount 組 */
	const float *texCoords;    /* u, v を vertexCount 組 (左上が 0,0) */
	const uint32_t *colors;    /* 頂点色 (メモリ上 R,G,B,A)。NULL なら白 */
	uint32_t vertexCount;
	const uint32_t *indices;
	uint32_t indexCount;
	const kzgpu_mesh2d_item *items;
	uint32_t itemCount;
} kzgpu_mesh2d_batch;

#ifdef __cplusplus
}
#endif

#endif
