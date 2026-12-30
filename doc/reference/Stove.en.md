# Stove

Class for using STOVE PC SDK 3.x (the new API) from Kirikiri Z (static)

Do not create instances; call it as `Stove.init(...)`.

- All requests (request* / setStat) are asynchronous, and the result is passed as the first argument of the callback function.
On failure, a string (error message) is passed.
Example: `function(result) { if (typeof result == "String") { failure } else { success } }`
- Requests made before the result of init arrives are queued, and issued in order once initialization is done.
If initialization fails, the queued requests also receive the same error message.
- The plugin calls Stove_RunCallback of the SDK every frame.

## Members

### Properties

- [initState](#initstate)
- [gameId](#gameid)
- [sdkVersion](#sdkversion)

### Methods

- [init](#init)
- [uninit](#uninit)
- [requestOwnership](#requestownership)
- [requestStat](#requeststat)
- [setStat](#setstat)
- [requestAchievement](#requestachievement)
- [requestAllAchievement](#requestallachievement)
- [requestUser](#requestuser)
- [requestRank](#requestrank)

### Constants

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

Property \ Access: `r`

**Description**

Initialization state

---

### gameId

Property \ Access: `r`

**Description**

Game ID in use

---

### sdkVersion

Property \ Access: `r`

**Description**

Version of the SDK

---

### init

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `config` | `&nbsp;` | Dictionary of settings (omitted items take the default)<br>- env:            environment to connect to, such as "LIVE" / "SANDBOX" (default "LIVE")<br>- appKey:         application key (default: string resource 1 of the DLL)<br>- gameId:         game ID (default: string resource 3 of the DLL)<br>- waitTime:       time to wait for the launcher to respond (milliseconds, default 60000)<br>- launchLauncher: whether to start the launcher if it is not running (default true) |
| `cb` | `&nbsp;` | Callback function called on completion, function(result)<br>- STOVE_PC_INIT_COMPLETE: initialization completed<br>- STOVE_PC_INIT_RESTART:  the game is being restarted through the launcher. Exit immediately<br>- string:                 failure (cannot connect to the launcher, etc.) |

**Return value**

true if accepted (false while initializing or when already initialized).

**Description**

Checks whether the game was started from the launcher, and initializes the SDK

---

### uninit

Method

**Description**

Shuts down the SDK. Callbacks for results that have not arrived yet are no longer called.

---

### requestOwnership

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `cb` | `&nbsp;` | Callback function. On success, an array of the following dictionaries<br>%[ gameId, gameCode, ownershipCode, purchaseDate ]<br>Note: only the ones with ownershipCode == OWNERSHIP_ACQUIRE are owned<br>(refunded ones and the like are returned as OWNERSHIP_LOSE) |

**Description**

Gets the ownership information of the running game

---

### requestStat

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `statId` | `&nbsp;` | Stat ID (uppercase letters / digits / _ / -). |
| `cb` | `&nbsp;` | On success, %[ gameId, statId, currentValue, updatedAt ] |

**Description**

Gets a stat

---

### setStat

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `statId` | `&nbsp;` | Stat ID. |
| `value` | `&nbsp;` | Value (32-bit integer). |
| `cb` | `&nbsp;` | On success, %[ currentValue, updated, errorMessage ] |

**Description**

Sets the value of a stat

---

### requestAchievement

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `achievementId` | `&nbsp;` | Achievement ID. |
| `cb` | `&nbsp;` | On success, %[ achievementId, name, description, defaultImage, achievedImage,<br>goalValue, valueOperation, type, value, status ]<br>status is "ONGOING" / "ACHIEVED" |

**Description**

Gets one achievement

---

### requestAllAchievement

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `cb` | `&nbsp;` | On success, an array of the same dictionaries as requestAchievement |

**Description**

Gets all achievements

---

### requestUser

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `cb` | `&nbsp;` | On success, %[ nickname, userId (integer), gameUserId (userId as a string) ] |

**Description**

Gets the information of the logged-in user

---

### requestRank

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `leaderboardId` | `&nbsp;` | Leaderboard ID. |
| `pageIndex` | `&nbsp;` | Page number (starting from 1). |
| `pageSize` | `&nbsp;` | Number of entries per page (1 to 50). |
| `includeMyRank` | `&nbsp;` | Whether to include your own rank at the top. |
| `cb` | `&nbsp;` | On success, %[ totalCount, items:[ %[ score, rank, nickname, profileImage ], … ] ] |

**Description**

Gets a leaderboard

---

### STOVE_PC_INIT_NONE

Constant

Value: `0`

**Description**

Not initialized

---

### STOVE_PC_INIT_PENDING

Constant

Value: `1`

**Description**

Checking / initializing

---

### STOVE_PC_INIT_FAIL

Constant

Value: `2`

**Description**

Failed (init can be called again)

---

### STOVE_PC_INIT_COMPLETE

Constant

Value: `3`

**Description**

Initialization completed

---

### STOVE_PC_INIT_RESTART

Constant

Value: `4`

**Description**

Restarting through the launcher

---

### OWNERSHIP_ACQUIRE

Constant

Value: `1`

**Description**

Owned

---

### OWNERSHIP_LOSE

Constant

Value: `2`

**Description**

Revoked (refunded, etc.)

---

### GAMECODE_BASIC

Constant

Value: `3`

**Description**

Main game

---

### GAMECODE_DEMO

Constant

Value: `4`

**Description**

Demo

---

### GAMECODE_DLC

Constant

Value: `5`

**Description**

DLC

---
