# tools/docgen — 吉里吉里Z リファレンス生成

`manual.tjs` (TJS擬似コード + javadoc) を SSOT (Single Source of Truth) として、
Markdown リファレンスと mkdocs サイトを自動生成するツール一式。

## パイプライン

```
doc/manual/<Class>.manual.tjs (SSOT) ──┐
                                       ├──[tjsdoc.py]──> doc/reference/<Class>.md ──[mkdocs]──> Pages
src/plugins/<plugin>/manual.tjs ──────┘
                                                                                                 
src/core/**/*.cpp + src/plugins/**/*.cpp ──[scan_tjs.py]──> doc/_inventory.json ──[diff_docs.py]──> doc/_missing.md
```

## ツール

| ツール             | 入力                                              | 出力                              |
|-------------------|--------------------------------------------------|-----------------------------------|
| `tjsdoc.py`       | `*.manual.tjs` (複数ディレクトリ集約可)          | `doc/reference/<Class>.md`        |
| `fix_props.py`    | `src/plugins/<plugin>/*.cpp`                     | `manual.tjs` の bare property 書き換え |
| `scan_tjs.py`     | `src/core/**/*.cpp` のバインド情報               | `doc/_inventory.json`             |
| `diff_docs.py`    | `_inventory.json` + `doc/manual/*.manual.tjs`    | `doc/_missing.md`                 |
| `sync_manual.py`  | `_inventory.json` + 既存 manual.tjs              | manual.tjs に TODO スタブ追記     |
| `merge_mpd.py`    | `../multi_platform_design/classes/*.tjs`         | manual.tjs に MPD のクラス/メンバを取込 |

Python は 3.12 系。追加依存はサイト構築時のみ (`requirements.txt`)。

## 通常の運用フロー

### 1. core クラスのドキュメント追加・更新

`doc/manual/<Class>.manual.tjs` を直接編集する。TJS の擬似コード +
javadoc 形式で記述する (フォーマットは下記参照)。

### 2. C++ バインドが増減したとき

```bash
# C++ 側のバインドを抽出
python tools/docgen/scan_tjs.py

# manual.tjs と突合
python tools/docgen/diff_docs.py

# `doc/_missing.md` を見て manual.tjs を編集
# 再度 diff_docs.py を実行してレポートが空になるまで繰り返す
```

### 3. プラグインの property を C++ から自動修正

```bash
# C++ で readonly な property に対して manual.tjs の bare 宣言を
# `{ getter; }` に書き換え
python tools/docgen/fix_props.py --dry-run
python tools/docgen/fix_props.py
```

### 4. Markdown と mkdocs サイトの再生成

```bash
# core (doc/manual/) と plugins (src/plugins/) を統合して md を再生成
python tools/docgen/tjsdoc.py --in doc/manual --in src/plugins

# ローカルでサイトプレビュー
pip install -r tools/docgen/requirements.txt
mkdocs serve
```

## manual.tjs の書式

```tjs
/**
 * クラスの説明（要約）
 *
 * 詳細説明（任意・複数行可）
 */
class Foo {
    /**
     * メソッドの要約
     *
     * 詳細説明
     * @param x 引数x の説明
     * @param y = 0 引数y の説明（既定値あり）
     * @return 戻り値の説明
     * @see Foo.bar
     */
    function method(x, y = 0);

    /**
     * プロパティの要約
     */
    property name { getter; setter; }    // r/w
    property readOnly { getter; }        // r
    property writeOnly { setter; }       // w

    /**
     * イベントの要約
     * @kind event
     */
    function onSomething(arg);

    /**
     * 定数の要約
     */
    const KIND_FOO = 0;
}
```

主な javadoc タグ:

- `@param NAME desc` — 引数の説明
- `@return desc` / `@returns desc` — 戻り値の説明
- `@description desc` — 詳細説明（要約と分離したい場合）
- `@type T` — プロパティの型ヒント
- `@kind event` — メソッドをイベントとして分類
- `@see X.Y` — 関連メンバーへのリンク

## tjsdoc.py のマージ仕様

- `doc/manual/Layer.manual.tjs`（core）と `src/plugins/layerExSave/manual.tjs`
  などが同一クラス `Layer` を含む場合、core を主・plugin を「## プラグイン拡張: <name>」
  セクションとして 1 つの `Layer.md` にまとめる。
- core が無く plugin のみの場合は、`# Layer` のスタブ + 全 plugin を拡張節として配置。
- ネストクラス（`class GdiPlus { class Font { ... } }`）は `GdiPlus.Font.md` として
  独立した md ファイルに展開。
- 単一ファイルにつき複数ファイル名: `manual.tjs` および `*.manual.tjs` をどちらも対象。

## scan_tjs.py の検出範囲

**マクロベース静的宣言** (CTOR 近傍に紐付け):

- `TJS_BEGIN_NATIVE_METHOD_DECL(...)`
- `TJS_BEGIN_NATIVE_PROP_DECL(...)`
- `TJS_BEGIN_NATIVE_EVENT_DECL(...)`

紐付け先 CTOR の判定:

- `tTJSNC_<Class>::tTJSNC_<Class>(...)` コンストラクタ
- `tTJSNativeClass * TVPCreateNativeClass_<Class>(...)` ファクトリ関数定義
  (戻り値型を要求して関数 CALL の誤検出を回避)

**ランタイム登録** (file の primary class に紐付け):

