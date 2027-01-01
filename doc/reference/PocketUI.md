# PocketUI

!!! warning "実験中 ( 安定保証の対象外 )"
    この API はまだ形が固まっていません。**予告なく変更・削除される
    ことがあります** ( 非互換変更でもメジャー番号は上がりません )。
    版の上げ方は [バージョン運用](https://github.com/wamsoft/krkrz/blob/master/doc/Versioning.md)
    を参照してください。

    PocketJS 側の仕様が固まっていないため、メンバの変更や `.pkb` の作り直しが必要になることがあります。

PocketJS で作った画面を動かす

[PocketJS](https://github.com/pocket-nexus/pocketjs) で作った画面のファイル ( `.pkb` ) を読み込み、
[レイヤ](Layer.md)か [Canvas](Canvas.md) に描きます。画面は TSX と Tailwind 風のクラスで書くので、
見た目も動きも自由に作れます。

設定や名前の入力のような決まった形の画面には、定義を書くだけで使える [PocketDialog](PocketDialog.md) が向いています。

このクラスは画面を描くだけで、時間を進めることと入力を渡すことは呼び出し側で行います。

```tjs
var ui = new PocketUI(layer, "title.pkb");
ui.post('{"type":"state","value":{"title":"こんにちは"}}');
System.addContinuousHandler(function(tick) {
ui.tick();
var line;
while((line = ui.receive()) !== void) Debug.message("画面からの通知: " + line);
});
```

画面の大きさは 640x360 です。文字は本体のフォントで描かれます。

このクラスは `KRKRZ_USE_POCKETUI` を有効にしたビルドで登録されます ( 既定で有効 )。
使えるかどうかは `typeof global.PocketUI != "undefined"` で調べられます。

## メンバー一覧

### コンストラクタ

- [PocketUI](#pocketui)

### プロパティ

- [buttons](#buttons)
- [transparent](#transparent)
- [width](#width)
- [height](#height)
- [canvasAvailable](#canvasavailable)
- [canvasItems](#canvasitems)
- [canvasVertices](#canvasvertices)
- [canvasSkipped](#canvasskipped)

### メソッド

- [tick](#tick)
- [setPointer](#setpointer)
- [post](#post)
- [receive](#receive)
- [drawCanvas](#drawcanvas)

### 定数

- [BUTTON_SELECT](#button_select)
- [BUTTON_START](#button_start)
- [BUTTON_UP](#button_up)
- [BUTTON_RIGHT](#button_right)
- [BUTTON_DOWN](#button_down)
- [BUTTON_LEFT](#button_left)
- [BUTTON_CIRCLE](#button_circle)
- [BUTTON_CROSS](#button_cross)

---

### PocketUI

コンストラクタ

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `layer` | `&nbsp;` | 描画先のレイヤ。null を渡すとレイヤには描かず、[drawCanvas](#drawcanvas) だけで描きます。 |
| `storage` | `&nbsp;` | 画面のファイル ( `.pkb` ) |
| `fonts` | `void` | 文字に使うフォント名。カンマ区切りで複数書くと、前のフォントに無い文字を後ろのフォントで描きます。省略すると既定のフォントを使います。 |
| `canvas` | `false` | 真にすると、レイヤに加えて [drawCanvas](#drawcanvas) でも描けるようになります。 |

**解説**

PocketUI オブジェクトの構築

画面を読み込みます。読み込めないときは例外が発生します。

Canvas に描くには、[canvasAvailable](#canvasavailable) が真のビルドが必要です。

---

### buttons

プロパティ \ アクセス: `r/w`

**解説**

押しているボタン

`PocketUI.BUTTON_UP` などの論理和です。離すときは 0 にします。

---

### transparent

プロパティ \ アクセス: `r/w`

**解説**

背景を塗らずに重ねるか

真にすると、画面が何も描いていないところは下のレイヤが透けて見えます。描画先のレイヤの
[type](Layer.md#type) は `ltAddAlpha` に変わります。

最初の [tick](#tick) より前に設定してください。あとから変えると例外が発生します。

---

### width

プロパティ \ アクセス: `r`

**解説**

画面の幅

---

### height

プロパティ \ アクセス: `r`

**解説**

画面の高さ

---

### canvasAvailable

プロパティ \ アクセス: `r`

**解説**

Canvas に描けるか

このプロパティはスタティックです。[drawCanvas](#drawcanvas) を使えるビルドなら真になります。

---

### canvasItems

プロパティ \ アクセス: `r`

**解説**

直近の drawCanvas で描いた項目の数 ( 確認用 )

---

### canvasVertices

プロパティ \ アクセス: `r`

**解説**

直近の drawCanvas で使った頂点の数 ( 確認用 )

---

### canvasSkipped

プロパティ \ アクセス: `r`

**解説**

直近の drawCanvas で描けなかった命令の数 ( 確認用 )

---

### tick

メソッド

**戻り値**

進められたら真。画面のスクリプトでエラーが起きたときなどは偽になり、内容がログに出ます。

**解説**

1 フレーム進める

画面を 1/60 秒進め、変わったところを描き直します。毎フレーム呼んでください。

---

### setPointer

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` | X 座標 ( 画面の左上が原点 ) |
| `y` | `&nbsp;` | Y 座標 |
| `down` | `&nbsp;` | ボタンを押しているか |

**解説**

マウスの状態を渡す

---

### post

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `line` | `&nbsp;` | 送る文字列。1 行の JSON を渡します。 |

**解説**

画面へ通知を送る

画面側では `connectOverlay` で受け取ります。次の [tick](#tick) で届きます。

---

### receive

メソッド

**戻り値**

通知の文字列 ( 1 行の JSON )。届いていなければ void。

**解説**

画面からの通知を受け取る

---

### drawCanvas

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `x` | `&nbsp;` | 左上の X 座標 |
| `y` | `&nbsp;` | 左上の Y 座標 |
| `scale` | `1` | 拡大率 |

**戻り値**

描けたら真。Canvas に描く指定をせずに構築したときは偽。

**解説**

Canvas に描く

[Canvas](Canvas.md) の描画中 ( DrawDevice の `onDraw` など ) に呼びます。Canvas の行列とクリップが効きます。
文字は拡大後の大きさで描くので、拡大してもぼけません。

---

### BUTTON_SELECT

定数

値: `1`

**解説**

SELECT ボタン

---

### BUTTON_START

定数

値: `8`

**解説**

START ボタン

---

### BUTTON_UP

定数

値: `16`

**解説**

十字キーの上

---

### BUTTON_RIGHT

定数

値: `32`

**解説**

十字キーの右

---

### BUTTON_DOWN

定数

値: `64`

**解説**

十字キーの下

---

### BUTTON_LEFT

定数

値: `128`

**解説**

十字キーの左

---

### BUTTON_CIRCLE

定数

値: `8192`

**解説**

決定ボタン

---

### BUTTON_CROSS

定数

値: `16384`

**解説**

取り消しボタン

---
