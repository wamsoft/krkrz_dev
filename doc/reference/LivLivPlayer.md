# LivLivPlayer

LivLiv 形式の 2.5D キャラクターを動かして描く。

座標は特に断りがない限り描画先 ( Canvas ) のピクセル座標で、左上が原点。
モデルを読み込む前に、モデルが要るメソッドを呼ぶと例外になる。

## メンバー一覧

### コンストラクタ

- [LivLivPlayer](#livlivplayer)

### プロパティ

- [loaded](#loaded)
- [storage](#storage)
- [language](#language)
- [name](#name)
- [author](#author)
- [license](#license)
- [licenseText](#licensetext)
- [width](#width)
- [height](#height)
- [fullBody](#fullbody)
- [warnings](#warnings)
- [parameters](#parameters)
- [expressions](#expressions)
- [expression](#expression)
- [actions](#actions)
- [acting](#acting)
- [toggles](#toggles)
- [layers](#layers)
- [idle](#idle)
- [away](#away)
- [attend](#attend)
- [bodyMotion](#bodymotion)
- [talkMotion](#talkmotion)
- [talkBounce](#talkbounce)
- [physicsScale](#physicsscale)

### メソッド

- [available](#available)
- [load](#load)
- [clear](#clear)
- [clone](#clone)
- [getFrame](#getframe)
- [setMatrix](#setmatrix)
- [fit](#fit)
- [setMove](#setmove)
- [progress](#progress)
- [prepare](#prepare)
- [restoreTextures](#restoretextures)
- [render](#render)
- [resetPhysics](#resetphysics)
- [setParameter](#setparameter)
- [getParameter](#getparameter)
- [getShownParameter](#getshownparameter)
- [setTuning](#settuning)
- [getTuning](#gettuning)
- [setExpression](#setexpression)
- [act](#act)
- [blink](#blink)
- [setToggle](#settoggle)
- [setLayerVisible](#setlayervisible)
- [setMouth](#setmouth)
- [lookAt](#lookat)
- [pointer](#pointer)
- [lookAway](#lookaway)
- [poke](#poke)
- [touch](#touch)
- [hitTest](#hittest)
- [getAnchor](#getanchor)

---

### LivLivPlayer

コンストラクタ

**解説**

コンストラクタ

---

### loaded

プロパティ \ アクセス: `r`

**解説**

モデルを読み込んでいるか

---

### storage

プロパティ \ アクセス: `r`

**解説**

読み込んだストレージ名

---

### language

プロパティ \ アクセス: `r/w`

**解説**

表示名に使う言語 ( "ja" "en" など )。load の前に設定する。既定は "ja"

---

### name

プロパティ \ アクセス: `r`

**解説**

モデルの名前

---

### author

プロパティ \ アクセス: `r`

**解説**

モデルの作者

---

### license

プロパティ \ アクセス: `r`

**解説**

モデルのライセンス名

---

### licenseText

プロパティ \ アクセス: `r`

**解説**

モデルのライセンスの本文

---

### width

プロパティ \ アクセス: `r`

**解説**

モデルの原画の幅

---

### height

プロパティ \ アクセス: `r`

**解説**

モデルの原画の高さ

---

### fullBody

プロパティ \ アクセス: `r`

**解説**

全身のモデルか

---

### warnings

プロパティ \ アクセス: `r`

**解説**

読み込み時の警告 ( 文字列の配列 )

---

### parameters

プロパティ \ アクセス: `r`

**解説**

パラメータの一覧 ( %[name, min, max, value] の配列。value は既定値 )

---

### expressions

プロパティ \ アクセス: `r`

**解説**

表情の一覧 ( %[id, label] の配列 )

---

### expression

プロパティ \ アクセス: `r`

**解説**

いまの表情の id

---

### actions

プロパティ \ アクセス: `r`

**解説**

動作の名前の配列

---

### acting

プロパティ \ アクセス: `r`

**解説**

動作中か

---

### toggles

プロパティ \ アクセス: `r`

**解説**

着せ替えなどの切り替えの一覧 ( %[id, group, label, on, initial] の配列 )

---

### layers

プロパティ \ アクセス: `r`

**解説**

部位の一覧 ( %[id, name, visible] の配列 )

---

### idle

プロパティ \ アクセス: `r/w`

**解説**

待機の動き ( 瞬き・呼吸・視線など ) をするか

---

### away

プロパティ \ アクセス: `r/w`

**解説**

目を閉じて休んでいるか

---

### attend

プロパティ \ アクセス: `r/w`

**解説**

視線の追い方。真 ( 既定 ) なら目が先に動き頭は控えめ、偽なら頭ごと向く

---

### bodyMotion

プロパティ \ アクセス: `r/w`

**解説**

体の動きの量 0〜1

---

### talkMotion

プロパティ \ アクセス: `r/w`

**解説**

話しているときの頭の動きの量。0 で口だけ動く

---

### talkBounce

プロパティ \ アクセス: `r/w`

**解説**

話しているときに体を弾ませるか

---

### physicsScale

プロパティ \ アクセス: `r/w`

**解説**

揺れの量の倍率

---

### available

メソッド

**解説**

この本体で描画できるか ( OpenGL ES 版または SDL_GPU 版の本体で真 )

---

### load

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `storage` | `&nbsp;` | model.json または .livliv ( ZIP ) のストレージ名 |

**解説**

モデルを読み込む。失敗すると例外になり、前のモデルはそのまま残る

---

### clear

メソッド

**解説**

モデルを破棄する

---

### clone

メソッド

**戻り値**

新しい LivLivPlayer

**解説**

同じモデルの LivLivPlayer をもう 1 つ作る。画像は共有し、姿勢と表情は初めの状態になる

---

### getFrame

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `mode` | `"frame"` | "frame" ( 既定 ) / "whole" ( 全身 ) / "knee" ( 膝上 ) |

**戻り値**

%[left, top, width, height]

**解説**

モデルの座標での枠を得る

---

### setMatrix

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `m11` | `&nbsp;` |  |
| `m12` | `&nbsp;` |  |
| `m13` | `&nbsp;` |  |
| `m21` | `&nbsp;` |  |
| `m22` | `&nbsp;` |  |
| `m23` | `&nbsp;` |  |

**解説**

モデルの座標から描画先への変換を設定する

x' = m11*x + m12*y + m13、y' = m21*x + m22*y + m23

---

### fit

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `left` | `&nbsp;` |  |
| `top` | `&nbsp;` |  |
| `width` | `&nbsp;` |  |
| `height` | `&nbsp;` |  |
| `mode` | `"frame"` | getFrame と同じ |

**解説**

枠に収まる変換を設定する。縦横比は保ち、左右は中央、上下は下辺に揃える

---

### setMove

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |
| `scale` | `1` |  |

**解説**

立ち位置のずれと大きさを設定する ( モデルの座標 )

---

### progress

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `tick` | `&nbsp;` | ミリ秒。1 回で進むのは最大 1000 |

**解説**

時間を進める

---

### prepare

メソッド

**解説**

画像を GPU へ送る。呼ばなければ最初の render で送る

---

### restoreTextures

メソッド

**解説**

画像を GPU へ送り直す。描画デバイスを切り替えて中身が失われたときに呼ぶ

---

### render

メソッド

**戻り値**

描けたら真。描画中の Canvas が無ければ偽

**解説**

いま描いている Canvas へ描く。

描画デバイスの onDraw か GLCompositor.capture のコールバックの中で呼ぶ

---

### resetPhysics

メソッド

**解説**

髪などの揺れを止めて初めの状態に戻す

---

### setParameter

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | angleX / eyeBallX / mouthOpen など ( parameters を参照 ) |
| `value` | `&nbsp;` |  |

**解説**

パラメータの元の値を設定する。待機や動作の動きはこの値に足される。知らない名前は例外になる

---

### getParameter

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` |  |

**解説**

setParameter で設定した値を得る

---

### getShownParameter

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` |  |

**解説**

動きを足したあとの、実際に表示している値を得る

---

### setTuning

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | turn nod hair hairFront hairBack hairSway hairRest blink expr mouth breath gaze fringe<br>parts partsEar partsCheek partsMass lashBounce shading bangsShadow relief fullBodyWave hairWave<br>talkCoupling eyeJelly eyeShine |
| `value` | `&nbsp;` |  |

**戻り値**

名前が正しければ真

**解説**

動きや陰影の効き具合を設定する。value を省くとモデルの既定に戻る

---

### getTuning

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` |  |

**解説**

効き具合を得る。決まっていなければ void

---

### setExpression

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` | 表情の id。void で元に戻す |
| `weight` | `1` | 強さ 0〜1 |
| `speed` | `1` | 切り替えの速さの倍率 |
| `blink` | `false` | 真なら瞬きに合わせて切り替える |

**戻り値**

その表情があれば真

**解説**

表情を変える

---

### act

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` |  |
| `strength` | `1` |  |

**戻り値**

その動作があれば真

**解説**

動作をさせる

---

### blink

メソッド

**解説**

瞬きをさせる

---

### setToggle

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` |  |
| `on` | `&nbsp;` |  |
| `instant` | `false` | 真なら徐々に変えず、すぐに変える |

**戻り値**

その id があれば真

**解説**

切り替えを変える。同じ group の中では 1 つだけが有効になる

---

### setLayerVisible

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `id` | `&nbsp;` |  |
| `visible` | `&nbsp;` |  |

**解説**

部位の表示を変える

---

### setMouth

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `open` | `&nbsp;` | 開き 0〜1 |
| `form` | `0` | 形 -1 ( すぼめる ) 〜 1 ( 横に広げる ) |

**解説**

口の開きを渡す。話している間は毎フレーム呼ぶ

---

### lookAt

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` | 左右 -1〜1 |
| `y` | `&nbsp;` | 上下 -1〜1 ( 上が正 ) |

**解説**

指定した向きを見続ける

---

### pointer

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |
| `on` | `true` |  |

**解説**

指定した点 ( マウスの位置など ) を見る

---

### lookAway

メソッド

**解説**

lookAt / pointer をやめる

---

### poke

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |
| `strength` | `1` |  |

**戻り値**

揺れたものの数

**解説**

髪の房などを突いて揺らす ( 揺れる房を持つモデルだけ )

---

### touch

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `phase` | `&nbsp;` | "down" / "move" / "up" / "cancel" |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |

**戻り値**

頬をつかんでいれば真

**解説**

頬を押したり引いたりする ( 対応するモデルだけ )

---

### hitTest

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` |  |
| `y` | `&nbsp;` |  |

**解説**

その点にある部位の id の配列を、手前から順に得る

---

### getAnchor

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `name` | `&nbsp;` | "head" / "eyes" / "crown" / "body" |

**戻り値**

%[x, y, angle ( 度 ), scale ( 基準の幅 )]。無ければ void

**解説**

小物などを付ける位置を得る

---
