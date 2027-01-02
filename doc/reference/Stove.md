# Stove

STOVE PC SDK 3.x (新 API) を吉里吉里Z から使うためのクラス (static)

インスタンスは作らず、`Stove.init(...)` のように使います。

- 要求 (request* / setStat) はすべて非同期で、結果はコールバック関数の第 1 引数に入ります。
失敗したときは文字列 (エラーメッセージ) が渡されます。
例: `function(result) { if (typeof result == "String") { 失敗 } else { 成功 } }`
- init の結果が出る前に出した要求は溜めておき、初期化が済んでから順に発行します。
初期化に失敗したときは、溜めた要求にも同じエラーメッセージを返します。
- SDK の Stove_RunCallback は、プラグインが毎フレーム呼び出します。

## メンバー一覧

### プロパティ

- [initState](#initstate)
- [gameId](#gameid)
- [sdkVersion](#sdkversion)

### メソッド

- [init](#init)
- [uninit](#uninit)
- [requestOwnership](#requestownership)
- [requestStat](#requeststat)
- [setStat](#setstat)
- [requestAchievement](#requestachievement)
- [requestAllAchievement](#requestallachievement)
- [requestUser](#requestuser)
- [requestRank](#requestrank)

### 定数

- [STOVE_PC_INIT_NONE](#stove_pc_init_none)
- [STOVE_PC_INIT_PENDING](#stove_pc_init_pending)
- [STOVE_PC_INIT_FAIL](#stove_pc_init_fail)
- [STOVE_PC_INIT_COMPLETE](#stove_pc_init_complete)
- [STOVE_PC_INIT_RESTART](#stove_pc_init_restart)
- [OWNERSHIP_ACQUIRE](#ownership_acquire)
- [OWNERSHIP_LOSE](#ownership_lose)
- [GAMECODE_BASIC](#gamecode_basic)
- [GAMECODE_DEMO](#gamecode_demo)
- [GAMECODE_DLC](#gamecode_dlc)

---

### initState

プロパティ \ アクセス: `r`

**解説**

初期化状態

---

### gameId

プロパティ \ アクセス: `r`

**解説**

使用中のゲーム ID

---

### sdkVersion

プロパティ \ アクセス: `r`

**解説**

SDK の版

---

### init

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `config` | `&nbsp;` | 設定の辞書 (省略した項目は既定値)<br>- env:            接続環境 "LIVE" / "SANDBOX" など (既定 "LIVE")<br>- appKey:         アプリケーションキー (既定は DLL の文字列リソース 1)<br>- gameId:         ゲーム ID (既定は DLL の文字列リソース 3)<br>- waitTime:       ランチャの応答を待つ時間 (ミリ秒、既定 60000)<br>- launchLauncher: ランチャが起動していなければ起動するか (既定 true) |
| `cb` | `&nbsp;` | 完了時のコールバック関数 function(result)<br>- STOVE_PC_INIT_COMPLETE: 初期化完了<br>- STOVE_PC_INIT_RESTART:  ランチャ経由で起動し直される。すぐに終了すること<br>- 文字列:                 失敗 (ランチャに接続できない、など) |

**戻り値**

受け付けたら true (初期化中・初期化済みなら false)

**解説**

ランチャからの起動かどうかを確認し、SDK を初期化する

---

### uninit

メソッド

**解説**

SDK を終了する。以後、届いていない結果のコールバックは呼ばれない

---

### requestOwnership

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `cb` | `&nbsp;` | コールバック関数。成功時は次の辞書の配列<br>%[ gameId, gameCode, ownershipCode, purchaseDate ]<br>※所有しているのは ownershipCode == OWNERSHIP_ACQUIRE のものだけ<br>(払い戻し済みなどは OWNERSHIP_LOSE で返る) |

**解説**

実行中のゲームの所有権情報を取得する

---

### requestStat

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `statId` | `&nbsp;` | スタッツ ID (英大文字 / 数字 / _ / -) |
| `cb` | `&nbsp;` | 成功時は %[ gameId, statId, currentValue, updatedAt ] |

**解説**

スタッツを取得する

---

### setStat

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `statId` | `&nbsp;` | スタッツ ID |
| `value` | `&nbsp;` | 値 (32bit 整数) |
| `cb` | `&nbsp;` | 成功時は %[ currentValue, updated, errorMessage ] |

**解説**

スタッツの値を設定する

---

### requestAchievement

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `achievementId` | `&nbsp;` | 実績 ID |
| `cb` | `&nbsp;` | 成功時は %[ achievementId, name, description, defaultImage, achievedImage,<br>goalValue, valueOperation, type, value, status ]<br>status は "ONGOING" / "ACHIEVED" |

**解説**

実績を 1 件取得する

---

### requestAllAchievement

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `cb` | `&nbsp;` | 成功時は requestAchievement と同じ辞書の配列 |

**解説**

実績をすべて取得する

---

### requestUser

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `cb` | `&nbsp;` | 成功時は %[ nickname, userId (整数), gameUserId (userId の文字列表記) ] |

**解説**

ログイン中のユーザの情報を取得する

---

### requestRank

メソッド

**引数**

| 引数 | 既定値 | 説明 |
| --- | --- | --- |
| `leaderboardId` | `&nbsp;` | ランキング ID |
| `pageIndex` | `&nbsp;` | ページ番号 (1 起点) |
| `pageSize` | `&nbsp;` | 1 ページの件数 (1～50) |
| `includeMyRank` | `&nbsp;` | 自分の順位を先頭に含めるか |
| `cb` | `&nbsp;` | 成功時は %[ totalCount, items:[ %[ score, rank, nickname, profileImage ], … ] ] |

**解説**

ランキングを取得する

---

### STOVE_PC_INIT_NONE

定数

値: `0`

**解説**

未初期化

---

### STOVE_PC_INIT_PENDING

定数

値: `1`

**解説**

確認・初期化中

---

### STOVE_PC_INIT_FAIL

定数

値: `2`

**解説**

失敗 (init を呼び直せる)

---

### STOVE_PC_INIT_COMPLETE

定数

値: `3`

**解説**

初期化完了

---

### STOVE_PC_INIT_RESTART

定数

値: `4`

**解説**

ランチャ経由で起動し直し

---

### OWNERSHIP_ACQUIRE

定数

値: `1`

**解説**

所有している

---

### OWNERSHIP_LOSE

定数

値: `2`

**解説**

失効 (払い戻しなど)

---

### GAMECODE_BASIC

定数

値: `3`

**解説**

本編

---

### GAMECODE_DEMO

定数

値: `4`

**解説**

体験版

---

### GAMECODE_DLC

定数

値: `5`

**解説**

DLC

---
