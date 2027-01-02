"""Extract TJS native class / member inventory from src/core.

Scans C++ sources under src/core/common (plus optional --extra paths) for:
  - tTJSNC_<Class>::tTJSNC_<Class>(...)  constructor bodies
  - TJS_BEGIN_NATIVE_METHOD_DECL(/*func. name*/foo)        -> method
  - TJS_BEGIN_NATIVE_PROP_DECL(foo)                        -> property
  - TJS_BEGIN_NATIVE_EVENT_DECL(foo)                       -> event

Macro-based decls are assigned to the *most recently opened* tTJSNC_X
constructor above them in the same file.

Additionally, two runtime-registration patterns are detected and assigned
to the file's *primary* tTJSNC_X (when there's exactly one class-of-interest
constructor in the file):

  - PropSet(TJS_MEMBERENSURE, TJS_W("name"), ...)  -> property/event
        Used in Initialize() bodies to register members at construction time
        (e.g. System::exceptionHandler, System::onActivate). Names matching
        ^on[A-Z] are categorized as events, else as properties.
  - static ttstr eventname(TJS_W("name"))          -> event
        The standard pattern for TVPPostEvent dispatch (e.g. Window::onClick,
        Window::onHintChanged, Window::onDisplayRotate). Always categorized
        as an event.

The classes-of-interest list below filters noise (tjs2 internals like
tTJSNC_Array are excluded by default).

Writes doc/_inventory.json with shape:
  {
    "<ClassName>": {
       "file": "<rel path>",
       "methods": [...], "properties": [...], "events": [...]
    }
  }

Usage: python tools/docgen/scan_tjs.py [--out PATH]
"""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
DEFAULT_OUT = REPO / "doc" / "_inventory.json"

# Classes whose binding files we want to scan. These correspond to the
# TJS-exposed application object model documented in doc/reference/. Add or
# remove as the public surface evolves.
CLASSES = {
    "Layer", "Bitmap", "BitmapLayerTreeOwner", "Font", "ImageFunction",
    "Window", "NullDrawDevice", "BasicDrawDevice",
    "SDLDrawDevice", "OGLDrawDevice", "GPUDrawDevice",
    "Scripts", "Storages", "System", "Timer", "Debug", "Clipboard",
    "AsyncTrigger", "Plugins", "Rect", "Console", "VideoOverlay",
    "WaveSoundBuffer", "SoundBuffer", "SoundListener",
    "TextWriteStream", "TextReadStream", "BinaryStream",
    "ElementsDialog", "ElementsPanel", "PocketDialog", "Agent", "WebServer",
}

# Members present in the C++ binding but intentionally excluded from the
# documented surface — typically platform-specific things that the project
# decided not to advertise. Keyed as "Class.member".
EXCLUDED_MEMBERS: set[str] = set()

CTOR_RE = re.compile(
    r"tTJSNC_(\w+)\s*::\s*tTJSNC_\1\s*\("
    # require return-type prefix so we don't match factory CALLS
    # (e.g. `BitmapClass = TVPCreateNativeClass_Bitmap();` in
    # BitmapDrawDevice.cpp would otherwise misattribute Show()'s onDraw to
    # Bitmap).
    r"|tTJSNativeClass\s*\*\s*TVPCreateNativeClass_(\w+)\s*\("
)
# A factory function's name suffix is usually the class it builds, but not
# always: TVPCreateNativeClass_QueueSoundBuffer() actually does
# `new tTJSNC_WaveSoundBuffer()` (QueueSoundBuffer is the impl of the public
# WaveSoundBuffer class) and registers members onto it via *_DECL_OUTER(cls,..).
# Prefer the class actually instantiated so those members map to the documented
# class. Searched only near the factory opening (the `new` is the first stmt).
NEW_INSTANCE_RE = re.compile(r"new\s+tTJSNC_(\w+)\s*\(")