- `PropSet(TJS_MEMBERENSURE, TJS_W("name"), ...)` — `Initialize()` 等で
  既定値を入れて登録するパターン (例: `System.exceptionHandler`,
  `System.onActivate`)。bare call (`this->` 暗黙) のみ受理。
  `dict->PropSet(...)` のような他オブジェクト書き込みは負の lookbehind で除外。
  名前が `^on[A-Z]` にマッチすれば event、それ以外は property に分類。
- `static ttstr eventname(TJS_W("name"))` — `TVPPostEvent` で発火する
  イベント名 (例: `Window.onClick`, `Window.onHintChanged`)。

検出対象クラスは `CLASSES` セットで限定している（内部クラスや
`tTJSNC_Array` など TJS ランタイム自身のクラスを除外するため）。新しい
公開クラスを追加するときは `scan_tjs.py` の `CLASSES` にも追記すること。

意図的にドキュメントから外したいメンバは `EXCLUDED_MEMBERS` に
`Class.member` を追加。

複数のクラスが共有する登録関数 (例: 読み上げの `TVPAddA11yMembers`) は
クラスのコンストラクタの外にあるため、`SHARED_MEMBER_FILES` に
「ファイル → そのメンバを持つクラス名」を追加する。

コンストラクタ／ファクトリは `TJS_BEGIN_NATIVE_*_DECL` マクロ越しでは
登録されないため、scan_tjs は「クラス名と同名のメンバー」を検出できない。
`diff_docs.py` 側で `stale` 一覧からクラス名自身を除外済み。

## fix_props.py の検出範囲

各 `src/plugins/<name>/` 直下の `*.cpp` `*.h` を走査。検出パターン:

- `Property(TJS_W("name"), getter, setter)` — NCB 形式（3引数 = property）
- `RawCallback(TJS_W("name"), getter, setter, flags)` — 4引数形式（= property）
- `NCB_PROPERTY_RO(name, get)` / `NCB_PROPERTY(name, get, set)` 等のマクロ
- `NCB_GDIP_PROPERTY[_RO](...)`（layerExDraw 専用マクロ）
- `INTPROP(name)`（psdfile 専用マクロ）

setter が `0` / `(int)0` / `nullptr` のいずれかなら readonly と判定し、
manual.tjs 側の `property NAME;` を `property NAME { getter; }` に書き換え。
read-write のものは bare 宣言のまま据え置き（bare = rw が規約）。

## サイト公開（GitHub Pages）

`.github/workflows/docs-pages.yml` が `develop` / `master` への push 時に:

1. mkdocs-material をインストール
2. `mkdocs build` で `site/` を生成
3. `actions/deploy-pages` で公開

mkdocs の設定は `mkdocs.yml`（リポジトリ直下）。検索は組み込み plugin
（lunr.js ベース、日本語対応の separator 設定済み）。

## 翻訳 (公開ドキュメントの他言語版)

方針の SSOT は [policy.md](../../doc/i18n/policy.md) の C。対象は公開サイトの範囲だけ。
サイトは mkdocs-static-i18n (接尾辞方式) で、`Foo.md` の訳を隣の `Foo.<lang>.md` に置く。
訳の無いページは日本語版がそのまま出る。翻訳用の資材 (カタログ・用語集) は
`doc/i18n/` に置き、サイトには出さない。訳語は [doc/i18n/glossary.md](../../doc/i18n/glossary.md) に揃える。

| ツール | 役割 |
|---|---|
| `tjsdoc.py --extract <lang>` | reference の翻訳カタログ `doc/i18n/<lang>/reference/<Class>.json` を作成・更新 (原文が変わった訳には `stale` が付く) |
| `refi18n.py dump <lang> <Class>` | 未訳 / 要再訳の原文を JSON で表示 |
| `refi18n.py merge <lang> <Class> <file>` | 訳 (`{key: {summary, description, returns, params}}`) をカタログへ取り込む |
| `tjsdoc.py --lang <lang>` | カタログの訳を当てて `doc/reference/<Class>.<lang>.md` を生成 (訳が 1 つも無いクラスは出さない) |
| `check_translations.py <lang>` | 手書きページ (`source_hash` 比較) と reference カタログの訳済み / 要再訳 / 未訳を集計 |
| `check_translations.py <lang> --stamp <file>` | 訳し終えたページの `source_hash` を今の原文に合わせる |
| `check_readme_en.py [<repo>...]` | 公開サイトの外: krkrz_dev・src/core・krkrz_tools・隣に clone した外枠リポジトリの `README_en.md` の訳済み / 要再訳 / 未訳を一覧 (先頭行の `source_hash` を `README.md` と比べる) |
| `check_readme_en.py --stamp <repo>` | 訳し終えた `README_en.md` の `source_hash` を今の `README.md` に合わせる |

reference の見出し語 (「引数」等) は `doc/i18n/<lang>/reference_labels.json`。

### 手順 (reference)

```bash
python tools/docgen/tjsdoc.py --in doc/manual --in src/plugins --extract en
python tools/docgen/refi18n.py dump en Layer > /tmp/Layer.ja.json   # これを訳して
python tools/docgen/refi18n.py merge en Layer /tmp/Layer.en.json
python tools/docgen/tjsdoc.py --in doc/manual --in src/plugins --lang en
```

manual.tjs を直したら `--extract` をやり直す (日本語の再生成と同じタイミング)。

### 手順 (手書きページ)

1. `doc/guide/Foo.md` を訳して `doc/guide/Foo.en.md` を作る (リンク先は `Foo.md` のまま書く。
   英語版が無いページへのリンクは日本語版へ落ちる)
2. `python tools/docgen/check_translations.py en --stamp doc/guide/Foo.en.md`
3. nav の見出しは `mkdocs.yml` の `nav_translations` (en)
