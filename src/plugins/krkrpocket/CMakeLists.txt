cmake_minimum_required(VERSION 3.19)

# krkrpocket: PocketJS UI をレイヤに描く試作プラグイン (研究用)
#
# 必要なもの:
#   KRKRPOCKET_SDK_DIR  … `bun tools/pocket.ts sdk build --triple <triple>` で作った PocketJS C SDK
#                          (include/pocket, lib/<triple>/, src/guest-quickjs/)
#   host/export/        … `pocket host export` で出したホスト契約 (pocket_profile.h)
#   external/quickjs-ng … PocketJS が検証している QuickJS-NG (0.16.2) の C ソース

add_compile_options("$<$<AND:$<C_COMPILER_ID:MSVC>,$<COMPILE_LANGUAGE:C>>:/utf-8>")
add_compile_options("$<$<AND:$<CXX_COMPILER_ID:MSVC>,$<COMPILE_LANGUAGE:CXX>>:/utf-8>")

project(krkrpocket C CXX)
# 親 (本体への静的組み込み) が 17 より新しい規格を指定していればそれに従う (PS5 の libc++ は C++20 必須)
if (NOT CMAKE_CXX_STANDARD OR CMAKE_CXX_STANDARD LESS 17)
	set(CMAKE_CXX_STANDARD 17)
endif ()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TPSTUB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../tp_stub CACHE PATH "Path to tp_stub directory")
include(${TPSTUB_DIR}/krkrz.cmake)

set(KRKRPOCKET_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../pocketjs/.pocket-build/validation/sdk/win64-text"
	CACHE PATH "PocketJS C SDK directory")

# --- QuickJS-NG (PocketJS のゲストが使う JS エンジン)
set(_QJS ${CMAKE_CURRENT_SOURCE_DIR}/external/quickjs-ng)
add_library(krkrpocket_quickjs STATIC
	${_QJS}/quickjs.c ${_QJS}/dtoa.c ${_QJS}/libregexp.c ${_QJS}/libunicode.c)
target_include_directories(krkrpocket_quickjs PUBLIC ${_QJS})
set_property(TARGET krkrpocket_quickjs PROPERTY C_STANDARD 11)
set_property(TARGET krkrpocket_quickjs PROPERTY POSITION_INDEPENDENT_CODE ON)
if (MSVC)
	target_compile_options(krkrpocket_quickjs PRIVATE /experimental:c11atomics /wd4018 /wd4244 /wd4267 /wd4996 /wd4146)
	target_compile_definitions(krkrpocket_quickjs PRIVATE _CRT_SECURE_NO_WARNINGS)
else ()
	target_compile_definitions(krkrpocket_quickjs PRIVATE _GNU_SOURCE)
	target_compile_options(krkrpocket_quickjs PRIVATE -w)
endif ()

# --- PocketJS ランタイム (Rust の静的アーカイブ) と C ゲスト
file(GLOB _POCKET_LIB "${KRKRPOCKET_SDK_DIR}/lib/*/pocket_runtime.lib" "${KRKRPOCKET_SDK_DIR}/lib/*/libpocket_runtime.a")
if (NOT _POCKET_LIB)
	message(FATAL_ERROR "krkrpocket: PocketJS SDK not found in ${KRKRPOCKET_SDK_DIR}")
endif ()
add_library(krkrpocket_guest STATIC ${KRKRPOCKET_SDK_DIR}/src/guest-quickjs/guest.c)
target_include_directories(krkrpocket_guest PUBLIC
	${KRKRPOCKET_SDK_DIR}/include ${KRKRPOCKET_SDK_DIR}/include/pocket ${KRKRPOCKET_SDK_DIR}/src/guest-quickjs)
set_property(TARGET krkrpocket_guest PROPERTY C_STANDARD 11)
target_link_libraries(krkrpocket_guest PUBLIC krkrpocket_quickjs ${_POCKET_LIB})
if (MSVC)
	target_compile_options(krkrpocket_guest PRIVATE /experimental:c11atomics)
endif ()

krkrz_plugin(krkrpocket
	NCBIND
	SOURCES
		main.cpp PocketText.cpp PocketGpu.cpp
)
target_include_directories(krkrpocket PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/host/export)
target_link_libraries(krkrpocket PRIVATE krkrpocket_guest)
if (WIN32)
	# Rust (no_std) アーカイブが参照する Windows のシステムライブラリ
	target_link_libraries(krkrpocket PRIVATE ntdll userenv ws2_32 bcrypt)
endif ()
