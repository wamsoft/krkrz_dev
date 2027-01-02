# LottiePlayer

Lottie アニメーション (Bodymovin の JSON / zip で束ねた dotLottie) のプレイヤー

時計は持ちません。毎フレーム progress() に経過時間を渡し、真が返ったら render() で描きます。

## メンバー一覧

### コンストラクタ

- [LottiePlayer](#lottieplayer)

### プロパティ

- [width](#width)
- [height](#height)
- [origWidth](#origwidth)
- [origHeight](#origheight)
- [current](#current)
- [frame](#frame)
- [loop](#loop)
- [subframe](#subframe)
- [playing](#playing)
- [fps](#fps)
- [totalFrame](#totalframe)
- [duration](#duration)
- [markers](#markers)
- [animations](#animations)
- [animation](#animation)
- [segmentBegin](#segmentbegin)
- [segmentEnd](#segmentend)

### メソッド

- [open](#open)
- [close](#close)
- [setSize](#setsize)
- [play](#play)
- [stop](#stop)
- [progress](#progress)
- [setSegment](#setsegment)
- [clearSegment](#clearsegment)
- [setMarker](#setmarker)
- [render](#render)

---

### LottiePlayer

コンストラクタ

**解説**

コンストラクタ

---

### width

プロパティ \ アクセス: `r/w`

**解説**

描画する幅

---

### height

プロパティ \ アクセス: `r/w`

**解説**

描画する高さ

---

### origWidth

プロパティ \ アクセス: `r`

**解説**

素材の幅

---

### origHeight

プロパティ \ アクセス: `r`

**解説**

素材の高さ

---

### current

プロパティ \ アクセス: `r/w`

**解説**

現在位置 (ミリ秒)

---

### frame

プロパティ \ アクセス: `r/w`

**解説**

現在位置 (コマ)

---

### loop

プロパティ \ アクセス: `r/w`

**解説**

ループするか

---

### subframe

プロパティ \ アクセス: `r/w`

**解説**

真ならコマの間も補間して描く。既定は偽 (素材の fps のコマ単位)

---

### playing

プロパティ \ アクセス: `r`

**解説**

再生中か。ループなしで終端に達すると偽

---

### fps

プロパティ \ アクセス: `r`

**解説**

素材の fps

---

### totalFrame

プロパティ \ アクセス: `r`

**解説**

総コマ数

---

### duration

プロパティ \ アクセス: `r`

**解説**

長さ (ミリ秒)

---

### markers

プロパティ \ アクセス: `r`

**解説**

マーカー一覧 [ %[ name, begin, end ], ... ]

---

### animations

プロパティ \ アクセス: `r`

**解説**

dotLottie に入っているアニメーションの id の配列。素の JSON では空

---

### animation

プロパティ \ アクセス: `r`

**解説**

読み込んだアニメーションの id。素の JSON では空文字

---

### segmentBegin

プロパティ \ アクセス: `r`

**解説**

再生区間の先頭コマ

---

### segmentEnd

プロパティ \ アクセス: `r`

**解説**

再生区間の最後のコマ

---

### open

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `filename` | `&nbsp;` | ファイル名 (吉里吉里のストレージ名)<br>dotLottie は中の画像・フォントごと読みます。素の JSON が参照する外部の画像・フォントは、<br>JSON からの相対パス、無ければファイル名だけで検索パスから探します。<br>使える画像は PNG / JPEG / SVG です。読めない画像は表示されず、ログに出ます。<br>フォントはプラグインの終了まで保持されます (同じものは使い回します)。 |
| `animation` | `void` | dotLottie の中のアニメーションの id。省略すると既定 (無ければ先頭) のもの |

**戻り値**

成功なら真。読めない形式や、指定した id が無いときは偽

**解説**

読み込み。読み込み済みのものは閉じます。

---

### close

メソッド

**解説**

閉じる

---

### setSize

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |

**解説**

描画する大きさの指定。縦横比は保たず、この大きさに引き伸ばします。

読み込み直後は元の大きさ (origWidth, origHeight) です。

---

### play

メソッド

**解説**

再生開始。終端にいるときは区間の先頭へ戻ります

---

### stop

メソッド

**解説**

停止。位置はそのまま

---

### progress

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `ms` | `&nbsp;` | 経過時間 (ミリ秒) |

**戻り値**

絵が変わったら真 (render() が必要)

**解説**

時間を進める

---

### setSegment

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `begin` | `&nbsp;` |  |
| `end` | `&nbsp;` |  |

**解説**

再生区間の指定 (コマ)

---

### clearSegment

メソッド

**解説**

再生区間を全体に戻す

---

### setMarker

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` |  |

**戻り値**

マーカーが無ければ偽

**解説**

マーカー名で再生区間を指定。長さ 0 のマーカーは、そこから最後までになります。

---

### render

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `layer` | `&nbsp;` | 描画先レイヤ |
| `left` | `0` | 描画位置 |
| `top` | `0` | 描画位置 |

**解説**

レイヤへ描画。描画範囲は (透明部分も含めて) 上書きされます。

レイヤの大きさは変えないので、先に setImageSize しておきます。

---
