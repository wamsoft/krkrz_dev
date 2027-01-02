# FreeType 側のフォント名指定を Windows (GDI) と揃える (調査・検討)

FreeType のラスタライザでも、GDI で通るフォント名の指定をそのまま使えるようにしたい。索引は [TODO.md](TODO.md)。

**状態 (2026-12-25): 課題の記録のみ。調査・実装とも未着手。**

## 1. 目標

同じ `Font.face` の指定が、WINVER (GDI) と SDL / 家庭用機 (FreeType・glyphware) で同じ書体になること。
いまは名前の付け方が違うので、ゲーム側が GDI 用と FreeType 用の 2 つの名前を持って切り替えている。

## 2. 現状

ファイルを `Font.addFont` で足したときに通る名前 (2026-12-25、krkrz32 / krkrz64 2.7.0 で確認)。

| ファイル | GDI で書ける名前 | FreeType が登録する名前 |
|---|---|---|
| SourceHanSansJP-Bold.otf | `源ノ角ゴシック JP Bold` / `Source Han Sans JP Bold` | `Source Han Sans JP Bold` |
| SourceHanSerifJP-Bold.otf | `源ノ明朝 JP` / `Source Han Serif JP` | `Source Han Serif JP Bold` |
| Kosugi-Regular.ttf | `MotoyaLCedar` / `MotoyaLCedar W3 mono` | `MotoyaLCedar W3 mono` |
| NotoSansJP-Bold.otf | `Noto Sans JP` / `Noto Sans JP Bold` | `Noto Sans JP Bold` |

FreeType 側 (`src/core/common/visual/FreeType.cpp` の `TVPLoadFont`) が登録するのは次の 2 つだけ。

- `family_name + " " + style_name` (英語名)
- `style_name` が `Regular` のときだけ、`family_name` 単独

このため次の名前が通らない。

1. **日本語などの地域名** (`源ノ角ゴシック JP Bold`)。OS のフォントは列挙時に地域名でも登録しているが、
   `addFont` で足したファイルには無い
2. **Regular 以外の書体のファミリ名** (`源ノ明朝 JP` = Bold のファイル、`MotoyaLCedar` = style が `W3 mono`)
3. **フルネーム (name ID 4)** が `family + style` と違うフォントのフルネーム

`Font.addFont` の戻り値も違う。GDI のときは空の配列、FreeType のときは上の登録名が返る。

## 3. 案 (たたき台)

- `TVPLoadFont` で name テーブルの Windows 用の名前 (platform 3、ID 1 = ファミリ名 / ID 4 = フルネーム、全言語) を読み、
  今の登録名に加えて**別名**として登録する。FreeType の `FT_Get_Sfnt_Name` で読める。
  別名の仕組みは `TVPAddFreeTypeFaceAlias` が既にある
- 今の登録名は残す (既存データの指定を壊さない)
- glyphware (`rasterizer=2`) と Elements も同じ名前で引けるよう、`FontSystem` の name → storage の表
  (`LazyFontStorageAll`) にも同じ別名を入れる

## 4. 調べること・決めること

- **同じファミリ名を持つ複数のファイル** (Regular と Bold が両方 `Noto Sans JP`) を足したときの選び方。
  GDI は太さと斜体の指定から選ぶ。FreeType 側は `style_flags` の一致で探し、無ければ先に登録したものになるので、
  `Font.bold` を付けない指定で Bold のファイルしか無い場合や、登録順で結果が変わる場合を GDI と突き合わせる
- **Regular 以外にファミリ名を付けない今の仕様の理由**。Linux の OS フォントで Medium などが先に当たって別の太さになる不具合を
  避けるための規則と関係する ([FontEngine.md](src/core/doc/FontEngine.md) 「OS のフォント」、`SystemFontList.cpp`)。
  OS のフォントと `addFont` で規則を分けるか、太さの近い順に選ぶ形にするか
- **GDI でフルネームが通るときと通らないときの差**。`Noto Sans JP Bold` は通るが、`Source Han Serif JP Bold` /
  `源ノ明朝 JP Bold` は通らなかった (上の表の確認時)。GDI より広く受け付けてよいかも決める
- **GDI の細かい規則**: 大文字と小文字を区別しない / 名前は 31 文字まで / 先頭の `@` は縦書き。どこまで合わせるか
- **ID 16 / 17** (typographic family / subfamily) を別名に含めるか。GDI の名前ではないが、
  FreeType の `family_name` に使われることがある
- **Mac 用 (platform 1) の名前しか無いフォント**と、Shift_JIS などで入っている古いフォントの扱い
- `Font.addFont` の戻り値を増やすか。増やすと「戻り値の先頭を使う」既存のスクリプトに影響しないか。
  GDI のときに空の配列が返るのも揃えるか
- `Font.getList` に別名を出すか (フォント選択の画面に同じ書体が何度も並ぶ)
- 起動時間への影響。家庭用機で大きなフォントを足したときの name テーブルの読み込み
- 既定の書体の選び方が変わらないか (別名が増えて、これまで見つからなかった候補名に当たる場合)

## 5. 確認のしかた

- 上の表の 4 ファイルと、`.ttc` (`msgothic.ttc` / `meiryo.ttc`) で、GDI で書ける名前が FreeType でも同じ書体になること
- 今の登録名の指定で、描画結果が変わらないこと
- ⚠ **1 つのプロセスで両方を試すときは FreeType を先に調べる**。GDI 側で `addFont` した名前は、WINVER では
  FreeType 側からも GDI 経由で引けてしまい、通らないはずの名前が通ったように見える
- ⚠ GDI は無い名前を指定すると `ＭＳ Ｐゴシック` などで描く。「描けたか」ではなく、無い名前で描いた結果と比べる

## 6. 関連

- 「フォントラスタライザを glyphware へ一本化」([TODO.md](TODO.md)) — 一本化すると名前の違いが
  WINVER の既存データにも出るので、**こちらを先に片付ける必要がある**
- [src/core/doc/FontEngine.md](src/core/doc/FontEngine.md)
