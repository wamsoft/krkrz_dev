#---------------------------------------------------------------------------
# 標準ツール (src/tools/krkrz_tools) のビルドと install
#
# krkrz_tools はツールごとに exe 1 本で配るため、MSVC ランタイムも vcpkg の
# ライブラリも静的リンク (triplet *-windows-static) で作る。本体とは triplet も
# ランタイムも違うので add_subdirectory では取り込まず、ExternalProject で
# 別のビルドとして作る (ビルド先は <build>/krkrz_tools、常に Release)。
#
#   make / cmake --build   … 本体と一緒にツールもビルドする
#   make install           … <prefix>/tools/ にツールの exe とライセンスを置く
#
# KRKRZ_BUILD_TOOLS=OFF でビルドしない。既定はデスクトップ (Windows / Linux / macOS) で ON、
# モバイルと wasm は OFF (ツールはデスクトップ用)。Linux / macOS の triplet は本体と同じ
# (x64-linux / x64-osx などは vcpkg の既定で静的ライブラリなので、そのまま exe 1 本になる)。
#
# KRKRZ_TOOLS_GUI (AUTO / ON / OFF) … ツールに画面を入れるか (krkrz_tools の KRT_GUI へ渡す)。
#   画面を作るには PocketJS の SDK が要る。本体が用意したもの (既定では公開済みのもの) を渡し、
#   PocketJS の版が違うときや本体に無いときは、bun と cargo (Rust) でツール側が作る。
#   KZPOCKET_SDK_DIR を渡せば、それを使う。
#   AUTO (既定) は、無ければ警告を出して CLI だけのツールを作る。ON は無ければ失敗させる (配布物用)。
#
# 初回は krkrz_tools 用の vcpkg ライブラリ (静的版) のビルドで時間がかかる。
#---------------------------------------------------------------------------
# 外枠 (krkrz_windows など) から include するときは KRKRZ_TOOLS_SOURCE_DIR で場所を渡す
if(DEFINED KRKRZ_TOOLS_SOURCE_DIR)
    set(_KRKRZ_TOOLS_DIR "${KRKRZ_TOOLS_SOURCE_DIR}")
