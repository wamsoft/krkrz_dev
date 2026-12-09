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
# Rust の no_std アーカイブは compiler_builtins の C ライブラリ名 (memcpy / strlen / wcslen / sin など) を
# 弱シンボルで持っている。本体へ静的にリンクすると共有ライブラリの libc より先にこちらが選ばれ、本体全体が
# これを使ってしまう。特に wcslen は Rust 側が wchar_t = 4 byte 前提なので、wchar_t が 2 byte の機種では
# 本体の文字列の長さがすべて狂う (PS5 で、ログが途中で切れ起動時に例外になった)。MSVC 以外では
# これらの名前をアーカイブの中で局所化し、Rust 側も本体と同じシステムの libc を使うようにする
if (NOT MSVC)
	set(_POCKET_OBJCOPY "${CMAKE_OBJCOPY}")
	if (NOT _POCKET_OBJCOPY)
		get_filename_component(_CC_DIR "${CMAKE_C_COMPILER}" DIRECTORY)
		find_program(_POCKET_OBJCOPY NAMES llvm-objcopy objcopy HINTS "${_CC_DIR}")
	endif ()
	if (_POCKET_OBJCOPY)
		set(_POCKET_LIBC_NAMES
			memcpy memmove memset memcmp bcmp strlen wcslen acos acosf acosh acoshf asin
			asinf asinh asinhf atan atan2 atan2f atanf cbrt cbrtf ceil ceilf copysign
			copysignf cos cosf cosh coshf erf erfc erfcf erff exp exp2 exp2f
			expf expm1 expm1f fabs fabsf fdim fdimf floor floorf fma fmaf fmax
			fmaxf fmin fminf fmod fmodf hypot hypotf ilogb ilogbf ldexp ldexpf log
			log10 log10f log1p log1pf log2 log2f logf pow powf rint rintf round
			roundf scalbn scalbnf sin sinf sinh sinhf sqrt sqrtf tan tanf tanh
			tanhf tgamma tgammaf trunc truncf
		)
		set(_POCKET_LOCALIZE_FILE "${CMAKE_CURRENT_BINARY_DIR}/pocket_localize_symbols.txt")
		string(REPLACE ";" "\n" _POCKET_LIBC_LINES "${_POCKET_LIBC_NAMES}")
		file(WRITE "${_POCKET_LOCALIZE_FILE}" "${_POCKET_LIBC_LINES}\n")
		set(_POCKET_LIB_LOCAL "${CMAKE_CURRENT_BINARY_DIR}/libpocket_runtime_local.a")
		add_custom_command(OUTPUT "${_POCKET_LIB_LOCAL}"
			COMMAND "${_POCKET_OBJCOPY}" "--localize-symbols=${_POCKET_LOCALIZE_FILE}" "${_POCKET_LIB}" "${_POCKET_LIB_LOCAL}"
			DEPENDS "${_POCKET_LIB}" "${_POCKET_LOCALIZE_FILE}"
			COMMENT "krkrpocket: localizing libc names in the PocketJS runtime archive")
		add_custom_target(krkrpocket_runtime_local DEPENDS "${_POCKET_LIB_LOCAL}")
		add_dependencies(krkrpocket_guest krkrpocket_runtime_local)
		set(_POCKET_LIB "${_POCKET_LIB_LOCAL}")
	else ()
		message(WARNING "krkrpocket: objcopy not found; libc names in the PocketJS archive stay global")
	endif ()
endif ()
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
# kzgpu の純 C ヘッダー (関数表 kzgpu_host_api と 2D メッシュの構造体)。本体と同じ kzgpu があればそれを、
# 無ければ写し (kzgpu_c/。kzgpu の include/kzgpu から写したもの。元が変わったら写し直す) を使う
if (DEFINED KRKRZ_KZGPU_DIR AND EXISTS "${KRKRZ_KZGPU_DIR}/include/kzgpu/kzgpu_host_api.h")
	target_include_directories(krkrpocket PRIVATE ${KRKRZ_KZGPU_DIR}/include/kzgpu)
else ()
	target_include_directories(krkrpocket PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/kzgpu_c)
endif ()
target_link_libraries(krkrpocket PRIVATE krkrpocket_guest)
if (WIN32)
	# Rust (no_std) アーカイブが参照する Windows のシステムライブラリ
	target_link_libraries(krkrpocket PRIVATE ntdll userenv ws2_32 bcrypt)
endif ()
