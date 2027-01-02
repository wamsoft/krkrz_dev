# Threepp.GPURenderer

SDL_GPU レンダラー (SDL_GPU 版の本体用、試作)

本体が SDL_GPU 版 (Canvas を SDL_GPU で動かすビルド) のときに、VRM / glTF を
SDL_GPU で描く。呼び方は GLRenderer と同じで、GLCompositor.capture のコールバックの
中で onBeginScene / render / onEndScene を呼ぶ (onBeginScene / onEndScene は何もしない)。
VRM / glTF 表示向けの描画部で、MToon (輪郭線を含む)・スキニング・モーフ・表情の UV 移動・
乗算色に対応する。MToon 以外のマテリアルは色・map・emissive だけを固定ライトで描く簡易表示で、
シーンのライト・影・PBR は使わない。SDL_GPU 版でない本体では作れない (例外)。

## メンバー一覧

### コンストラクタ

- [GPURenderer](#gpurenderer)

### プロパティ

- [autoClear](#autoclear)
- [sampleCount](#samplecount)
- [lastError](#lasterror)
- [drawCount](#drawcount)
- [meshCount](#meshcount)
- [statsText](#statstext)

### メソッド

- [isAvailable](#isavailable)
- [render](#render)
- [renderTo](#renderto)
- [setClearColor](#setclearcolor)
- [setSampleCount](#setsamplecount)
- [onBeginScene](#onbeginscene)
- [onEndScene](#onendscene)
- [setSize](#setsize)
- [dispose](#dispose)

---

### GPURenderer

コンストラクタ

---

### autoClear

プロパティ \ アクセス: `r/w`

**解説**

描く前に消すか (既定 true。false なら描画先の内容の上に描く)

---

### sampleCount

プロパティ \ アクセス: `r/w`

**解説**

(読み取り専用) setSampleCount で指定した数

---

### lastError

プロパティ \ アクセス: `r/w`

**解説**

(読み取り専用) 直前の render の失敗理由

---

### drawCount

プロパティ \ アクセス: `r/w`

**解説**

(読み取り専用) 直前の render の描画呼び出しの数 (輪郭線を含む)

---

### meshCount

プロパティ \ アクセス: `r/w`

**解説**

(読み取り専用) 直前の render で描いたメッシュの数

---

### statsText

プロパティ \ アクセス: `r/w`

**解説**

(読み取り専用) 直前の render の CPU 時間と転送量 (確認用の文字列 "prepare=.. upload=.. record=.. bytes=.."。時間はミリ秒)

---

### isAvailable

メソッド

---

### render

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `scene` | `&nbsp;` |  |
| `camera` | `&nbsp;` |  |

**戻り値**

描けたら true

**解説**

いま描画中の Canvas の描画先 (GLCompositor.capture のコールバック中など) へ描く

---

### renderTo

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `target` | `&nbsp;` |  |
| `scene` | `&nbsp;` |  |
| `camera` | `&nbsp;` |  |

**戻り値**

描けたら true

**解説**

Texture / Offscreen (描画先にできるもの) へ直接描く

---

### setClearColor

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `color` | `&nbsp;` | 色 (0xRRGGBB) |
| `alpha` | `&nbsp;` | アルファ値 |

**解説**

クリアカラーを設定 (autoClear が true のとき、描く前にこの色で消す)

---

### setSampleCount

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `count` | `&nbsp;` |  |

**解説**

MSAA のサンプル数 (1 / 2 / 4 / 8。使えない数は下げる。既定 1)

autoClear が false のときは使わない

---

### onBeginScene

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |

**解説**

GLRenderer との互換 (何もしない)

---

### onEndScene

メソッド

**解説**

GLRenderer との互換 (何もしない)

---

### setSize

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |

**解説**

GLRenderer との互換 (何もしない。大きさは描画先から決まる)

---

### dispose

メソッド

**解説**

GPU のリソース (メッシュ・テクスチャ・パイプライン) を手放す

---
