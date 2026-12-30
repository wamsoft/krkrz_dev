# minizip-ng を使うプラグインのサイズ削減 (計画)

minizip-ng を使っているプラグインの DLL を、依存の絞り込みや zlib だけの読み込みへの差し替えで
小さくする計画。索引は [TODO.md](TODO.md)。

**状態 (2026-12-30): 段階 1 (zstd を外す。§11) と段階 2 (krkreffekseer の差し替え。§12) は済み。
残りは §10 の 5 (マニュアルの定数値) と、Linux / Android での確認。** §2〜§5 は 2026-12-24 の調査時点の記録。

## 1. 結論

- 増えている分の大半は **zstd (約 500 KB)**。使う側のコードは zstd を必要としていない
- **段階 1: minizip-ng の機能指定から zstd を外す**。`vcpkg.json` だけの変更で、
  `minizip.dll` が 512 KB (50%)、`krkreffekseer.dll` が 512 KB (16%) 減る
- **段階 2: `krkreffekseer` を zlib だけの読み込みへ差し替える**。さらに 244 KB 減り、
  下の §4 の不具合 2 件も直る
- `krkrlive2d` は **現状維持**。ドライバ側で絞り込み済みで、差し替えても 158〜180 KB (7〜8%)
- `minizip` は公開 API が書き込み・パスワード・bzip2・LZMA を含むので、差し替えない

## 2. 利用箇所と使っている機能

リポジトリ全体を検索し、x64 従来版のリンク行でも確かめた。minizip-ng をリンクしているのは次の 3 本だけ。
本体 (`src/core`) は使っていない (`src/core/CMakeLists.txt` に出てくるのは、ライセンス同梱処理のコメントだけ)。

| | minizip | krkreffekseer | krkrlive2d |
|---|---|---|---|
| 場所 | `main.cpp` / `storage.cpp` / `ioapi.cpp` | `src/EffectZip.cpp` | ドライバ (別リポジトリ wtnbgo/live2d) の `src/zipinfo.cpp` |
| 用途 | `Zip` / `Unzip` クラス、`Storages.mountZip` | `.efkzip` の読み込み | `.l2d` の読み込み |
| 入手元 | vcpkg (既定の機能すべて) | vcpkg (既定の機能すべて) | **ドライバの CMake が FetchContent で取得** (4.1.0 + zlib-ng 2.2.4) |
| 使う API | `mz_zip_reader_*` / `mz_zip_writer_*` | 旧 minizip 互換の `unz*` | `mz_zip_reader_*` |
| 読み / 書き | 両方 (追記あり) | 読むだけ | 読むだけ |
| 暗号化 | 書き込みは従来方式 (ZipCrypto)、読み込みは従来方式と AES | パスワードを渡す口なし | 無効にしてビルド |
| 圧縮方式 | 無圧縮 / deflate / bzip2 / LZMA が公開定数。zstd は定数も説明も無い | 指定なし (minizip-ng が読めるものは読める) | 無圧縮 / deflate のみ |
| ZIP64 | 書き込みは自動、読み込みも可 | 読める | 読める |
| 名前の文字コード | UTF-8 で書く。読み込みは先頭項目のフラグか引数で判定 | バイト列のまま比較 | バイト列のまま比較 |
| 大文字小文字 | 区別しない | 区別しない**つもり**だが、実際は区別する (§4) | 区別しない |
| 読み方 | `extract` は逐次。`mountZip` は 1 項目ずつ逐次で、後方シークは先頭から読み直す | 1 項目を丸ごとメモリへ | 1 項目を丸ごとメモリへ |
| xp3 の中の zip | 可 (`TVPCreateStream`) | 可 (同左) | 可 (プラグインが渡すストリーム経由) |

`krkrlive2d` の `vcpkg.json` と README にある `minizip-ng` は、いまは**使われていない依存**
(リンクしているのはドライバが作った `minizip-ng.lib`)。

## 3. サイズの実測

x64 従来版 (`x64-windows-win`、Release) のビルド済みオブジェクトを、同じリンク指定のまま一時フォルダで
リンクし直した値 (バイト)。リポジトリのソースとビルドフォルダは変えていない。

`minizip.dll` と `krkreffekseer.dll` の «現状» は、いまの vcpkg ライブラリでリンクし直した値なので、
ビルドフォルダにある DLL (1,033,216 / 3,225,088) より約 15 KB 小さい。比較はすべてこの値を基準にする。

