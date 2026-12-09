/*---------------------------------------------------------------------------
 * 外部描画部 (プラグイン) へ GPU を渡す口: 純 C の関数表
 *
 * ホスト (エンジン) が kzgpu_host_api を用意して描画部へ渡す。描画部はこの表だけを
 * 見て描くので、一度ビルドすればどのエンジンにも差し込める。
 * 吉里吉里Z の TVPGpu* 関数 (GpuPluginIntf.h) と同じ意味・同じ構造体の配置。
 *
 * 決まり:
 *   - コマンドバッファの送信 (Submit) はホストだけが行う。描画部は送信しない
 *   - 深度・MSAA の描画先は描画部が自分で持つ (ホストの描画先は色とステンシルだけ)
 *   - 色は α を掛け済み (premultiplied) で扱う
 *   - テクスチャのハンドル (kzgpu_texture_info::texture) はフレームをまたいで持たない
 *   - メインスレッドからだけ呼ぶ
 *   - 構造体は先頭の size で版を見分ける。足すときは末尾に足し、古い呼び出し側が壊れないようにする
 *-------------------------------------------------------------------------*/
#ifndef KZGPU_HOST_API_H
#define KZGPU_HOST_API_H

#include <stdint.h>
#include "kzgpu_mesh2d.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KZGPU_HOST_API_VERSION 1

/* kzgpu_texture_info::flags */
#define KZGPU_TEXTURE_RENDER_TARGET  0x00000001   /* 描画先 (色の書き込み先) にできる */

/* kzgpu_host_api::log の level */
#define KZGPU_LOG_DEBUG  0
#define KZGPU_LOG_INFO   1
#define KZGPU_LOG_WARN   2
#define KZGPU_LOG_ERROR  3

/* GPU テクスチャの情報。呼ぶ側が size に sizeof(kzgpu_texture_info) を入れて渡す
 * (ホストはその大きさまで書く)。吉里吉里Z の tTVPGpuTextureInfo と同じ配置 */
typedef struct kzgpu_texture_info {
	uint32_t size;
	void *texture;                /* SDL_GPUTexture* */
	uint32_t format;              /* SDL_GPUTextureFormat */
	uint32_t width, height;       /* 描画に使う大きさ */
	uint32_t memoryWidth, memoryHeight;   /* 実体の大きさ */
	uint32_t flags;               /* KZGPU_TEXTURE_* */
} kzgpu_texture_info;

typedef struct kzgpu_host_api {
	uint32_t size;                /* = sizeof(kzgpu_host_api) (ホストが入れる) */
	uint32_t version;             /* KZGPU_HOST_API_VERSION */

	/* SDL_GPUDevice*。GPU が使えなければ NULL */
	void *(*getDevice)(void);
	/* デバイスが受け付けるシェーダー形式 (SDL_GPUShaderFormat のビット和) */
	uint32_t (*getShaderFormats)(void);
	/* いま描画中の描画先。描画中でなければ 0 */
	int (*getCurrentTarget)(kzgpu_texture_info *info);

	/* コマンドバッファ (SDL_GPUCommandBuffer*) を借りる。ホストはそこまでの描画を積んでから返す。
	 * endExternal までの間、ホストの描画・転送は使えない。借りたものを送信してはいけない */
	void *(*beginExternal)(void);
	void (*endExternal)(void);

	/* 2D メッシュ用のテクスチャ (中身は透明)。flags は KZGPU_MESH2D_TEXTURE_*。失敗は NULL */
	void *(*createMesh2DTexture)(uint32_t width, uint32_t height, uint32_t flags);
	/* 範囲を書き換える。1 行目が上、pixelFormat は KZGPU_MESH2D_PIXEL_*。描画中にも呼べる */
	int (*updateMesh2DTexture)(void *texture, uint32_t x, uint32_t y, uint32_t width, uint32_t height,
		const void *pixels, int32_t pitch, uint32_t pixelFormat);
	/* 手放す (描画に使った直後でもよい) */
	void (*releaseMesh2DTexture)(void *texture);
	/* いま描画中の描画先へ描く (ホストの行列と矩形クリップが効く)。描画中でなければ 0 */
	int (*drawMesh2D)(const kzgpu_mesh2d_batch *batch);

	/* ホストのログへ出す (KZGPU_LOG_*、UTF-8) */
	void (*log)(int level, const char *message);
} kzgpu_host_api;

/* 描画部が公開する入口の型 (名前はエンジンごとに決める)。成功なら 0 以外 */
typedef int (*kzgpu_plugin_attach_fn)(const kzgpu_host_api *api);

#ifdef __cplusplus
}
#endif

#endif