# C++ binding-class name (tTJSNC_Xxx) -> TJS-visible class name, for classes
# whose registration name differs from the C++ token (rename kept the C++
# internals). Applied to ctor-span names before the CLASSES filter.
CLASS_ALIASES = {
    "Dialog": "ElementsDialog",
    "SDLGpuDrawDevice": "GPUDrawDevice",
}
DECL_RES = {
    "method":  re.compile(r"TJS_BEGIN_NATIVE_METHOD_DECL\(\s*(?:/\*[^*]*\*/\s*)?(\w+)\s*\)"),
    "property": re.compile(r"TJS_BEGIN_NATIVE_PROP_DECL\(\s*(?:/\*[^*]*\*/\s*)?(\w+)\s*\)"),
    "event":   re.compile(r"TJS_BEGIN_NATIVE_EVENT_DECL\(\s*(?:/\*[^*]*\*/\s*)?(\w+)\s*\)"),
}

# Project-local helper macros that wrap a TJS_BEGIN_NATIVE_*_DECL inside their
# body. The DECL_RES regexes would otherwise pick up the macro parameter name
# (e.g. `propname`) from the `#define` body itself, while never seeing the
# actual property names registered by the macro *invocations*. Listing the
# call sites here lets scan_tjs identify the registered members correctly.
HELPER_MACRO_RES = {
    "property": [
        re.compile(r"\bTVP_DEF_PAD_AXIS_PROP\s*\(\s*(\w+)\s*,"),
        re.compile(r"\bGPU_DD_RO_PROP\s*\(\s*(\w+)\s*,"),
    ],
}

# Lines inside multi-line `#define ... \` blocks confuse DECL_RES because
# they look identical to real decls; strip them before scanning.
DEFINE_BLOCK_RE = re.compile(
    r"^[ \t]*#\s*define\b[^\n]*(?:\\\n[^\n]*)+",
    re.MULTILINE,
)

# Runtime-registration patterns. Both produce member names that must be
# attributed to the file's primary tTJSNC class (ctor proximity does not
# work — these calls live in Initialize() bodies or free functions outside
# any ctor span).
PROPSET_RE = re.compile(
    # require bare `PropSet(...)` (implicit `this->`) — exclude
    # `dict->PropSet(...)` which populates a returned dictionary, not the
    # class itself.
    r'(?<![\w.>])PropSet\s*\(\s*TJS_MEMBERENSURE\s*,\s*TJS_W\(\s*"(\w+)"\s*\)'
)
EVENTNAME_RE = re.compile(
    r'static\s+ttstr\s+eventname\s*\(\s*TJS_W\(\s*"(\w+)"\s*\)\s*\)'
)
EVENT_NAME_PREFIX_RE = re.compile(r"^on[A-Z]")
# GPUDrawDevice はイベントを自前の FireEvent( TJS_W("onXxx") [, immediate] ) で投げる
FIREEVENT_RE = re.compile(r'\bFireEvent\s*\(\s*TJS_W\(\s*"(on[A-Z]\w*)"\s*\)\s*[,)]')

# プラットフォーム側のウィンドウ実装は tTJSNC_Window のコンストラクタを持たないが、
# Window のイベントを投げている (registerExEvent 系 / onDeviceChanged / onPaste)。
# ファイル名 (src/core からの相対パス) → クラス名 で紐付ける。
EVENT_SOURCE_FILES = {
    "win32/environ/WindowFormUnit.cpp": "Window",
    "sdl3/environ/form.cpp": "Window",
    # ElementsDialog のクラスへ代入された関数を呼ぶ static なイベント
    # (onA11yActiveChanged / onGameA11yAction)。
    "plugins/krkrelements/ElementsDialogManager.cpp": "ElementsDialog",
}
# 複数のクラスが共有する登録関数だけを持つファイル (src/core からの相対パス) →
# そのメンバを持つクラス名。 クラスのコンストラクタが無いので scan_file では拾えない。
SHARED_MEMBER_FILES = {
    # TVPAddA11yMembers (読み上げ。 announce / a11yMode / setGameA11y など)
    "common/visual/A11yService.cpp": ("ElementsDialog", "PocketDialog"),
}
SHARED_EVENT_RE = re.compile(
    r'(?:CallClassEvent\(|PendingAction\s*\{)\s*TJS_W\(\s*"(on[A-Z]\w*)"\s*\)'
)
FIRE_EX_EVENT_RE = re.compile(r'FireExEvent(?:Rect)?\s*\(\s*TJS_W\(\s*"(on[A-Z]\w*)"\s*\)')
EVNAME_RE = re.compile(
    r'static\s+ttstr\s+ev(?:ent)?name\s*\(\s*TJS_W\(\s*"(on[A-Z]\w*)"\s*\)\s*\)'
)
# クラスオブジェクトから名前でイベント関数を引いて呼ぶ形
# (PropGet(0, TJS_W("onX"), ...) / PendingAction{nullptr, TJS_W("onX"), ...})。
CLASS_EVENT_RE = re.compile(
    r'(?:PropGet\(\s*0\s*,|PendingAction\s+\w+\s*\{\s*nullptr\s*,)\s*TJS_W\(\s*"(on[A-Z]\w*)"\s*\)'
)