### 内訳 (map ファイルから。アドレスの間隔による概算)

| 部品 | minizip | krkreffekseer | krkrlive2d |
|---|---:|---:|---:|
| zstd | 499 KB | 499 KB | — |
| liblzma | 114 KB | 114 KB | — |
| bzip2 | 55 KB | 55 KB | — |
| minizip-ng | 52 KB | 40 KB | 163 KB (zlib-ng 込み。約 94 KB が CRC32) |
| zlib | 45 KB | 45 KB | — |

表の KB は 1000 バイト単位。OpenSSL は Windows では入らない (暗号は OS の bcrypt を使う)。
**Linux / Android では AES (`wzaes`) が OpenSSL を引き込む**。arm64-android は vcpkg の dry-run で確認し、
Linux はポートの定義による。こちらのサイズは未計測。

### 差し替えたときの大きさ

| DLL | 構成 | サイズ | 現状との差 |
|---|---|---:|---:|
| minizip | 現状 | 1,017,856 | |
| | **zstd を外す** | **505,344** | **−512,512 (−50%)** |
| | zstd と AES を外す | 497,152 | −520,704 |
| | zstd と LZMA を外す | 384,000 | −633,856 (公開定数の LZMA が使えなくなる) |
| | zlib と暗号だけ | 321,024 | −696,832 (bzip2 / LZMA が使えなくなる) |
| krkreffekseer | 現状 | 3,210,240 | |
| | **zstd を外す** (minizip と共用) | **2,698,240** | **−512,000 (−16%)** |
| | zlib だけ | 2,510,336 | −699,904 |
| | zlib だけ・展開専用 | 2,486,272 | −723,968 |
| | **自前の読み込み** (試作) | **2,454,528** | **−755,712 (−24%)** |
| krkrlive2d | 現状 | 2,314,752 | |
| | minizip-ng のまま zlib-ng を zlib に | 2,195,456 | −119,296 |
| | 自前の読み込み + zlib | 2,156,544 | −158,208 (−7%) |
| | 自前の読み込み + リンク済みの stb_image の展開処理 | 2,135,040 | −179,712 (−8%) |

SDL 版と x86 は測っていない。x64 の SDL 版と GPU 版も同じ vcpkg の構成なので、同程度減る見込み。

## 4. 調査で見つかった不具合

試験用の zip で、いまの読み方と試作を比べて見つけた。

1. **`.efkzip` の名前の検索が大文字小文字を区別している**。`EffectZip.h` のコメントは «区別しない» だが、
   `unzLocateFile(..., 2)` は minizip-ng の互換層では «区別する» になる (`!2` がそのまま渡る。4.1.0 も同じ)。
   `Tex/A.PNG` を `tex/a.png` で探すと見つからない。`minizip` と `krkrlive2d` は別の API なので問題なし
2. **`.efkzip` で中身の破損 (CRC 不一致) に気付かない**。無圧縮の項目は `unzCloseCurrentFile` が誤りを返すが、
   `EffectZip.cpp` が戻り値を見ていない。deflate の試験用 zip では、close も誤りを返さなかった
3. **`Zip` の圧縮方式の定数が、マニュアルと実際の値で違う**。`manual.tjs` は Deflate=1 / Bzip2=2 / LZMA=3、
   実際は 8 / 12 / 14。定数名で書いていれば影響はなく、直すのは説明だけ
4. **zstd のライセンス表記が無い**。zstd (BSD-3-Clause) は配布物にも表示が要るが、両プラグインの
   `licenses/manifest.json` に無い。段階 1 で zstd が外れれば解消する

## 5. 案の比較

| 案 | 効果 | 手間と危険 | 判断 |
|---|---|---|---|
| (a) zlib だけの自前の読み込み | krkreffekseer −756 KB、krkrlive2d −158 KB | コード約 170 行を保守する。bzip2 などの zip は読めなくなる | **krkreffekseer だけ採用** (段階 2) |
| (b) vcpkg の機能指定を絞る | minizip −512 KB、krkreffekseer −512 KB | `vcpkg.json` だけ。zstd の zip が読めなくなる | **採用** (段階 1) |
| (c) 現状維持 | 0 | なし | **krkrlive2d で採用** |