else()
    set(_KRKRZ_TOOLS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src/tools/krkrz_tools")
endif()

if(ANDROID OR IOS OR EMSCRIPTEN)
    set(_krkrz_tools_default OFF)
else()
    set(_krkrz_tools_default ON)
endif()
option(KRKRZ_BUILD_TOOLS "標準ツール (src/tools/krkrz_tools) をビルドし、install で tools/ に置く" ${_krkrz_tools_default})

set(KRKRZ_TOOLS_GUI "AUTO" CACHE STRING "標準ツールに画面を入れるか (AUTO / ON / OFF)")
set_property(CACHE KRKRZ_TOOLS_GUI PROPERTY STRINGS AUTO ON OFF)

if(NOT KRKRZ_BUILD_TOOLS)
    return()
endif()
if(NOT EXISTS "${_KRKRZ_TOOLS_DIR}/CMakeLists.txt")
    message(WARNING "KRKRZ_BUILD_TOOLS: ${_KRKRZ_TOOLS_DIR} がありません (git submodule update --init --recursive)。ツールはビルドしません")
    return()
endif()

# 本体の triplet (x64-windows など) から、同じアーキテクチャの静的版を決める
set(_krkrz_tools_triplet "")
if(VCPKG_TARGET_TRIPLET MATCHES "^([a-z0-9]+)-windows")
    set(_krkrz_tools_triplet "${CMAKE_MATCH_1}-windows-static")
elseif(VCPKG_TARGET_TRIPLET)
    set(_krkrz_tools_triplet "${VCPKG_TARGET_TRIPLET}")
endif()

set(_krkrz_tools_stage "${CMAKE_BINARY_DIR}/krkrz_tools-install")
set(_krkrz_tools_args
    "-DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}"
    "-DVCPKG_TARGET_TRIPLET=${_krkrz_tools_triplet}"
    # 本体は VCPKG_MANIFEST_DIR を build 側のマージ済みマニフェストへ向けているので、
    # ツール側は自分の vcpkg.json を使うよう明示する
    "-DVCPKG_MANIFEST_DIR=${_KRKRZ_TOOLS_DIR}"
    "-DCMAKE_INSTALL_PREFIX=${_krkrz_tools_stage}"
    # 1 つの構成しか持たないジェネレータ (Ninja / Makefile) では --config が効かないので、ここでも指定する
    "-DCMAKE_BUILD_TYPE=Release"
    "-DKRT_INSTALL_BINDIR=."
    "-DKRT_GUI=${KRKRZ_TOOLS_GUI}"
)
# 画面を作るための PocketJS の SDK とソース。SDK が無指定なら本体の kzpocket が用意したもの (KZPOCKET_SDK_RESOLVED) を、
# ツールの kzpocket が求める PocketJS と同じ版のときだけ渡す。どちらも無ければツール側が用意する
set(_krkrz_tools_sdk "${KZPOCKET_SDK_DIR}")
if(NOT _krkrz_tools_sdk AND KZPOCKET_SDK_RESOLVED AND EXISTS "${KZPOCKET_SDK_RESOLVED}/sdk-manifest.json")
    file(READ "${KZPOCKET_SDK_RESOLVED}/sdk-manifest.json" _krkrz_tools_json)
    string(JSON _krkrz_tools_have ERROR_VARIABLE _krkrz_tools_err GET "${_krkrz_tools_json}" source revision)
    set(_krkrz_tools_want "")
    foreach(_file PocketSdk.cmake PocketSdkBuild.cmake)
        if(EXISTS "${_KRKRZ_TOOLS_DIR}/external/kzpocket/cmake/${_file}")
            file(STRINGS "${_KRKRZ_TOOLS_DIR}/external/kzpocket/cmake/${_file}" _line REGEX "^set\\(_kzp_default_rev ")
            if(_line MATCHES "\"([0-9a-f]+)\"")
                set(_krkrz_tools_want "${CMAKE_MATCH_1}")
            endif()
        endif()
    endforeach()
    if(_krkrz_tools_want AND _krkrz_tools_have STREQUAL _krkrz_tools_want)
        set(_krkrz_tools_sdk "${KZPOCKET_SDK_RESOLVED}")
    endif()
endif()
if(_krkrz_tools_sdk)
    list(APPEND _krkrz_tools_args "-DKZPOCKET_SDK_DIR=${_krkrz_tools_sdk}")
endif()
if(POCKETJS_DIR)
    list(APPEND _krkrz_tools_args "-DPOCKETJS_DIR=${POCKETJS_DIR}")
endif()
if(CMAKE_C_COMPILER)
    list(APPEND _krkrz_tools_args "-DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}")
endif()
if(CMAKE_CXX_COMPILER)
    list(APPEND _krkrz_tools_args "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}")
endif()
if(GIT_EXECUTABLE)
    list(APPEND _krkrz_tools_args "-DGIT_EXECUTABLE=${GIT_EXECUTABLE}")
endif()
# macOS: 作るアーキテクチャを本体に合わせる (osx プリセットが指定する。
# 無いとホストの既定になり、Intel の Mac で arm64-osx を作るとツールだけ x86_64 になる)。
# 複数指定 (universal) の ; は LIST_SEPARATOR の | で渡す
if(APPLE AND CMAKE_OSX_ARCHITECTURES)
    string(REPLACE ";" "|" _krkrz_tools_osx_archs "${CMAKE_OSX_ARCHITECTURES}")
    list(APPEND _krkrz_tools_args "-DCMAKE_OSX_ARCHITECTURES=${_krkrz_tools_osx_archs}")
endif()
# 本体の overlay port (src/core/cmake/vcpkg-ports。osx プリセットが指定する) をツール側にも
# 効かせる。ツールの sig / krkrcheck も libtomcrypt を使うので、上流の port のままだと
# ホストと違うアーキテクチャで作れない
if(VCPKG_OVERLAY_PORTS)
    string(REPLACE ";" "|" _krkrz_tools_overlay_ports "${VCPKG_OVERLAY_PORTS}")
    list(APPEND _krkrz_tools_args "-DVCPKG_OVERLAY_PORTS=${_krkrz_tools_overlay_ports}")
endif()
# MSVC の /showIncludes を英語に固定する (本体と同じ。src/core/cmake/MsvcEnglishOutput.cmake)。
# configure (接頭辞の測定) は VSLANG=1033 を立てた cmake で走らせ、ビルド時はコンパイラを
# launcher 経由で起動する。launcher のリストは LIST_SEPARATOR の | で渡す
set(_krkrz_tools_cmake_command "${CMAKE_COMMAND}")
if(MSVC AND CMAKE_GENERATOR MATCHES "Ninja")
    set(_krkrz_tools_cmake_command "${CMAKE_COMMAND}" -E env VSLANG=1033 "${CMAKE_COMMAND}")
    list(APPEND _krkrz_tools_args
        "-DCMAKE_C_COMPILER_LAUNCHER=${CMAKE_COMMAND}|-E|env|VSLANG=1033"
        "-DCMAKE_CXX_COMPILER_LAUNCHER=${CMAKE_COMMAND}|-E|env|VSLANG=1033")
endif()

include(ExternalProject)
ExternalProject_Add(krkrz_tools
    SOURCE_DIR      "${_KRKRZ_TOOLS_DIR}"
    BINARY_DIR      "${CMAKE_BINARY_DIR}/krkrz_tools"
    INSTALL_DIR     "${_krkrz_tools_stage}"
    CMAKE_COMMAND   ${_krkrz_tools_cmake_command}
    LIST_SEPARATOR  |
    CMAKE_ARGS      ${_krkrz_tools_args}
    BUILD_COMMAND   ${CMAKE_COMMAND} --build <BINARY_DIR> --config Release
    INSTALL_COMMAND ${CMAKE_COMMAND} --install <BINARY_DIR> --config Release
    # ツールのソースの変更を拾うため毎回ビルドを呼ぶ (変更が無ければすぐ終わる)
    BUILD_ALWAYS    ON
    USES_TERMINAL_CONFIGURE ON
    USES_TERMINAL_BUILD ON
)

install(DIRECTORY "${_krkrz_tools_stage}/" DESTINATION tools USE_SOURCE_PERMISSIONS)
message(STATUS "krkrz_tools: ${_KRKRZ_TOOLS_DIR} (triplet ${_krkrz_tools_triplet}) → install で tools/")