def scan_event_source(path: Path, cls: str) -> dict[str, dict]:
    try:
        text = path.read_text(encoding="utf-8", errors="ignore")
    except OSError:
        return {}
    names = sorted({m.group(1) for rx in (FIRE_EX_EVENT_RE, EVNAME_RE, CLASS_EVENT_RE)
                    for m in rx.finditer(text)} - {n.split(".", 1)[1]
                    for n in EXCLUDED_MEMBERS if n.startswith(cls + ".")})
    if not names:
        return {}
    return {cls: {"file": None, "methods": [], "properties": [], "events": names}}


def scan_shared_members(path: Path) -> dict[str, set[str]]:
    """SHARED_MEMBER_FILES のファイルが登録するメンバとイベントを拾う。"""
    text = _strip_define_blocks(path.read_text(encoding="utf-8", errors="ignore"))
    return {
        "methods": set(DECL_RES["method"].findall(text)),
        "properties": set(DECL_RES["property"].findall(text)),
        "events": set(DECL_RES["event"].findall(text)) | set(SHARED_EVENT_RE.findall(text)),
    }


def _strip_define_blocks(text: str) -> str:
    """Replace multi-line `#define ... \\` blocks with blanks of equal length.

    Preserves offsets so other regex matches stay correctly attributed to the
    enclosing constructor span.
    """
    def blank(m: re.Match) -> str:
        return "".join("\n" if c == "\n" else " " for c in m.group(0))
    return DEFINE_BLOCK_RE.sub(blank, text)


