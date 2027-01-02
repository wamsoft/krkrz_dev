# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repository is

`krkrz_dev` is the **umbrella development repository** for 吉里吉里Z (Kirikiri Z). It does not contain engine source code of its own — instead it aggregates, via git submodules, the engine core, every plugin, TJS2 script libraries (KAG3, Krkr2Compat, samples, tests) under a single CMake build. Almost every path under `src/plugins/*`, `src/core`, `script/*`, and `src/tools/*/` is a submodule with its own upstream repo (see `.gitmodules`). Clone with `--recursive` or run `git submodule update --init --recursive` before building. Documentation is now SSOT in `doc/` (mkdocs site) — no submodule.

The top-level `CMakeLists.txt` only picks which plugins to build and then delegates to `src/core` (the engine) via `add_subdirectory`. For engine-internal architecture — WINVER vs SDL3 vs LIB variants, the OpenGL ES draw-device path, SIMD layout, generated files, build flags, the SIMD parity CTest harness, etc. — **read `src/core/CLAUDE.md`**. Do not duplicate that information here.

This umbrella builds the Win32 / desktop native targets. **Browser (Emscripten/wasm), Android, iOS, Linux and Windows distribution-package builds live in separate external "外枠" repos** that consume this repo as their engine source via `KRKRZ_BASE` (cloned next to `krkrz_dev`), touching only platform-specific build/packaging: `krkrz_web` (https://github.com/wamsoft/krkrz_web, wasm32/SDL3 — shared binary + `web://` on-demand delivery sidecars, `web-config.json`) `krkrz_android` (https://github.com/wamsoft/krkrz_android, Gradle+NDK, `app-config.json`) and `krkrz_ios` (https://github.com/wamsoft/krkrz_ios, CMake Xcode generator + vcpkg, all plugins static, `ios-config.json` sharing the `cmake`/`assetPack` schema with Android) and `krkrz_linux` (https://github.com/wamsoft/krkrz_linux, sniper SDK container build → runnable folder + tar.gz, `linux-config.json` with the same schema; writes `orgname`/`appname` into `<exe>.cf` to fix the per-title save folder) and `krkrz_windows` (https://github.com/wamsoft/krkrz_windows, x64 only, SDL or WINVER, folder + zip + optional Inno Setup installer, exe made by the standard releaser `krkrrelease`, optional bundled `krkrcheck`, Authenticode → `.sig` re-sign, `windows-config.json` with the same schema; embeds `-datapath` so saves default to Documents) and `krkrz_gdk` (https://github.com/wamsoft/krkrz_gdk, Microsoft GDK for PC / Xbox, `gdk-config.json`). See the README and each repo's own README for details.

## Build commands (umbrella level)

vcpkg is required; set `VCPKG_ROOT` before configuring. The top-level `Makefile` is a thin wrapper around CMake presets defined in `src/core/CMakePresets.json`.

```bash
# Configure + build + install (preset auto-picked from OS; defaults to Release)
make prebuild          # cmake --preset $(PRESET) $(CMAKEOPT)
make                   # cmake --build
make install           # installs under bin/$(PRESET)/$(BUILD_TYPE)
make clean
make run               # Windows only: builds, copies plugin DLLs next to exe, runs krkrz(64).exe $(DATAPATH)

# Override preset / config / cmake args
PRESET=x64-windows-win BUILD_TYPE=Debug CMAKEOPT='-DKRKRZ_USE_SJIS=ON' make prebuild build
```

- `CMAKEOPT` in the root Makefile is empty by default (`CMAKEOPT?=`; the old default `-DKRKRZ_USE_SJIS=YES` was dropped). Pass `CMAKEOPT='-DKRKRZ_USE_SJIS=ON'` for an SJIS build. The option name is `KRKRZ_USE_SJIS` — the older `USESJIS` no longer exists. Cached values stick across `make prebuild`: to return an option to its default, pass `-U<NAME>` once.
- `make run` uses `DATAPATH` (default `src/core/data`) as the game data argument and on Windows copies `plugin/` or `plugin64/` DLLs (ANGLE `libEGL.dll` / `libGLESv2.dll`) into `build/<preset>/core/<config>/plugin64` (next to the exe) so OpenGL works at runtime. Built plugins themselves are output to that same `plugin64/` folder by CMake, so the build-tree exe loads the current plugins without copying.
- For SJIS win32 legacy builds, launch from the Visual Studio **x86** Developer Command Prompt — vcpkg misbehaves otherwise (see `README.md`).
- Available presets and preset naming are documented in `src/core/CLAUDE.md`; the umbrella Makefile only auto-picks a default.
- The standard tools (`src/tools/krkrz_tools`, submodule) are built as an **ExternalProject** (`cmake/KrkrzTools.cmake`), not `add_subdirectory`: they link the MSVC runtime and vcpkg libs statically (triplet `<arch>-windows-static`, derived from the engine's triplet) so each tool ships as one exe. Build dir `build/<preset>/krkrz_tools` (always Release); `make install` copies the exes to `<prefix>/tools/`. `KRKRZ_BUILD_TOOLS` defaults ON on desktop (Windows / Linux / macOS; Linux and macOS use the engine's triplet, which vcpkg builds static by default) and OFF for Android / iOS / wasm. `KRKRZ_TOOLS_GUI` (`AUTO` / `ON` / `OFF`, passed on as the tools' `KRT_GUI`) selects whether they get a native window; that needs the PocketJS SDK — the one the engine's kzpocket resolved is passed on when the PocketJS revision matches (by default the published prebuilt SDK), otherwise `KZPOCKET_SDK_DIR` or bun + cargo — and `AUTO` falls back to CLI-only exes with a warning.

There are no automated tests at this umbrella level. The only test target is the SIMD parity CTest harness inside `src/core` (`krkrz_simd_parity_test`, CTest name `simd_parity`), described in `src/core/CLAUDE.md`.

**Windows builds**: the verification baseline is **Visual Studio 2022 v17.14 with its bundled CMake / Ninja**; other VS versions or separately installed CMake toolchains are untested.

**Linux builds**: the verification baseline for the `x64-linux` preset (both this umbrella and `src/core`) is the Docker build environment from the [steamdev](https://github.com/wamsoft/steamdev) repo's `deckbuild/` — Valve's Steam Linux Runtime 3.0 "sniper" SDK (Debian 11 / glibc 2.31). Do not treat a direct build on a newer-glibc distro (e.g. WSL Ubuntu) as Linux build confirmation. The root `deckproject.toml` is the steamdev project definition (build → stage → deploy to a Steam Deck). SSOT: `src/core/doc/LinuxBuild.md`.

## Plugin selection

Plugins to build live in the top-level `CMakeLists.txt` as two lists consumed by `src/core`:

- `TVP_PLUGINS` — shared, portable plugins built for every variant. Entries are **folder names**; the actual CMake target name(s) may differ (e.g. `gles` → `krkrgles`, `motion` → `krkrmotion` + `krkremote`) — `krkrz_plugin()` registers created targets in the `KRKRZ_PLUGIN_TARGETS` global property and `src/core` resolves them per folder, falling back to folder name for plugins that don't use `krkrz_plugin()`.
- A second block gated on `KRKRZ_VARIANT STREQUAL "WIN"` — Win32-only plugins (`addFont`, `windowEx`, `layerExDraw`, `win32ole`, …) that still use Win32 APIs and have not been ported.
- `TVP_PLUGINS_STATIC` (passed via `CMAKEOPT`) — subset to link statically into the exe; see the plugin-system section of `src/core/CLAUDE.md` for the static-registration contract.

Commented-out entries (`krkrlua`, `resourceRW`, `httpserv`, `steam`) are intentionally excluded from the default build — don't re-enable without checking why. `krkrlive2d` is added only when `$CUBISM_SDK_CORE` (the Core folder of the Cubism SDK) is set in the environment. `krkrstove` is added only for Windows x64 when `$STOVE_PCSDK` (the root of STOVE PC SDK 3.x) is set.

When you need to modify plugin code itself, remember each `src/plugins/<name>/` is its own submodule: commits go to that plugin's upstream repo, not to `krkrz_dev`. The same applies to `src/core` and `script/*`.

## Outstanding work

`TODO.md` at the repo root lists **open issues only** (priority + what is left + link to the detailed SSOT). Details live in their own files — `TODO-<topic>.md` at the root while a plan is in progress, `data/ROADMAP.md` (demos), `src/core/doc/*.md` (engine subsystems) — so keep `TODO.md` thin and link rather than duplicate. When an item is finished, do not delete it: move the row to `doc/history/done.md` with ✅, the date and the commit hash. When a `TODO-<topic>.md` plan is finished, move the file to `doc/history/` and leave any leftovers as one line in `TODO.md`. `doc/history/` is excluded from the public site (`exclude_docs` in `mkdocs.yml`).

## Class reference is generated

`doc/reference/<Class>.md` and `<Class>.en.md` are **generated** by `tools/docgen/tjsdoc.py` — never edit them directly; the next regeneration silently drops the edit. Write the Japanese text in `doc/manual/<Class>.manual.tjs` (plugins: `src/plugins/<name>/manual.tjs`) and the English in the catalog `doc/i18n/en/reference/<Class>.json`, then regenerate (`tjsdoc.py --in doc/manual --in src/plugins`, `--extract en`, `refi18n.py merge`, `--lang en`; see `tools/docgen/README.md`).

## Claude Code skills and their distribution

`.claude/skills/` (`krkrz` / `tjs2` / `elements` / `krkrz-repl` / `krkrz-webui`) is the SSOT; the skills point at docs in this tree (`doc/reference`, `doc/guide`, `doc/topics`, `doc/tjs2`, `src/core/doc/{ElementsDialog,Gamepad,REPL}.md`). They are published as a Claude Code plugin in the **public** repo [wamsoft/krkrz-skills](https://github.com/wamsoft/krkrz-skills), which is a generated copy — never edit it directly. It is **not** updated automatically: after a change to the skills or the docs they bundle, commit here first, then run `bash tools/skills/install.sh --dist ../krkrz-skills --force`, grep the output for private repo / client names, and commit + push that repo. `bash tools/skills/pack_chatgpt.sh --zip` builds the Codex / ChatGPT pack. Details: `tools/skills/README.md`.

## Conventions

**Never put project/client-identifying information in this repository.** This is a
shared, publicly-released umbrella repo. Titles, product names, client names, private
repo names, and issue keys (`ABCD-123` style tracker keys) must not appear **anywhere
that persists**: source code, **comments**, docs, file names, **commit messages
(subject and body)**, branch names, tags, PR/issue text. This applies to every
submodule under this umbrella as well.

Motivation for a change is worth writing down — just generalize it. Write "a title
screen name entry" instead of naming the game, "verified on the target hardware"
instead of naming the client. An issue key belongs in the client-side repo's commit;
here, the change must explain itself. When in doubt, ask "will someone outside this
project read this repo?" — the answer is yes.

Source is UTF-8; comments, identifiers, and commit messages are frequently in Japanese — keep that style when editing existing files. The default branch here is `develop` (not `master`); PRs typically target `master` only for releases.