(b) だけで krkreffekseer の削減の 2/3 が取れる。krkreffekseer を «zlib だけ» まで絞れるのは単体ビルドのときだけで、
krkrz_dev のビルドでは minizip-ng が 1 つしか入らず、`minizip` に必要な機能に揃うため。

### 共通部品の置き場所 (段階 2)

| 案 | 長所 | 短所 |
|---|---|---|
| **`tp_stub` にヘッダ 1 本で置く (推奨)** | 全プラグインが既に参照している。サブモジュールが増えない | 使う側は、先に `tp_stub` の更新が要る |
| 各プラグインに複製 | 単独で完結 | 直すときに漏れる。既に layerExVector と krkrlivliv に別実装がある |
| 新しいリポジトリ | 役割が明確 | 170 行のためにサブモジュールか取得処理が増える |
| 本体の関数として公開 | DLL が最も小さい | 古い本体で動かなくなる |

- 名前は `krkrz_zip.h` (仮)。中身は `inline` にして名前空間で囲む。本体へ静的に組み込む構成
  (`TVP_PLUGINS_STATIC`) で複数のプラグインが使っても、シンボルが衝突しない
- `tp_stub.h` からは include しない。zlib が要るのは、このヘッダを使うプラグインだけにする
- `layerExVector` と `krkrlivliv` は動いており、サイズも減らないので移行しない。次に手を入れるときに検討する
- Live2D のドライバは吉里吉里に依存しないライブラリなので、`tp_stub` を参照させない

## 6. 作業手順

### ✅ 段階 1: 機能指定を絞る (2026-12-30 済み)

1. `src/plugins/minizip/vcpkg.json` の依存を次に変える

   ```json
   { "name": "minizip-ng", "default-features": false,
     "features": [ "zlib", "bzip2", "lzma", "pkcrypt", "wzaes" ] }
   ```
2. `src/plugins/krkreffekseer/vcpkg.json` は `"features": [ "zlib" ]` にする (段階 2 を続けて行うなら省く)
3. `src/plugins/krkrlive2d/vcpkg.json` の `dependencies` を空にし、README の依存の説明を直す
   (サイズは変わらない。単体ビルドで不要なライブラリを作らなくなる)
4. 親リポジトリの configure をやり直してビルドし、サイズを記録する

**注意**: `MergeVcpkgManifest.cmake` は、同じ名前の依存では**先に出てきたプラグインの指定だけ**を使い、
機能を合成しない。いまは `TVP_PLUGINS` で `minizip` が krkreffekseer / krkrlive2d より先なので意図どおりになる
(手順 1 の指定が採用されることは、一時フォルダでマージだけ動かして確認済み)。順番を変えたり、
外からプラグインを足したりすると、`"zlib"` だけの指定が勝って `minizip` の bzip2 などが無効になりうる。
次のどちらかで防ぐ。

- `krkrz_merge_vcpkg_manifest` に機能の和集合を取る処理を足す (推奨。本体側の変更)
- 手順 2 をやめる。ただし、そのままの `"minizip-ng"` が先に来ると zstd が戻る

### ✅ 段階 2: krkreffekseer を差し替える (2026-12-30 済み)