def scan_file(path: Path) -> dict[str, dict]:
    try:
        raw = path.read_text(encoding="utf-8", errors="ignore")
    except OSError:
        return {}
    text = _strip_define_blocks(raw)

    # Gather constructor openings: (class_name, offset).
    ctor_spans: list[tuple[int, str]] = []
    for m in CTOR_RE.finditer(text):
        name = m.group(1) or m.group(2)
        if m.group(2):
            # factory function: prefer the class it actually `new`s (handles
            # TVPCreateNativeClass_QueueSoundBuffer -> tTJSNC_WaveSoundBuffer).
            nm = NEW_INSTANCE_RE.search(text, m.start(), m.start() + 500)
            if nm:
                name = nm.group(1)
        if name:
            ctor_spans.append((m.start(), CLASS_ALIASES.get(name, name)))
    if not ctor_spans:
        return {}
    ctor_spans.sort()

    def class_at(offset: int) -> str | None:
        last = None
        for off, name in ctor_spans:
            if off > offset:
                break
            last = name
        return last

    classes: dict[str, dict] = {}

    def add(cls: str, key: str, name: str):
        if f"{cls}.{name}" in EXCLUDED_MEMBERS:
            return
        bucket = classes.setdefault(cls, {
            "file": None,
            "methods": [],
            "properties": [],
            "events": [],
        })
        if name not in bucket[key]:
            bucket[key].append(name)

    for kind, rx in DECL_RES.items():
        for m in rx.finditer(text):
            cls = class_at(m.start())
            if cls is None or cls not in CLASSES:
                continue
            key = {"method": "methods", "property": "properties", "event": "events"}[kind]
            add(cls, key, m.group(1))

    # Project-local helper macros that wrap a DECL inside their body. Use the
    # stripped text so that the macro DEFINITION line (which also matches the
    # regex with the parameter name) is excluded; only real invocations remain.
    for kind, rxs in HELPER_MACRO_RES.items():
        for rx in rxs:
            for m in rx.finditer(text):
                cls = class_at(m.start())
                if cls is None or cls not in CLASSES:
                    continue
                key = {"method": "methods", "property": "properties", "event": "events"}[kind]
                add(cls, key, m.group(1))

    # Runtime-registration patterns are tied to the file as a whole, since
    # PropSet / TVPPostEvent calls usually sit in Initialize() bodies or free
    # helper functions that are outside any tTJSNC_X constructor span. Only
    # apply them when the file has exactly one class-of-interest constructor
    # — otherwise we'd guess wrong on multi-class binding files.
    cls_in_file = [n for _, n in ctor_spans if n in CLASSES]
    primary = cls_in_file[0] if len(set(cls_in_file)) == 1 else None
    if primary:
        for m in PROPSET_RE.finditer(text):
            name = m.group(1)
            key = "events" if EVENT_NAME_PREFIX_RE.match(name) else "properties"
            add(primary, key, name)
        for m in EVENTNAME_RE.finditer(text):
            add(primary, "events", m.group(1))
        for m in FIREEVENT_RE.finditer(text):
            add(primary, "events", m.group(1))

    return classes

def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(DEFAULT_OUT))
    ap.add_argument("--root", default=str(REPO / "src" / "core"))
    args = ap.parse_args()

    root = Path(args.root)
    if not root.exists():
        print(f"src/core not found: {root}")
        return 2

    inventory: dict[str, dict] = {}
    pending_events: dict[str, set[str]] = {}
    pending_shared: list[tuple[str, dict[str, set[str]]]] = []
    file_count = 0
    for p in root.rglob("*.cpp"):
        # skip external / generated / build output
        parts = set(p.parts)
        if "external" in parts or "build" in parts or "tp_stub" in parts:
            continue
        rel = p.relative_to(root).as_posix()
        if rel in EVENT_SOURCE_FILES:
            # イベントだけを足す。 ここを「クラスを定義しているファイル」には
            # しないよう、inventory の file はコンストラクタのある側に任せる
            for cls, info in scan_event_source(p, EVENT_SOURCE_FILES[rel]).items():
                pending_events.setdefault(cls, set()).update(info["events"])
        for cls in SHARED_MEMBER_FILES.get(rel, ()):
            pending_shared.append((cls, scan_shared_members(p)))
        found = scan_file(p)
        if not found:
            continue
        file_count += 1
        for cls, info in found.items():
            existing = inventory.setdefault(cls, {
                "file": str(p.relative_to(REPO)).replace("\\", "/"),
                "methods": [],
                "properties": [],
                "events": [],
            })
            # Prefer the first file we found that defines this class.
            for k in ("methods", "properties", "events"):
                for name in info[k]:
                    if name not in existing[k]:
                        existing[k].append(name)

    for cls, names in pending_events.items():
        if cls not in inventory:
            continue
        ev = inventory[cls]["events"]
        for name in names:
            if name not in ev:
                ev.append(name)

    for cls, members in pending_shared:
        if cls not in inventory:
            continue
        for k, names in members.items():
            inventory[cls][k].extend(names - set(inventory[cls][k]))

    # sort member lists for stable diffs
    for info in inventory.values():
        for k in ("methods", "properties", "events"):
            info[k].sort()

    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(
        json.dumps(inventory, indent=2, ensure_ascii=False, sort_keys=True) + "\n",
        encoding="utf-8",
    )
    total = sum(len(v["methods"]) + len(v["properties"]) + len(v["events"])
                for v in inventory.values())
    print(f"[scan_tjs] scanned {file_count} binding files, "
          f"{len(inventory)} classes, {total} members -> {out_path}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
