cmake_minimum_required(VERSION 3.19)

# krkrpocket: PocketJS UI をレイヤに描く試作プラグイン (研究用)
#
# 必要なもの:
#   PocketJS C SDK      … kzpocket が用意する (公開済みのものを取り、無い環境では bun と cargo で作る。KZPOCKET_SDK_SOURCE)
#   KRKRPOCKET_SDK_DIR  … 手元の SDK を使うときだけ、その場所 (include/pocket, lib/<triple>/, src/guest-quickjs/)
#   KRKRPOCKET_KZPOCKET_DIR … エンジン共通部 kzpocket (既定は submodule external/kzpocket = wamsoft/kzpocket)
#   host/export/        … `pocket host export` で出したホスト契約 (pocket_profile.h)

add_compile_options("$<$<AND:$<C_COMPILER_ID:MSVC>,$<COMPILE_LANGUAGE:C>>:/utf-8>")
add_compile_options("$<$<AND:$<CXX_COMPILER_ID:MSVC>,$<COMPILE_LANGUAGE:CXX>>:/utf-8>")

project(krkrpocket C CXX)
# 親 (本体への静的組み込み) が 17 より新しい規格を指定していればそれに従う (libc++ が C++20 を前提にする機種がある)
if (NOT CMAKE_CXX_STANDARD OR CMAKE_CXX_STANDARD LESS 17)
	set(CMAKE_CXX_STANDARD 17)
endif ()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TPSTUB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../tp_stub CACHE PATH "Path to tp_stub directory")
include(${TPSTUB_DIR}/krkrz.cmake)

set(KRKRPOCKET_SDK_DIR "" CACHE PATH "Existing PocketJS C SDK directory (empty: kzpocket prepares it)")
set(KRKRPOCKET_KZPOCKET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/kzpocket"
	CACHE PATH "kzpocket (PocketJS embedding common part) directory")

# --- PocketJS の組み込み (エンジン共通部 kzpocket。QuickJS-NG / PocketJS ゲスト / Rust アーカイブもそちらで作る)
if (NOT EXISTS "${KRKRPOCKET_KZPOCKET_DIR}/CMakeLists.txt")
	message(FATAL_ERROR "krkrpocket: kzpocket not found in ${KRKRPOCKET_KZPOCKET_DIR} (run \"git submodule update --init src/plugins/krkrpocket/external/kzpocket\" or set KRKRPOCKET_KZPOCKET_DIR)")
endif ()
if (KRKRPOCKET_SDK_DIR)
	set(KZPOCKET_SDK_DIR "${KRKRPOCKET_SDK_DIR}" CACHE PATH "PocketJS C SDK directory" FORCE)
endif ()
# 本体と同じ kzgpu があればその純 C ヘッダーを使う (無ければ kzpocket の写し)
if (DEFINED KRKRZ_KZGPU_DIR AND EXISTS "${KRKRZ_KZGPU_DIR}/include/kzgpu/kzgpu_host_api.h")
	set(KZPOCKET_KZGPU_INCLUDE_DIR "${KRKRZ_KZGPU_DIR}/include/kzgpu" CACHE PATH "kzgpu pure C headers" FORCE)
endif ()
if (NOT TARGET kzpocket)
	set(KZPOCKET_BUILD_SDL OFF CACHE BOOL "" FORCE)   # デスクトップアプリ用の土台は使わない
	add_subdirectory(${KRKRPOCKET_KZPOCKET_DIR} ${CMAKE_CURRENT_BINARY_DIR}/kzpocket)
endif ()

krkrz_plugin(krkrpocket
	NCBIND
	SOURCES
		main.cpp PocketText.cpp
)
target_include_directories(krkrpocket PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/host/export)
target_link_libraries(krkrpocket PRIVATE kzpocket)