1. `tp_stub` に共通部品を足す。仕様は次のとおり
   - 位置指定の読み込み関数を受け取り、目次だけを読む。項目は必要になったときに読む (zip 全体をメモリに載せない)
   - 無圧縮と deflate。ZIP64 と、先頭に別データが付いた zip も読む。CRC を確認する
   - 名前は ASCII の大文字小文字と、`/` と `\` を区別しない
   - 暗号化と、そのほかの圧縮方式は «読めない» として返す
2. `EffectZip.{h,cpp}` の中身を置き換える。クラスの公開関数はそのままなので、`Effect.cpp` / `EffectFile.cpp` は変えない。
   読めない圧縮方式のときは、ファイル名と方式をログに出す
3. `CMakeLists.txt` の `minizip-ng` を `ZLIB::ZLIB` に、`vcpkg.json` を `zlib` に変える
4. ライセンスと文書の後始末 (§8)
5. コミットは `tp_stub` → `krkreffekseer` → 親リポジトリの順。親のビルドが使うのは
   `src/plugins/tp_stub` なので、`src/core/tp_stub` は変えなくてよい

試作では、サイズの計測、試験用 zip での比較、壊れた zip の試験まで行った。**実際のエフェクトの表示は未確認**。

### 段階 3: krkrlive2d (見送り)

- ドライバは zstd / bzip2 / LZMA / 暗号を既に外し、zlib-ng を別名のシンボルで取り込んでいる。
  別の zlib を持つアプリに組み込んだときの衝突を避けるためで、普通の zlib に変えるとこの対策が崩れる
- 衝突を避けたまま最も小さくなるのは stb_image の展開処理を使う形。ただし展開は約 2.6 倍遅い
  (64 MB で 0.10 秒 → 0.26 秒。zlib なら 0.12 秒)
- ドライバの zip まわりを次に触るときに、改めて検討する

## 7. 互換性の注意

| 変更 | 読めなくなるもの | 影響 |
|---|---|---|
| 段階 1 | zstd で圧縮した zip (`Unzip` / `mountZip` / `.efkzip`)。`Zip.add` に数値 93 を直接渡した書き込み | マニュアルに無い使い方。必要なら `minizip` の機能指定に `zstd` を戻せる |
| 段階 2 | bzip2 / LZMA で圧縮した `.efkzip` | 作成時に特別な指定をしない限り使われない。README に «無圧縮か deflate» と書く |
| 段階 2 | 目次が無い (途中で切れた) `.efkzip` | いまは minizip-ng が項目を拾い直して読める部分だけ読む。差し替え後は開く時点で失敗になる |
| 段階 2 | CRC が合わない `.efkzip` | いまは壊れたまま使われる。差し替え後は読み込み失敗になる |

段階 2 では、逆に、大文字小文字が違う名前でも見つかるようになる。名前が大文字小文字だけ違う項目が
1 つの zip に両方あると先の項目が選ばれるので、その場合は完全一致を優先する。

AES (`wzaes`) は外さない。Windows では 8 KB しか減らず、AES の zip が読めなくなる。
Linux / Android では OpenSSL ごと外せるので、サイズが問題になったら実測して判断する。

## 8. ライセンス表記と生成物

- **段階 1**: `licenses/manifest.json` の変更は要らない。`minizip` は `minizip-ng` のまま。
  bzip2 と liblzma は本体の一覧に既にある。プラグインだけを配る場合に備えて `minizip` 側にも載せるかは任意
- **段階 2** (`krkreffekseer`)
  1. `licenses/manifest.json` から `minizip-ng` を消し、`licenses/texts/minizip-ng.txt` を削除する。
     zlib は、ほかの zlib 利用プラグインと同じく本体側の表記に任せる
  2. `LicensesGen.cpp` を `src/core/licenses/gen_licenses_c.py --mode plugin` で再生成する (手で直さない)
  3. `doc/guide/BundledLicenses.md` と英語版を `--mode table` で再生成する。コマンドは
     [LicenseSystem.md](src/core/doc/LicenseSystem.md) にある
  4. `README.md` / `CLAUDE.md` の minizip-ng の記述と、`EffectZip` のコメントを直す
- `minizip` のマニュアルの定数値 (§4-3) は `manual.tjs` を直し、`doc/reference/Zip.md` を生成し直す

## 9. 確認方法

**段階 1**

- x64 / x86 × 従来版 / SDL 版でビルドし、`minizip.dll` と `krkreffekseer.dll` のサイズを記録する
- `Zip` で «無圧縮 / deflate / bzip2 / LZMA» × «パスワードあり / なし» を書き、`Unzip` と `mountZip` で読み戻して一致を見る
- 外部ツールで作った AES の zip を `Unzip.extract` で読む。追記 (`overwrite=2`)、日本語のファイル名も見る

**段階 2**

- 同じエフェクトを `.efkzip` と展開したフォルダの両方で再生し、絵が一致すること (`data/motiontest.tjs` で撮影できる)
- xp3 の中の `.efkzip`、日本語のファイル名、`effect.json` の自動読み込み、中のファイルの明示指定
- 壊れた zip・途中で切れた zip で落ちずに失敗を返すこと
- GPU モードと、プラグインを静的に組み込む構成 (Android / iOS / Web) でビルドが通ること

試作で確認済みのこと:

- 試験用の zip 14 種 (無圧縮・deflate・bzip2・LZMA・長いコメント・ZIP64 2 種・データ記述子・先頭に別データ・
  Shift_JIS 名・`\` 区切り・CRC 不一致 2 種・途中切れ) で、`mz_zip_reader` との違いは §7 の «読めなくなるもの» だけ
- 切り詰め・書き換えた zip 約 6 万通りで、メモリ検査 (AddressSanitizer) つきでも落ちない
- 展開の速さは同程度 (64 MB で minizip-ng 0.14〜0.18 秒、試作 0.15 秒)

## 10. 優先順

| 順 | 作業 | 効果 | 作業量 |
|---|---|---|---|
| ✅ 1 | 段階 1: `minizip` から zstd を外す | 2 本で計 1,024,512 バイト減 | 小 (`vcpkg.json`) |
| ✅ 2 | 機能の和集合を取るよう `MergeVcpkgManifest.cmake` を直す | 順番による事故を防ぐ | 小 |
| ✅ 3 | `krkrlive2d` の不要な依存と README の修正 | サイズは変わらない | 小 |
| ✅ 4 | 段階 2: `krkreffekseer` の差し替え | さらに 243,712 バイト減。不具合 2 件の修正 | 中 |
| 5 | `Zip` のマニュアルの定数値の修正 | 説明の誤りの修正 | 小 |
| — | 段階 3: `krkrlive2d` | 158〜180 KB 減 | 見送り |

段階 2 を見送る場合も、§4 の 1 と 2 は `EffectZip.cpp` の中だけで直せる。

## 11. 段階 1 の結果 (2026-12-30)

`MergeVcpkgManifest.cmake` は機能の和集合を取るようにしたので、§6 の «注意» にある順番の問題は起きない。

| 構成 | `minizip.dll` | `krkreffekseer.dll` |
|---|---|---|
| x64 従来版 | 1,033,216 → 506,880 | 3,225,088 → 2,698,752 |
| x64 SDL 版 | 1,017,856 → 506,880 | 3,636,736 → 3,126,272 |
| x86 従来版 | 853,504 → 420,864 | 2,863,104 → 2,430,464 |

`krkrlive2d.dll` の大きさは変わらない。Linux / Android は未計測。

確認したこと (上の 3 構成):

- 無圧縮 / deflate / bzip2 / LZMA × パスワードあり / なしの書き込みと読み戻し、`mountZip`、日本語名、
  外部ツールで作った AES と従来方式の zip
- zstd の zip は、落ちずに `extract` が失敗を返す
- 3 本のプラグインが読み込めること (`.efkzip` の表示は §12 で確認)

試験で見つけて直した既存の不具合:

- `Zip.open(file, 2)` (追記) が既存の zip で必ず失敗していた。書き込み専用で開いていたのが原因。
  SDL 版は、本体が更新用のファイルを読めない不具合もあったので両方を直した。
  **SDL 版で追記を使うには、直した本体が要る** (古い本体では、今までどおり例外になる)
- パスワード付きの読み書きがたまに失敗していた (解放済みの文字列を参照)。
  **以前の版で作ったパスワード付きの zip には、正しいパスワードで開けないものがありうる**

## 12. 段階 2 の結果 (2026-12-30)

共通部品は `tp_stub` の `krkrz_zip.h` (ヘッダ 1 本、zlib が要る)。`EffekseerZip` はこれを包むだけになった。
試作との違いは、名前は完全一致を優先すること、壊れた目次のありえない展開サイズを確保前に弾くこと、
読めない理由 (対応外の方式 / 破損) を警告ログに出すこと。

| 構成 | 段階 1 の前 | 段階 1 | 段階 2 |
|---|---:|---:|---:|
| x64 従来版 | 3,225,088 | 2,698,752 | 2,454,528 |
| x64 SDL 版 | 3,636,736 | 3,126,272 | 2,881,536 |
| x86 従来版 | 2,863,104 | 2,430,464 | 2,228,224 |

確認したこと:

- 従来版 x64 / x86・SDL 版・GPU モードで同じエフェクトを再生し、展開したフォルダ / deflate / 無圧縮 /
  日本語名 / 中のファイルの明示指定 / xp3 の中の `.efkzip` の絵が、以前の DLL とピクセル単位で一致。
  `effect.json` の自動読み込みも同じ
- §4 の 1 (大文字小文字) と 2 (CRC 不一致) が直っていること。1 は以前の DLL でテクスチャが欠けるのを確認した
- LZMA の zip・途中で切れた zip は、落ちずに例外になる
- 試験用の zip 14 種と、壊した zip 約 22 万通り (AddressSanitizer つき)

未確認: Linux / Android / iOS / Web のビルドと、本体への静的な組み込み。
