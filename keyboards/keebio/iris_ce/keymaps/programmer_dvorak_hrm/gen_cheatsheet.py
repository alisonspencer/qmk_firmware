#!/usr/bin/env python3
# Copyright 2026 Alison Spencer
# SPDX-License-Identifier: GPL-2.0-or-later
"""Generate CHEATSHEET.md and cheatsheet.html from keymap.c and config.h.

Usage: python3 gen_cheatsheet.py [keymap_dir]   (defaults to this script's folder)

Layouts, tap dances, tap-holds, LED colours, combos and timings are read from
the source. Per-layer names and text (LAYERS), COMBO_INFO, GLOBAL_NOTES and
NOTES are hand-written below. Key positions in that
text come from where(), so they follow the keymap; what keys *do* is still
hand-written -- update it when you change behaviour.
Page styling lives in cheatsheet_template.html.
"""
import colorsys
import html
import re
import sys
from dataclasses import dataclass, field
from typing import NamedTuple
from pathlib import Path

KDIR = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent
SRC = (KDIR / "keymap.c").read_text()

# ---------------------------------------------------------------- parsing

def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", "", s, flags=re.S)
    return re.sub(r"//[^\n]*", "", s)

def split_args(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out

def balanced(s, start):
    """s[start] == '(' ; return content up to matching ')'."""
    depth = 0
    for i in range(start, len(s)):
        if s[i] == "(":
            depth += 1
        elif s[i] == ")":
            depth -= 1
            if depth == 0:
                return s[start + 1:i]
    raise ValueError

clean = strip_comments(SRC)
keymaps_block = clean[clean.index("keymaps[][MATRIX_ROWS]"):clean.index("chordal_hold_layout")]
LAYOUTS = {}
for m in re.finditer(r"\[(_\w+)\]\s*=\s*LAYOUT\(", keymaps_block):
    keys = split_args(balanced(keymaps_block, m.end() - 1))
    assert len(keys) == 56, (m.group(1), len(keys))
    LAYOUTS[m.group(1)] = keys

DANCES = {}
for m in re.finditer(r"\[DANCE_(\w+)\]\s*=\s*DANCE\(", clean):
    DANCES["TD_" + m.group(1)] = split_args(balanced(clean, m.end() - 1))

TAPHOLD = {}
th_block = clean[clean.index("tap_holds[] = {"):]
th_block = th_block[:th_block.index("};")]
for m in re.finditer(r"\{(TH_\w+),\s*([^,]+?(?:\([^)]*\))?),\s*(.+?)\}\s*,", th_block):
    TAPHOLD[m.group(1)] = (m.group(2).strip(), m.group(3).strip())
# Real layer-taps aliased with #define, e.g. LT_ENT_SHIFT -> LT(_SHIFT, KC_ENTER).
# (TH_* keys use numeric LT() tags and are handled by tap_holds above.)
for m in re.finditer(r"#define\s+(\w+)\s+LT\((_\w+),\s*(\w+)\)", clean):
    TAPHOLD[m.group(1)] = (m.group(3), f"MO({m.group(2)})")

LEDS = {}
led_block = clean[clean.index("ledmap[]"):]
led_block = led_block[:led_block.index("};\n")]
for m in re.finditer(r"\[(_\w+)\]\s*=\s*\{(.*?)\}\s*,\s*\n", led_block, flags=re.S):
    trip = re.findall(r"\{(\d+),(\d+),(\d+)\}", m.group(2))
    assert len(trip) == 68, (m.group(1), len(trip))
    LEDS[m.group(1)] = [tuple(map(int, t)) for t in trip]

COMBOS = []  # (name, keys, action)
combo_keys = dict(re.findall(r"(\w+_combo)\[\]\s*=\s*\{([^}]*)\}", clean))
for m in re.finditer(r"\[(COMBO_\w+)\]\s*=\s*COMBO\((\w+),\s*(.+?)\),\n", clean):
    keys = [k.strip() for k in combo_keys[m.group(2)].split(",") if k.strip() != "COMBO_END"]
    COMBOS.append((m.group(1), keys, m.group(3)))
# Combos listed in get_combo_must_press_in_order() fire only in key order.
_ordered = re.search(r"get_combo_must_press_in_order\([^)]*\)\s*\{(.*?)return true;", clean, re.S)
ORDERED_COMBOS = set(re.findall(r"case (COMBO_\w+):", _ordered.group(1))) if _ordered else set()

CONFIG_H = (KDIR / "config.h").read_text()

def define(name):
    """Integer value of a #define in config.h."""
    m = re.search(rf"#define\s+{name}\s+(\d+)\b", CONFIG_H)
    if not m:
        sys.exit(f"gen_cheatsheet: no numeric #define {name} in config.h")
    return int(m.group(1))

def secs(ms):
    return f"{ms / 1000:g} s"

# Named as in config.h, so a grep for the config name finds its uses here.
TAPPING_TERM = define("TAPPING_TERM")
TAPPING_TERM_ENTER_SPACE = define("TAPPING_TERM_ENTER_SPACE")
FLOW_TAP_TERM = define("FLOW_TAP_TERM")
COMBO_TERM = define("COMBO_TERM")
COMBO_IDLE_MS = define("COMBO_IDLE_MS")
ONESHOT_TAP_TOGGLE = define("ONESHOT_TAP_TOGGLE")
OSL_DANCE_LOCK_TAPS = define("OSL_DANCE_LOCK_TAPS")
ONESHOT_TIMEOUT = define("ONESHOT_TIMEOUT")
HRM_STICKY_MAX_MS = define("HRM_STICKY_MAX_MS")
TAPPING_TOGGLE = define("TAPPING_TOGGLE")
RGB_MATRIX_TIMEOUT = define("RGB_MATRIX_TIMEOUT")
LAYER_TIMEOUTS = {name.replace("_", " ").title(): int(ms) for name, ms in
                  re.findall(r"#define\s+LAYER_TIMEOUT_(\w+)\s+(\d+)", CONFIG_H)}

def fmt_timeouts():
    groups = {}
    for n, ms in LAYER_TIMEOUTS.items():
        groups.setdefault(ms, []).append(n)
    return "; ".join(f"{secs(ms) if ms else 'never'}: {', '.join(ns)}" for ms, ns in groups.items())

# ---------------------------------------------------------------- physical layout

# Key order in LAYOUT(): r0 L6 R6, r1 L6 R6, r2 L6 R6, r3 L7 R7, thumbs L3 R3.
# Each entry: (half, row, col-in-layout) -> layout index
SLOTS = []
for r in range(3):
    SLOTS += [("L", r, c) for c in range(6)] + [("R", r, c) for c in range(6)]
SLOTS += [("L", 3, c) for c in range(7)] + [("R", 3, c) for c in range(7)]
SLOTS += [("L", 4, c) for c in range(3)] + [("R", 4, c) for c in range(3)]

LED_L = [[0, 2, 3, 5, 6, 8], [14, 13, 12, 11, 10, 9], [15, 16, 17, 18, 19, 20],
         [26, 25, 24, 23, 22, 21, 33], [29, 30, 32]]
LED_R = [[42, 40, 39, 37, 36, 34], [43, 44, 45, 46, 47, 48], [54, 53, 52, 51, 50, 49],
         [67, 55, 56, 57, 58, 59, 60], [66, 64, 63]]

STAG = [0.375, 0.375, 0.125, 0, 0.125, 0.25]
HALF_W = 7.1

def position(half, r, c):
    if half == "L":
        if r < 3 or (r == 3 and c < 6):
            return c, r + STAG[c]
        if r == 3:
            return 6.1, 3.55
        return [(3.5, 4.5), (4.6, 4.6), (5.75, 4.8)][c]
    # right half: layout lists keys left-to-right as seen from above
    if r < 3:
        return 1.1 + c, r + STAG[5 - c]
    if r == 3:
        if c == 0:
            return 0, 3.55
        return 1.1 + c - 1, 3 + STAG[5 - (c - 1)]
    return [(0.35, 4.8), (1.5, 4.6), (2.6, 4.5)][c]

def led_index(half, r, c):
    return (LED_L if half == "L" else LED_R)[r][c]

def slot_of(layer, keycode, nth=0, half=None):
    hits = [i for i, k in enumerate(LAYOUTS[layer]) if k == keycode and half in (None, SLOTS[i][0])]
    return hits[nth]

# Physical names for a slot, counted from the outside of each half.
FINGERS = ["outer", "pinky", "ring", "middle", "index", "inner"]
ROWS = ["top", "home", "bottom", "row 4"]

def slot_parts(i):
    """(side, row, column) for slot i: column is a FINGERS name, or None for
    thumbs and the key above the thumbs (row is then "thumb" / "above")."""
    half, r, c = SLOTS[i]
    side = "left" if half == "L" else "right"
    if r == 4:
        return side, "thumb", (["outer", "middle", "inner"] if half == "L" else ["inner", "middle", "outer"])[c]
    if r == 3 and c == (6 if half == "L" else 0):
        return side, "above", None
    col = c if half == "L" else (5 - c if r < 3 else 6 - c)
    return side, ROWS[r], FINGERS[col]

def where(layer, keycode, nth=0, half=None):
    """Where a key sits, in words: "right outer column, home row",
    "left inner thumb", "the key above the left thumbs"."""
    side, row, col = slot_parts(slot_of(layer, keycode, nth, half))
    if row == "thumb":
        return f"{side} {col} thumb"
    if row == "above":
        return f"the key above the {side} thumbs"
    return f"{side} {col} column, {row}{'' if row == 'row 4' else ' row'}"

# Positions used in the hand-written text below, so it follows the keymap.
W_SPACE = where("_DVORAK", "TD_SPC_SHIFT")
W_ENTER_L = where("_DVORAK", "TD_ENT_SHORTCUTS")
W_ENTER_R = where("_DVORAK", "LT_ENT_SHIFT")
W_OSSFT = where("_DVORAK", "TD_OSSFT_SPC")
W_NUM_L = where("_DVORAK", "TD_NUM_FN")
W_NUM_R = where("_DVORAK", "TD_NUM_ARROWS")
W_SLASH = where("_DVORAK", "TD_SLSH_ARROWS")
W_ARROWS = where("_DVORAK", "TD_ARROWS")

# ---------------------------------------------------------------- labels

BASIC = {
    "KC_QUOTE": "'", "KC_COMMA": ",", "KC_COMM": ",", "KC_DOT": ".", "KC_SLASH": "/",
    "KC_SLSH": "/", "KC_BSLS": "\\", "KC_MINUS": "-", "KC_MINS": "-", "KC_UNDS": "_",
    "KC_SCLN": ";", "KC_COLN": ":", "KC_DQUO": '"', "KC_LABK": "<", "KC_RABK": ">",
    "KC_LPRN": "(", "KC_RPRN": ")", "KC_LBRC": "[", "KC_RBRC": "]", "KC_LCBR": "{",
    "KC_RCBR": "}", "KC_CIRC": "^", "KC_TILD": "~", "KC_HASH": "#", "KC_ASTR": "*",
    "KC_PERC": "%", "KC_AMPR": "&", "KC_PIPE": "|", "KC_AT": "@", "KC_EXLM": "!",
    "KC_EQUAL": "=", "KC_DLR": "$", "KC_QUES": "?", "KC_PLUS": "+", "KC_GRAVE": "`",
    "KC_BSPC": "⌫", "KC_DELETE": "Del", "KC_ENTER": "Enter", "KC_SPACE": "Space",
    "KC_SPC": "Space", "KC_ESCAPE": "Esc", "KC_TAB": "Tab", "KC_LEFT": "←",
    "KC_RIGHT": "→", "KC_UP": "↑", "KC_DOWN": "↓", "KC_HOME": "Home", "KC_END": "End",
    "KC_PAGE_UP": "PgUp", "KC_PGDN": "PgDn",
    "KC_AUDIO_VOL_DOWN": "Vol−", "KC_AUDIO_MUTE": "Mute", "KC_AUDIO_VOL_UP": "Vol+",
    "KC_MEDIA_PREV_TRACK": "⏮", "KC_MEDIA_PLAY_PAUSE": "⏯", "KC_MEDIA_NEXT_TRACK": "⏭",
    "RM_VALU": "LED+", "RM_VALD": "LED−", "QK_BOOT": "BOOT", "QK_LLCK": "🔒", "LYR_TMO": "⏱", "LED_TOG": "💡",
    "STKY_SFT": "⇧",
    "CW_TOGG": "Caps Word", "SELWORD": "Sel word", "SELWBAK": "Sel word←",
    "SELLINE": "Sel line↓", "SELLUP": "Sel line↑",
}
BASIC_DESC = {
    "KC_BSPC": "Backspace", "KC_DELETE": "Forward delete", "KC_AUDIO_VOL_DOWN": "Volume down",
    "KC_AUDIO_VOL_UP": "Volume up", "KC_MEDIA_PREV_TRACK": "Previous track",
    "KC_MEDIA_PLAY_PAUSE": "Play / pause", "KC_MEDIA_NEXT_TRACK": "Next track",
    "RM_VALU": "LED brightness up", "RM_VALD": "LED brightness down",
    "QK_BOOT": "Reboot into the bootloader (for flashing) — the keyboard stops typing",
    "QK_LLCK": "Layer Lock: keep the current layer on after you let go of its key",
    "LYR_TMO": "Turn layer idle timeouts on/off for every layer but Media (LED: green on, red off; remembered after unplugging)",
    "LED_TOG": "All LEDs on/off, layer colors included (remembered after unplugging)",
    "STKY_SFT": "Sticky Shift on/off: Shift stays down so arrows, Home/End and ⌥/⌘ jumps select; turns off when you leave Arrows (LEDs: arrows go mint)",
    "SELWORD": "Select word (press again to extend; with Shift: select line)",
    "SELWBAK": "Select word backward", "SELLINE": "Select line, extend downward",
    "SELLUP": "Select line, extend upward", "KC_PAGE_UP": "Page up", "KC_PGDN": "Page down",
}
# Modifier glyphs. The QMK spellings below are all built from this one table.
MODS = {"SFT": "⇧", "CTL": "⌃", "ALT": "⌥", "GUI": "⌘"}
MOD_LONG = {"SFT": "SHIFT", "CTL": "CTRL", "ALT": "ALT", "GUI": "GUI"}
MOD_FN = {f"{lr}{m}": g for lr in "LR" for m, g in MODS.items()}                    # LGUI(kc)
MOD_T = {f"{f}_T": g for f, g in MOD_FN.items()} | {"ALL_T": "Hyper", "MEH_T": "Meh"}  # LGUI_T(kc)
OSM_MOD = {f"MOD_{f}": g for f, g in MOD_FN.items()}                               # OSM(MOD_LGUI)
MOD_KEYS = {f"KC_{side}_{MOD_LONG[m]}": g for side in ("LEFT", "RIGHT") for m, g in MODS.items()}
MOD_NAME = {"⇧": "Shift", "⌃": "Ctrl", "⌥": "Opt", "⌘": "Cmd"}
MOD_ORDER = "⌃⌥⇧⌘"
SHORTCUT_NAMES = {
    "⌘C": "Copy", "⌘X": "Cut", "⌘V": "Paste", "⌘Z": "Undo", "⇧⌘Z": "Redo", "⌘S": "Save",
    "⌘H": "Hide app", "⌘T": "New tab", "⇧⌘T": "Reopen tab", "⌘W": "Close", "⌘A": "Select all",
    "⌘-": "Zoom out", "⇧⌘=": "Zoom in", "⌘B": "Bold", "⌘I": "Italic", "⌘U": "Underline",
    "⇧Tab": "Back-tab",
    "⌥←": "Jump word left", "⌥→": "Jump word right",
    "⌘←": "Jump to line start", "⌘→": "Jump to line end",
    "⌥⇧←": "Select word left", "⌥⇧→": "Select word right",
    "⇧⌘←": "Select to line start", "⇧⌘→": "Select to line end",
}

def basic_label(kc):
    if kc in BASIC:
        return BASIC[kc]
    if kc in MOD_KEYS:
        return MOD_KEYS[kc]
    m = re.fullmatch(r"KC_([A-Z0-9]|F\d+)", kc)
    if m:
        return m.group(1)
    raise KeyError(kc)

def chord(expr):
    """LGUI(LSFT(KC_Z)) -> (mods, base_kc)."""
    mods = []
    while True:
        m = re.fullmatch(rf"({'|'.join(MOD_FN)})\((.*)\)", expr)
        if not m:
            break
        mods.append(MOD_FN[m.group(1)])
        expr = m.group(2).strip()
    return mods, expr

def chord_label(expr):
    mods, base = chord(expr)
    if mods == ["⇧"] and re.fullmatch(r"KC_[A-Z]", base):
        return base[-1], ""
    if base in MOD_KEYS:
        mods.append(MOD_KEYS[base])
        mods = sorted(set(mods), key=MOD_ORDER.index)
        return "".join(mods), " + ".join(MOD_NAME[x] for x in mods)
    mods = sorted(set(mods), key=MOD_ORDER.index)
    lab = "".join(mods) + basic_label(base)
    return lab, SHORTCUT_NAMES.get(lab, BASIC_DESC.get(base, ""))

class Action(NamedTuple):
    label: str
    desc: str
    is_layer: bool

def action(code):
    """One tap-dance / tap-hold slot -> Action, or None for KC_NO."""
    if code == "KC_NO":
        return None
    m = re.fullmatch(r"(MO|TO|OSL)\((_\w+)\)", code)
    if m:
        L = m.group(2)
        if m.group(1) == "MO":
            return Action(LAYERS[L].short, f"{LAYERS[L].full} layer while held", True)
        if m.group(1) == "OSL":
            return Action(LAYERS[L].short, f"one-shot {LAYERS[L].full}: next key only", True)
        return Action("→" + LAYERS[L].short, f"switch to {LAYERS[L].full}", True)
    lab, desc = chord_label(code)
    return Action(lab, desc or lab, False)

@dataclass
class Key:
    main: str = ""
    sub: list = field(default_factory=list)  # (marker, text)
    kind: str = "normal"                      # normal | none | trans | layer | warn | status
    desc: str = ""
    hint: str = ""                            # small caption, e.g. "Copy"

def fmt(a):
    return a.label + (f" ({a.desc})" if a.desc and a.desc != a.label else "")

def multi(tap, hold, dtap=None, dhold=None, repeat_ok=True):
    k = Key()
    parts = []
    t, h = action(tap), action(hold)
    d = action(dtap) if dtap else None
    dh = action(dhold) if dhold else None
    if d and dtap == tap:
        d = None  # double tap of a plain key just types it twice
    if t:
        k.main = t.label
        parts.append("Tap: " + fmt(t))
        if t.is_layer:
            k.kind = "layer"
        if t.desc in SHORTCUT_NAMES.values():
            k.hint = t.desc
    if h:
        if t:
            k.sub.append(("▾", h.label))
        else:
            k.main = "▾" + h.label
            k.kind = "layer" if h.is_layer else k.kind
        parts.append("Hold: " + fmt(h))
    if d:
        k.sub.append(("²", d.label))
        parts.append("Double-tap: " + fmt(d))
    if dh:
        k.sub.append(("²▾", dh.label))
        parts.append("Double-tap & hold: " + fmt(dh))
    if tap and tap.startswith("OSL(") and t:
        # Extra tap counts of one-shot-layer dances: dance_osl_taps() in keymap.c.
        if d:
            k.sub.append(("³", f"{d.label}+{t.label}"))
            parts.append(f"Triple-tap: {d.label}, then one-shot {t.label}")
        k.sub.append((f"{OSL_DANCE_LOCK_TAPS}×", "🔒"))
        parts.append(f"Tap {OSL_DANCE_LOCK_TAPS}×: Lock {t.label} (tap once to unlock)")
    k.desc = " · ".join(parts)
    if k.sub:
        k.hint = ""
    return k

def describe(code):
    if code == "_______":
        return Key(kind="trans", desc="Transparent: does whatever the Base key does")
    if code == "XXXXXXX":
        return Key(kind="none", desc="Nothing")
    if code in DANCES:
        return multi(*DANCES[code])
    if code in TAPHOLD:
        return multi(*TAPHOLD[code])
    m = re.fullmatch(r"(\w+_T)\((\w+)\)", code)
    if m and m.group(1) in MOD_T:
        mod = MOD_T[m.group(1)]
        k = Key(main=basic_label(m.group(2)), sub=[("▾", mod)])
        name = {"Hyper": "Hyper (⌃⌥⇧⌘)", "Meh": "Meh (⌃⌥⇧)"}.get(mod, f"{mod} {MOD_NAME.get(mod, '')}")
        k.desc = f"Tap: {k.main} · Hold: {name}"
        return k
    m = re.fullmatch(r"MT\((.+),\s*(\w+)\)", code)
    if m:
        mods = sorted({OSM_MOD[x.strip()] for x in m.group(1).split("|")}, key=MOD_ORDER.index)
        k = Key(main=basic_label(m.group(2)), sub=[("▾", "".join(mods))])
        k.desc = f"Tap: {k.main} · Hold: " + " + ".join(MOD_NAME[x] for x in mods)
        return k
    m = re.fullmatch(r"(OSL|TT|MO|TO|TG)\((_\w+)\)", code)
    if m:
        f, L = m.groups()
        s, full = LAYERS[L].short, LAYERS[L].full
        if f == "OSL":
            return Key(main=s, hint="one-shot", kind="layer",
                       desc=f"One-shot {full}: next key only (tap {ONESHOT_TAP_TOGGLE}× to lock)")
        if f == "TT":
            return Key(main=s, hint=f"{TAPPING_TOGGLE}× lock", kind="layer",
                       desc=f"Hold for {full}; tap {TAPPING_TOGGLE}× to toggle it on")
        if f == "MO":
            return Key(main="▾" + s, kind="layer", desc=f"{full} layer while held")
        if f == "TO":
            return Key(main="→" + s, kind="layer", desc=f"Switch to {full}")
        return Key(main="⇄" + s, kind="layer", desc=f"Toggle {full}")
    m = re.fullmatch(r"OSM\((\w+)\)", code)
    if m:
        mod = OSM_MOD[m.group(1)]
        return Key(main=mod, hint="one-shot",
                   desc=f"One-shot {MOD_NAME[mod]}: applies to the next key")
    if code == "QK_BOOT":
        return Key(main="BOOT", kind="warn", hint="bootloader", desc=BASIC_DESC[code])
    if code == "QK_LLCK":
        return Key(main="🔒", hint="lock", kind="layer", desc=BASIC_DESC[code])
    if code == "LYR_TMO":
        return Key(main="⏱", hint="on/off", kind="status", desc=BASIC_DESC[code])
    if code == "LED_TOG":
        return Key(main="💡", hint="on/off", desc=BASIC_DESC[code])
    if code == "STKY_SFT":
        return Key(main="⇧", hint="sticky", desc=BASIC_DESC[code])
    lab, desc = chord_label(code)
    k = Key(main=lab, desc=desc or lab)
    if desc in SHORTCUT_NAMES.values() or code.startswith("SEL"):
        k.hint = {"SELWORD": "word", "SELWBAK": "word ←", "SELLINE": "line ↓",
                  "SELLUP": "line ↑"}.get(code, desc)
        if code.startswith("SEL"):
            k.main = "Sel"
    return k

# ---------------------------------------------------------------- colors

def led_rgb(hsv):
    h, s, v = hsv
    r, g, b = colorsys.hsv_to_rgb(h / 255, s / 255, v / 255)
    return "#%02x%02x%02x" % (round(r * 255), round(g * 255), round(b * 255))

def led_name(hsv):
    h, s, v = hsv
    deg = h / 255 * 360
    names = [(15, "red", "🟥"), (40, "orange", "🟧"), (68, "yellow", "🟨"), (90, "lime", "🟩"),
             (150, "green", "🟩"), (172, "mint", "🟩"), (200, "teal", "🟦"), (240, "blue", "🟦"),
             (282, "purple", "🟪"), (318, "magenta", "🟪"), (345, "pink", "🟥"), (361, "red", "🟥")]
    name, emoji = next((n, e) for lim, n, e in names if deg < lim)
    if s < 120:
        name = "pale " + name
        emoji = "⬜" if s < 70 else emoji
    if v < 150:
        name = "dim " + name
    return name, emoji

# ---------------------------------------------------------------- per-layer text

@dataclass
class Layer:
    short: str        # tab / chip label
    full: str         # heading
    how: str          # one-line "how to get here" for the Overview
    reach: str        # "Get here" text on the Layers sheet
    notes: list       # bullet notes on the Layers sheet

def anchor(L):
    """HTML id / Markdown link target for a layer: _FUNCTION_KEYS -> function-keys."""
    return L.strip("_").lower().replace("_", "-")

# Everything hand-written about each layer. Order doesn't matter: the sheets
# follow the keymap's order. Light markup: `code`, **bold**, [[_LAYER]] link.
LAYERS = {
    "_DVORAK": Layer(
        short="Base", full="Dvorak (base)",
        how="Default layer",
        reach="Default layer. Most other layers have a **→Base** key (often bottom-left) to come back.",
        notes=[
            "Home row mods: `A O E U I` = ⇧ ⌃ ⌥ ⌘ Hyper, `D H T N S` = Meh ⌘ ⌥ ⌃ ⇧. Quick same-hand rolls type letters; see **Notes**.",
            f"Space ({W_SPACE}): hold = [[_SHIFT]] layer, double-tap & hold = [[_SHORTCUTS]].",
            f"Enter ({W_ENTER_L}): double-tap = →Media, double-tap & hold = [[_SHORTCUTS]].",
            f"Num key ({W_NUM_R}): hold = [[_NUMPAD]], double-tap = →Arrows, double-tap & hold = [[_FUNCTION_KEYS]]. The other Num key ({W_NUM_L}) holds the same two layers.",
            f"One-shot [[_FUNCTION_KEYS]] on the {where('_DVORAK', 'OSL(_FUNCTION_KEYS)')}, one-shot [[_SYMBOLS]] on the {where('_DVORAK', 'OSL(_SYMBOLS)', half='L')}.",
            f"Enter ({W_ENTER_R}): hold = [[_SHIFT]] layer.",
            f"One-shot Shift ({W_OSSFT}): tap = one-shot [[_SHIFT]] for the next key, hold = [[_SHIFT]] layer, double-tap = Space, triple-tap = Space then one-shot Shift (for `. The`), tap **{OSL_DANCE_LOCK_TAPS}×** = lock [[_SHIFT]] like Caps Lock (tap once to unlock).",
            f"Hold for [[_ARROWS]]: `/` ({W_SLASH}) or the Arrows key ({W_ARROWS}).",
            "Clipboard key: tap Copy, hold Cut, double-tap Paste, double-tap & hold Undo.",
            "Save key: tap Save, hold ⌘H, double-tap Undo, double-tap & hold Redo.",
            "This is the only layer where most combos work — see the Combos sheet.",
        ]),
    "_SHIFT": Layer(
        short="Shift", full="Shift",
        how=f"Hold Space or right inner thumb; tap right middle thumb ({OSL_DANCE_LOCK_TAPS}× locks)",
        reach=f"Hold Space ({W_SPACE}) or Enter ({W_ENTER_R}), or tap the one-shot **Shift** key ({W_OSSFT}).",
        notes=[
            "Letters come out capitalised; home row still holds mods (tap = capital, hold = mod).",
            "Top row gives `\" < >` and `\\`; `;` becomes `:`.",
            "Far left: ⇧Tab, Del, one-shot Fn; **▾Arrows** (tap sticky ⇧ there to select).",
        ]),
    "_LEFT_HAND": Layer(
        short="Left", full="Left Hand",
        how="Tap top-left key",
        reach=f"Tap **→Left Hand** ({where('_DVORAK', 'TO(_LEFT_HAND)')}) on Base or Media.",
        notes=[
            "One-handed typing: **tap** a left key for its usual letter, **hold** it for the mirrored right-hand letter (hold `A` → `S`, `E` → `T`, `P` → `G`, …).",
            "Double-tap & hold on the home row gives the mods; `K` 2×▾ = Tab, `X` 2×▾ = Esc.",
            "Right hand: arrows, Home/End and one-shot mods for the mouse hand.",
            "Leave with the bottom-left key: tap → Base, hold → Media.",
        ]),
    "_QWERTY": Layer(
        short="Qwerty", full="QWERTY",
        how="Media → →Qwerty",
        reach=f"Tap **→Qwerty** on Media ({where('_MEDIA', 'TO(_QWERTY)')}).",
        notes=[
            "Left home row mods need a **double-tap & hold** (single hold does nothing) so QWERTY typing stays safe; right home row mods are normal holds.",
            "Bottom row: one-shot ⌥ ⌘ on the left and ⌘ ⌥ on the right, same spots as [[_GAMING_QWERTY]].",
            f"{where('_QWERTY', 'TD_ARROWS').capitalize()}: hold = [[_ARROWS]] (as on [[_GAMING_QWERTY]]).",
            "Leave with the bottom-left key: tap → Base, hold → Media.",
        ]),
    "_GAMING_QWERTY": Layer(
        short="Game", full="Gaming QWERTY",
        how="Media → →Game",
        reach=f"Tap **→Game** on Media ({where('_MEDIA', 'TO(_GAMING_QWERTY)')}).",
        notes=[
            "No home row mods, no combos — every key is instant.",
            f"{where('_GAMING_QWERTY', 'TD_ENT_NUM').capitalize()}: tap Enter, double-tap & hold = [[_NUMPAD]].",
            f"{where('_GAMING_QWERTY', 'TD_ARROWS').capitalize()}: hold = [[_ARROWS]].",
            "⇧ at both ends of the Z row (the right one is Left Shift too). Bottom row: one-shot ⌥ ⌘ on the left and ⌘ ⌥ on the right.",
            "Leave with the bottom-left key: tap → Base, hold → Media.",
        ]),
    "_MEDIA": Layer(
        short="Media", full="Media",
        how=f"Hold bottom-left ({TAPPING_TOGGLE}× lock)",
        reach=f"Hold the bottom-left key on Base (tap it {TAPPING_TOGGLE}× to lock), double-tap Enter ({W_ENTER_L}), or hold the **→Base** key on most layers.",
        notes=[
            "Leave with the bottom-left Media key (it unlocks Media and drops you back on Base), or wait out the idle timeout.",
            "Left column switches layouts: Left Hand, Qwerty, Gaming.",
            "**BOOT** (top-right) puts the board in flashing mode — it will stop typing until reflashed or unplugged.",
            "LED+/LED− change backlight brightness; 💡 turns all LEDs off and back on.",
            f"**⏱** ({where('_MEDIA', 'LYR_TMO')}) turns layer idle timeouts on/off; see **Notes**.",
        ]),
    "_NUMPAD": Layer(
        short="Num", full="Numpad",
        how="Hold a Num key · W+Z",
        reach=f"Hold a Num key ({W_NUM_L} / {W_NUM_R}). Combo `W`+`Z` or `;`+`J` = one-shot. Press 🔒 to keep it on.",
        notes=[
            "Same digits on both hands: 7 8 9 / 4 5 6 / 1 2 3 / 0.",
            "Hold a digit for its operator: hold 4 5 6 for `/ - *` (left) or `* - /` (right), hold 8 / 0 / 1 for `.`, 2 for `+`.",
            "Hold 7/9 for brackets: left `(` `)` (double-tap & hold `[` `]`), right `[` `]`.",
            "Home-row digits 0 4 5 6 give mods on double-tap & hold; double-tap 0 = `_`.",
            "`#` key: hold Esc, double-tap & hold → Base.",
            "Combo: 8 + 9 (either hand) = one-shot Brackets.",
        ]),
    "_ARROWS": Layer(
        short="Arrows", full="Arrows",
        how="Hold / (row 4) or far-right row 3 · G+L",
        reach=f"Hold `/` ({W_SLASH}) or the Arrows key ({W_ARROWS}). To make it stick: combo Home+End on Arrows (either hand), `G`+`L` or `P`+`'` on Base, or double-tap the Num key ({W_NUM_R}).",
        notes=[
            "Built for one hand: every hand has the arrows (ring/middle/index), its own mods on the thumb and pinky, and the select keys around the arrows.",
            "Thumbs: ⌥ (word jumps) on the middle, Space / Enter with ⌘ on hold (line and document jumps) on the inner. ⌥ is on pinky home too. **Sticky ⇧** is on row 4 under the ring finger.",
            "**Sticky ⇧**: tap to keep Shift down so everything selects (arrows, ⌥/⌘ jumps, Home/End, clicks); tap again to stop. It turns off by itself when Arrows turns off. While it's on, the arrows light mint.",
            "Select keys: under ← and → select word backward / forward; inner column selects line up (top) / down (home). Press again to extend.",
            "Home/End: tap Home/End, hold ⌥←/⌥→, double-tap ⌘←/⌘→. PgUp/PgDn on the pinky, above and below ⌥.",
            "**Home+End** together (same hand) locks Arrows on, even mid-hold; press them again to unlock. The bottom-left corner key (tap → Base) also leaves. Inner row 4 is plain ⌘; next to it, toward the thumbs: Enter / hold ⌥ (left) and Space / hold ⌥ (right).",
        ]),
    "_SYMBOLS": Layer(
        short="Sym", full="Symbols",
        how="One-shot Sym key · G+C / G+R",
        reach=f"One-shot key ({where('_DVORAK', 'OSL(_SYMBOLS)', half='L')} / {where('_DVORAK', 'OSL(_SYMBOLS)', half='R')}). Combo `G`+`C`, `G`+`R` or `P`+`.`.",
        notes=[
            f"One-shot: it turns off after the next key. Tap the one-shot key {ONESHOT_TAP_TOGGLE}× to lock it.",
            "Inner keys: `?` hold Tab, `/` hold Esc (double-tap `\\`), `\\` hold Esc, `#` hold Tab.",
            "Thumbs: Enter keys (hold ⇧Enter, double-tap ⌘Enter) and Space (hold Tab).",
        ]),
    "_BRACKETS": Layer(
        short="Brkt", full="Brackets",
        how="One-shot Brkt key · R→C",
        reach=f"One-shot key ({where('_DVORAK', 'OSL(_BRACKETS)', half='L')} / {where('_DVORAK', 'OSL(_BRACKETS)', half='R')}). Combo `R` then `C`, or `,` then `.` (in that order), or 8+9 on Numpad.",
        notes=[
            "Pairs read left→right: `< >`, `( )`, `{ }`, `[ ]`.",
            "Hold `{ }` for `< >`; on the right, hold `( )` for `{ }`.",
            "Inner keys: `+`, `-`, `#` (hold Esc).",
        ]),
    "_FUNCTION_KEYS": Layer(
        short="Fn", full="Function Keys",
        how="2×▾ a Num key · ;+P",
        reach=f"Double-tap & hold a Num key ({W_NUM_L} / {W_NUM_R}). One-shot key on Base ({where('_DVORAK', 'OSL(_FUNCTION_KEYS)')}) or Shift ({where('_SHIFT', 'OSL(_FUNCTION_KEYS)')}). Combo `;`+`P`.",
        notes=[
            "Left: F1–F12 (home row holds mods); right: F13–F24.",
            "F6 key: hold ⌘, double-tap & hold ⌘F6. F12 (inner): hold Esc.",
            "Left thumbs: ⌥, and a key that is ⇧ on hold / ⌃ on double-tap & hold.",
        ]),
    "_SHORTCUTS": Layer(
        short="Shortcut", full="Shortcuts",
        how="2×▾ Enter (above left thumbs) or Space",
        reach=f"Double-tap & hold Enter ({W_ENTER_L}) or Space ({W_SPACE}).",
        notes=[
            "macOS shortcuts. New tab key: hold to reopen a closed tab. Undo key: hold to redo.",
        ]),
}

# "How to read a key" legend, shared by both formats: (HTML mark, Markdown mark,
# meaning). None leaves the entry out of that format.
KEY_LEGEND = [
    ("A", "**A**", "tap (the big / bold label)"),
    ("▾", "▾X", "hold"),
    ("²", "²X", "double-tap"),
    ("²▾", "²▾X", "double-tap, then hold"),
    ("³", "³X", "triple-tap"),
    (f"{OSL_DANCE_LOCK_TAPS}×🔒", f"{OSL_DANCE_LOCK_TAPS}×🔒", f"tap {OSL_DANCE_LOCK_TAPS}× to lock that layer (tap once to unlock)"),
    ("→X", "→Layer", "switch to that layer (stays)"),
    ("▾X", "▾Layer", "that layer while held"),
    ("one-shot", "<sub>one-shot</sub>", "applies to the next key only"),
    ("▽", "▽", "transparent: same as the Base key"),
    (None, "·", "does nothing"),
    ("🔒", "🔒", "Layer Lock"),
    ("⌃⌥⇧⌘", "⌃ ⌥ ⇧ ⌘", "Ctrl Opt Shift Cmd"),
    ("●", None, "LED colour of that key"),
]

# Quick-reference notes under "How to read a key", most important first. Keep
# each to a line or two; longer explanations go in NOTES (the Notes sheet).
GLOBAL_NOTES = [
    ("Tap vs hold", f"A hold is longer than **{TAPPING_TERM} ms** ({TAPPING_TERM_ENTER_SPACE} ms on the Space/Enter thumb keys, so those must be held or double-tapped a bit quicker)."),
    ("Home row mods", f"Quick same-hand rolls type letters; hold the mod past **{TAPPING_TERM} ms** first and it works with either hand. Holding a mod and tapping an other-hand key counts as the mod even if quick. Details in **Notes**."),
    ("One-shot keys", f"One-shot layers and mods affect only the next key and time out after **{secs(ONESHOT_TIMEOUT)}**. Tap **{ONESHOT_TAP_TOGGLE}×** to lock (once more to unlock). Details in **Notes**."),
    ("Layer Lock 🔒", "Press while a held layer is on to keep it on after you let go. Press again to unlock."),
    ("Layer timeouts", f"Layers you switch to, toggle or lock turn off when no key is pressed for a while ({fmt_timeouts()}). Details in **Notes**."),
    ("Sticky home row mods", f"Hold a home-row mod alone, let go, and it applies to the next key: hold `U`, release, tap `H` → ⌘H. Details in **Notes**."),
    ("Hyper / Meh", "Hyper = ⌃⌥⇧⌘, Meh = ⌃⌥⇧. Handy for global app shortcuts."),
    ("Tap dances", "Tapping a tap-dance key 3+ times quickly repeats its tap key (e.g. `///`). They decide tap vs hold differently from home row mods; see **Notes**."),
    ("Media key", f"The bottom-left Media key is momentary on hold; tap it **{TAPPING_TOGGLE}×** to toggle Media on."),
    ("LEDs", f"Lit layers show per-key colours on both halves; Base and Shift run the normal RGB effect. LEDs time out after **{secs(RGB_MATRIX_TIMEOUT)}** idle. **💡** (Media layer, {where('_MEDIA', 'LED_TOG')}) turns all LEDs off or on; it's remembered after unplugging."),
]

# Longer explanations for the Notes sheet, most important first. Each note is
# (title, blocks); a block is a paragraph (str) or a bullet list (list of str).
# Same inline markup as GLOBAL_NOTES.
NOTES = [
    ("Home row mods: letter or mod?", [
        "When you press a home-row key it starts out *undecided*. The first of these to happen decides whether it types its letter or acts as its mod, and it stays that way until you let go:",
        [
            f"**Typing fast (Flow Tap)**: pressed within **{FLOW_TAP_TERM} ms** of the previous typing key (letters, Space, `. , ; /`), it's the letter straight away and can't become a mod. This is skipped while ⌘, ⌃ or ⌥ is already held, so you can chain shortcuts.",
            f"**Released quickly on its own**: let go within **{TAPPING_TERM} ms** with nothing else pressed → the letter.",
            f"**Held long enough**: still down after **{TAPPING_TERM} ms** → the mod. From then on it works with *any* key, on either hand.",
            "**Another key on the same hand (Chordal Hold)**: the home-row key becomes its letter at once, then the other key types. This is what keeps rolls like `ue` or `th` from turning into shortcuts.",
            "**Another key on the other hand, released first (Permissive Hold)**: you tapped that key while still holding the home-row key → the mod, even if it was quick. `U` down, tap `C`, `U` up → ⌘C.",
            "**Another key on the other hand, home-row key released first**: an ordinary cross-hand roll → both letters.",
        ],
        "Thumb keys, and the two row-4 keys next to the thumbs, count as either hand, so they act like the other hand: holding a home-row mod and tapping a thumb key gives the mod.",
    ]),
    ("Same-hand shortcuts", [
        f"Chordal Hold only steps in while the key is undecided, i.e. during the first **{TAPPING_TERM} ms**. A deliberate hold still works with one hand:",
        [
            "**Pause first**: hold the mod, wait about a quarter of a second, then press the key. `U` held, pause, `A` → ⌘A.",
            f"**Sticky**: hold the mod on its own for {TAPPING_TERM} ms to {secs(HRM_STICKY_MAX_MS)}, let go, then tap the key. `U`, release, `A` → ⌘A.",
            "**Other hand**: use the mirrored mod on the other half (⌘ is `U` on the left, `H` on the right) and press the key normally.",
        ],
    ]),
    ("When it gets it wrong", [
        [
            f"**Got a letter, wanted a mod**: you pressed the next key too soon on the same hand, or pressed the mod within {FLOW_TAP_TERM} ms of typing. Pause a moment before the mod and after it.",
            f"**Got a mod, wanted a letter**: you rested on a home-row key past {TAPPING_TERM} ms mid-word (slow roll), then pressed the next key. Let go of the previous key sooner.",
        ],
    ]),
    ("One-shot keys", [
        [
            f"One-shot layers and mods affect only the next key. Unused ones time out after **{secs(ONESHOT_TIMEOUT)}**.",
            f"Tap **{ONESHOT_TAP_TOGGLE}×** to lock one on; tap once more to unlock. A locked one-shot layer then times out like any locked layer (see Layer timeouts), except Shift.",
            f"The right middle thumb Shift key is the exception: it locks on **{OSL_DANCE_LOCK_TAPS}×**, because 3× there means Space then one-shot Shift.",
        ],
    ]),
    ("Layer timeouts", [
        [
            f"A layer you switch to, toggle on or lock (Layer Lock, or a one-shot tapped {ONESHOT_TAP_TOGGLE}×) turns off when no key is pressed for a while ({fmt_timeouts()}).",
            "Holds and single one-shot taps work as normal; the timeout only affects layers that stay on.",
            "Base, Shift, Left Hand, Qwerty and Gaming never time out.",
            f"**⏱ on/off** (Media layer, {where('_MEDIA', 'LYR_TMO')}) turns timeouts off for every layer but Media. Its LED shows green for on, red for off.",
        ],
    ]),
    ("Sticky home row mods", [
        f"Hold a home-row mod on its own for longer than **{TAPPING_TERM} ms** but under **{secs(HRM_STICKY_MAX_MS)}**, let go, and it becomes a one-shot mod for the next key: hold `U`, release, tap `H` → ⌘H.",
        [
            "Pressing another key while holding works as a normal mod and arms nothing.",
            "Only mod-taps whose tap is a letter arm: the Dvorak home row (incl. Hyper/Meh on `I`/`D`) and the right-hand QWERTY mods. Thumb mod-taps, the left-hand QWERTY tap dances and the Shift layer's home row don't.",
            f"Holds over {secs(HRM_STICKY_MAX_MS)} don't arm, so ⌘-click with the mouse doesn't leave a stray one-shot ⌘ behind.",
            f"An armed mod times out after **{secs(ONESHOT_TIMEOUT)}** like other one-shots.",
        ],
    ]),
    ("Tap-dance keys", [
        "Some keys with hold or double-tap actions are *tap dances* (custom code) rather than QMK mod-taps, and they decide tap vs hold more simply:",
        [
            "**Any** other key pressed before the hold kicks in, on either hand, makes it a tap. Chordal Hold, Permissive Hold and Flow Tap don't apply: to use the hold, wait until it's held, then press the next key.",
            f"The hold kicks in after **{TAPPING_TERM} ms** (**{TAPPING_TERM_ENTER_SPACE} ms** on the Space/Enter thumb keys).",
            "The tap is only sent once the double-tap window has passed or another key interrupts, so these keys type a touch later than plain keys.",
            "Sticky home row mods don't apply to them.",
        ],
        f"Where you'll meet them: Space and Enter around the thumbs, the left-hand QWERTY home row (mods on double-tap & hold), most Numpad digits, Home/End on Arrows, and F6. The right inner thumb (Enter, hold Shift layer) is a real layer-tap instead, so a quick hold + letter there still gives a capital, whereas on the left Space thumb it types a space and then the letter.",
    ]),
    ("Hold-for-Esc/Tab keys", [
        "Permissive Hold also applies to the letter keys that hold Esc/Tab: holding `Q` and tapping a right-hand key sends Esc + key, not `q` + key.",
    ]),
]

# Per combo: the layer it works on (half = which side to read keys from when
# they're on both halves), an optional short note, and an optional hand label
# that overrides the one worked out from the key positions.
COMBO_INFO = {
    "COMBO_GUI_SLASH": dict(layer="_DVORAK"),
    "COMBO_GUI_SLASH_R": dict(layer="_DVORAK"),
    "COMBO_CAPS_WORD": dict(layer="_DVORAK"),
    "COMBO_BRACKETS": dict(layer="_DVORAK"),
    "COMBO_BRACKETS_L": dict(layer="_DVORAK"),
    "COMBO_SYMBOLS": dict(layer="_DVORAK", note="skips over C"),
    "COMBO_SYMBOLS_GC": dict(layer="_DVORAK"),
    "COMBO_SYMBOLS_L": dict(layer="_DVORAK"),
    "COMBO_FUNCTION_KEYS": dict(layer="_DVORAK"),
    "COMBO_ARROWS": dict(layer="_DVORAK"),
    "COMBO_ARROWS_L": dict(layer="_DVORAK"),
    "COMBO_ARROWS_LOCK": dict(layer="_ARROWS", half="R", hand="either hand"),
    "COMBO_NUMPAD": dict(layer="_DVORAK"),
    "COMBO_NUMPAD_L": dict(layer="_DVORAK", note="skips over Q"),
    "COMBO_NUM_BRACKETS": dict(layer="_NUMPAD", half="R"),
    "COMBO_NUM_BRACKETS_L": dict(layer="_NUMPAD", half="L"),
    "COMBO_DEL_WORD_BACK": dict(layer="_DVORAK", note="previous word ←"),
    "COMBO_DEL_WORD_FWD": dict(layer="_DVORAK", note="next word →"),
    "COMBO_DELETE": dict(layer="_DVORAK"),
}
# How the Combos sheet is laid out: groups of cards, one card per action,
# listing every combo that does it. Every combo must appear exactly once.
COMBO_GROUPS = [
    ("Layers", "One-shot: the layer applies to the next key only. Toggle: stays on until you turn it off.", [
        dict(what="Symbols", kind="one-shot", desc="One-shot [[_SYMBOLS]] layer.",
             combos=["COMBO_SYMBOLS_L", "COMBO_SYMBOLS_GC", "COMBO_SYMBOLS"]),
        dict(what="Brackets", kind="one-shot", desc="One-shot [[_BRACKETS]] layer. Order matters: outer key first (ring → middle finger).",
             combos=["COMBO_BRACKETS_L", "COMBO_BRACKETS"]),
        dict(what="Arrows", kind="toggle", desc="Toggles [[_ARROWS]] on until you turn it off.",
             combos=["COMBO_ARROWS_L", "COMBO_ARROWS"]),
        dict(what="Numpad", kind="one-shot", desc="One-shot [[_NUMPAD]] layer.",
             combos=["COMBO_NUMPAD_L", "COMBO_NUMPAD"]),
        dict(what="Function keys", kind="one-shot", desc="One-shot [[_FUNCTION_KEYS]] layer.",
             combos=["COMBO_FUNCTION_KEYS"]),
    ]),
    ("Editing", "", [
        dict(what="Delete word", desc="Left hand deletes the previous word, right hand the next one (⌥ on macOS, Ctrl elsewhere). Hold to repeat.",
             combos=["COMBO_DEL_WORD_BACK", "COMBO_DEL_WORD_FWD"]),
        dict(what="Delete", desc="Forward Delete (⌦). Hold to repeat.", combos=["COMBO_DELETE"]),
        dict(what="Caps Word", desc="Types CAPITALS until the next space or non-word key. Tapping `-` types `_` while it's on, so SNAKE_CASE_NAMES need no hold.",
             combos=["COMBO_CAPS_WORD"]),
    ]),
    ("Shortcuts", "", [
        dict(what="⌘/", desc="Cmd+/ (toggle comment in most editors).",
             combos=["COMBO_GUI_SLASH", "COMBO_GUI_SLASH_R"]),
    ]),
    ("On other layers", "These only work while their layer is on.", [
        dict(what="Arrows lock", desc="Home+End: locks [[_ARROWS]] on (even while holding it), or unlocks it.",
             combos=["COMBO_ARROWS_LOCK"]),
        dict(what="Brackets", kind="one-shot", desc="One-shot [[_BRACKETS]] from the numpad: 8 + 9 on either hand (one 8 and the other side's 9 also works).",
             combos=["COMBO_NUM_BRACKETS_L", "COMBO_NUM_BRACKETS"]),
    ]),
]
_grouped = [n for _, _, cards in COMBO_GROUPS for c in cards for n in c["combos"]]
assert sorted(_grouped) == sorted(n for n, _, _ in COMBOS), "COMBO_GROUPS must list every combo once"
for _, _, cards in COMBO_GROUPS:
    for c in cards:
        assert len({COMBO_INFO[n]["layer"] for n in c["combos"]}) == 1, f"{c['what']}: combos on different layers"
COMBO_RULES = [
    f"Press the keys together: all within **{COMBO_TERM} ms** of the first one.",
    f"Base-layer combos only fire after a short pause (**{COMBO_IDLE_MS} ms**) since your last key, so rolls like *cr* in “create” stay letters. Pause a beat, then chord.",
    "Combos fire in any order, except those written “X then Y”.",
    "Each combo only works on its own layer (Base unless listed), never on Qwerty or Gaming.",
]

# ---------------------------------------------------------------- build key grid

def layer_keys(layer):
    base = [describe(c) for c in LAYOUTS["_DVORAK"]]
    out = []
    for i, code in enumerate(LAYOUTS[layer]):
        k = describe(code)
        # Lock combos on this layer (e.g. Home+End on Arrows): mark each key
        # with its partner and 🔒, like the tap-to-lock keys.
        for name, keys, act in COMBOS:
            if code in keys and act.startswith("TG(") and COMBO_INFO.get(name, {}).get("layer") == layer:
                partners = "+".join(describe(p).main for p in keys if p != code)
                k.sub.append((f"+{partners}", "🔒"))
                k.hint = ""
                k.desc += f" · with {partners}: lock / unlock this layer"
        if k.kind == "trans":
            b = base[i]
            k.main = b.main
            k.desc = "▽ Same as Base" + (f" — {b.desc}" if b.kind != "none" else " (nothing)")
            if b.kind == "none":
                k.kind = "none"
        half, r, c = SLOTS[i]
        led = LEDS.get(layer, [None] * 68)[led_index(half, r, c)]
        out.append((SLOTS[i], k, None if not led or led == (0, 0, 0) else led))
    return out

ORDER = list(LAYOUTS)
missing, extra = set(ORDER) - set(LAYERS), set(LAYERS) - set(ORDER)
if missing or extra:
    sys.exit(f"gen_cheatsheet: LAYERS out of sync with keymap.c (missing {sorted(missing)}, unknown {sorted(extra)})")

# ---------------------------------------------------------------- markdown

def md_inline(s):
    s = re.sub(r"\[\[(_\w+)\]\]", lambda m: f"[{LAYERS[m.group(1)].full}](#{anchor(m.group(1))})", s)
    return s

def md_esc(s):
    out = ""
    for ch in s:
        out += {"\\": "\\\\", "|": "\\|", "*": "\\*", "_": "\\_", "`": "&#96;", "<": "&lt;",
                ">": "&gt;", "[": "\\[", "]": "\\]", "~": "\\~"}.get(ch, ch)
    return out

def md_cell(k):
    if k.kind == "none":
        return "·" if not k.main else f"▽{md_esc(k.main)}"
    if k.kind == "trans":
        return f"▽ {md_esc(k.main)}" if k.main else "▽"
    main = md_esc(k.main)
    lines = [f"**{main}**" if main else ""]
    lines += [md_esc(m + t) for m, t in k.sub]
    if k.hint:
        lines.append(f"<sub>{md_esc(k.hint)}</sub>")
    if k.kind == "warn":
        lines[0] = "⚠️ " + lines[0]
    return "<br>".join(x for x in lines if x)

def md_board(layer):
    keys = layer_keys(layer)
    grid = {}
    for (half, r, c), k, led in keys:
        grid[(half, r, c)] = k
    # columns: L0..L5, Linner, gap, Rinner, R0..R5
    def row_cells(r):
        cells = []
        if r < 3:
            cells += [md_cell(grid[("L", r, c)]) for c in range(6)] + [""]
            cells += ["", ""] + [md_cell(grid[("R", r, c)]) for c in range(6)]
        elif r == 3:
            cells += [md_cell(grid[("L", 3, c)]) for c in range(7)]
            cells += [""] + [md_cell(grid[("R", 3, c)]) for c in range(7)]
        else:
            cells += ["", "", "", ""] + [md_cell(grid[("L", 4, c)]) for c in range(3)]
            cells += [""] + [md_cell(grid[("R", 4, c)]) for c in range(3)] + ["", "", "", ""]
        return cells
    head = ["", "pinky", "ring", "mid", "index", "", "", " ", "", "", "index", "mid", "ring", "pinky", ""]
    rows = ["| " + " | ".join(head) + " |", "|" + "|".join([":-:"] * 15) + "|"]
    for r in range(5):
        cells = row_cells(r)
        rows.append("| " + " | ".join(cells) + " |")
    return "\n".join(rows)

def md_leds(layer):
    if layer not in LEDS:
        return "_LEDs: normal RGB effect (no per-key colours)._"
    groups = {}
    for (slot, k, led) in layer_keys(layer):
        if led:
            groups.setdefault(led, []).append(k.main or "▽")
    lines = []
    for led, labels in groups.items():
        name, emoji = led_name(led)
        labs = " ".join(f"`{l}`" if "`" not in l else f"`` {l} ``" for l in labels)
        lines.append(f"- {emoji} **{name}** `{led_rgb(led)}` — {labs}")
    return "**LEDs**\n\n" + "\n".join(lines)

def build_md():
    out = ["# Iris CE — Programmer Dvorak HRM cheat sheet", "",
           "Generated from `keymap.c`. Sheets: **[Overview](#overview)**, **[Layers](#layers)**, **[Combos](#combos)** and **[Notes](#notes)**.", "",
           "## How to read a key", "",
           "| Mark | Meaning |", "|---|---|",
           *(f"| {m} | {x} |" for _, m, x in KEY_LEGEND if m), "",
           "Thumb row: left keys are outer → inner, right keys are inner → outer. The extra row-4 key next to the thumbs sits in the empty middle columns.", "",
           "## General notes", ""]
    for i, (title, text) in enumerate(GLOBAL_NOTES, 1):
        out.append(f"{i}. **{title}** — {md_inline(text)}")
    out += ["", "## Layer map", "", "| Layer | LEDs | How to get there |", "|---|---|---|"]
    for L in ORDER:
        if L in LEDS:
            top = layer_accent(L)
            colour = f"{led_name(top)[1]} {led_name(top)[0]}"
        else:
            colour = "RGB effect"
        out.append(f"| [{LAYERS[L].full}](#{anchor(L)}) | {colour} | {md_inline(LAYERS[L].reach)} |")
    out += ["", "---", "", "# Overview", "",
            "Tap labels only (▾ = hold-only key, ▽ = same as Base, · = nothing). Full details in [Layers](#layers).", ""]
    for n, L in enumerate(ORDER):
        out += [f"**{n}. [{LAYERS[L].full}](#{anchor(L)})** — {md_esc(LAYERS[L].how)}", "", "```"]
        out += md_compact(L)
        out += ["```", ""]
    out += ["---", "", "# Layers", ""]
    for n, L in enumerate(ORDER):
        info = LAYERS[L]
        out += [f'<a id="{anchor(L)}"></a>', "", f"## {n}. {LAYERS[L].full}", "",
                f"**Get here:** {md_inline(info.reach)}", "", md_board(L), "", md_leds(L), "", "**Notes**", ""]
        out += [f"- {md_inline(x)}" for x in info.notes]
        out += ["", "[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)", "", "---", ""]
    out += ["# Combos", "", "Press the keys of a combo at the same time.", ""]
    out += [f"- {md_inline(x)}" for x in COMBO_RULES]
    for title, intro, cards in COMBO_GROUPS:
        out += ["", f"## {title}", ""] + ([md_inline(intro), ""] if intro else [])
        out += ["| Does | Left hand | Right hand | Notes |", "|---|---|---|---|"]
        for card in cards:
            cols = {"left": [], "right": []}
            for name in card["combos"]:
                labs, sep, hand, note = combo_variant(name)
                txt = sep.join(f"`{l}`" for l in labs) + (f" ({md_esc(note)})" if note else "")
                if hand == "both hands":    # one key on each hand: say so on the right
                    cols["left"].append(txt)
                    cols["right"].append("*(one key on each hand)*")
                elif hand == "either hand":  # same combo on both halves
                    cols["left"].append(txt)
                    cols["right"].append(txt)
                else:
                    cols[hand].append(txt)
            layer = COMBO_INFO[card["combos"][0]]["layer"]
            where_ = "" if layer == "_DVORAK" else f" *{LAYERS[layer].short} layer.*"
            out.append(f"| **{md_esc(combo_card_title(card))}** | {'<br>'.join(cols['left']) or '—'} | "
                       f"{'<br>'.join(cols['right']) or '—'} | {md_inline(card['desc'])}{where_} |")
    out += ["", "### Where they sit", "", "Base layer, combo keys marked with the combo's letter:", "", "```"]
    out += combo_ascii()
    out += ["```", "", "---", "", "# Notes", ""]
    for title, blocks in NOTES:
        out += [f"## {title}", ""]
        for b in blocks:
            out += [f"- {md_inline(x)}" for x in b] if isinstance(b, list) else [md_inline(b)]
            out.append("")
    return "\n".join(out) + "\n"

def combo_slots(layer, keys, half=None):
    """Slot of each combo key; half picks a side when a key is on both."""
    return [slot_of(layer, kc, half=half) for kc in keys]

def combo_variant(name):
    """(key labels joined for display, hand, note) for one combo."""
    keys = next(k for n, k, _ in COMBOS if n == name)
    ci = COMBO_INFO[name]
    labs, _ = combo_key_labels(ci["layer"], keys, ci.get("half"))
    sides = {SLOTS[i][0] for i in combo_slots(ci["layer"], keys, ci.get("half"))}
    hand = ci.get("hand") or ("both hands" if len(sides) > 1 else {"L": "left", "R": "right"}[sides.pop()])
    return labs, " then " if name in ORDERED_COMBOS else " + ", hand, ci.get("note", "")

def combo_card_title(card):
    return card["what"] + (f" ({card['kind']})" if card.get("kind") else "")

def combo_key_labels(layer, keys, half=None):
    labs, where = [], []
    for i in combo_slots(layer, keys, half):
        k = describe(LAYOUTS[layer][i])
        labs.append(k.main)
        side, row, col = slot_parts(i)
        where.append(f"{side[0].upper()} " + {"thumb": f"{col} thumb", "above": "above thumbs"}.get(row, f"{row} {col}"))
    return labs, ", ".join(where)

def md_compact(layer):
    keys = {slot: k for slot, k, led in layer_keys(layer)}
    def lab(slot):
        k = keys[slot]
        if k.kind == "none":
            return "·"
        if k.kind == "trans":
            return "▽"
        return (k.main or "·")[:5]
    W = 6
    lines = []
    for r in range(4):
        left = [lab(("L", r, c)) for c in range(6)]
        right = [lab(("R", r, c + (1 if r == 3 else 0))) for c in range(6)]
        mid_l = lab(("L", 3, 6)) if r == 3 else ""
        mid_r = lab(("R", 3, 0)) if r == 3 else ""
        lines.append("".join(x.center(W) for x in left) + mid_l.center(W) + "  "
                     + mid_r.center(W) + "".join(x.center(W) for x in right))
    thumbs_l = "".join(lab(("L", 4, c)).center(W) for c in range(3))
    thumbs_r = "".join(lab(("R", 4, c)).center(W) for c in range(3))
    lines.append(" " * (W * 4) + thumbs_l + "  " + thumbs_r)
    return [l.rstrip() for l in lines]

def combo_ascii():
    letters = {}
    titles = {n: combo_card_title(c) for _, _, cards in COMBO_GROUPS for c in cards for n in c["combos"]}
    by_name = {c[0]: c for c in COMBOS}
    base_combos = [by_name[n] for n in _grouped if COMBO_INFO[n]["layer"] == "_DVORAK"]
    tags = "abcdefghijklmnopqrstuvwxyz"
    for t, (name, keys, act) in zip(tags, base_combos):
        for i in combo_slots("_DVORAK", keys):
            letters.setdefault(i, []).append(t)
    keys = [describe(c) for c in LAYOUTS["_DVORAK"]]
    lines = []
    for r in range(3):
        row = []
        for half in "LR":
            for c in range(6):
                i = SLOTS.index((half, r, c))
                lab = (keys[i].main or "·")[:5]
                tag = "".join(letters.get(i, []))
                row.append(f"{lab}{('·' + tag) if tag else ''}".center(8))
            if half == "L":
                row.append("   ")
        lines.append("".join(row).rstrip())
    lines.append("")
    legend = []
    for t, (name, keys, act) in zip(tags, base_combos):
        labs, _ = combo_key_labels("_DVORAK", keys)
        legend.append(f"  {t}: {' + '.join(labs):<8} → {titles[name]}")
    return lines + legend

# ---------------------------------------------------------------- html

def h_inline(s):
    s = html.escape(s, quote=False)
    s = re.sub(r"`([^`]+)`", r"<code>\1</code>", s)
    s = re.sub(r"\*\*(.+?)\*\*", r"<b>\1</b>", s)
    s = re.sub(r"\*(.+?)\*", r"<i>\1</i>", s)
    s = re.sub(r"\[\[(_\w+)\]\]", lambda m: f'<a href="#{anchor(m.group(1))}" data-sheet="layers">{LAYERS[m.group(1)].full}</a>', s)
    return s

def h_key(slot, k, led, mini=False, mark=None, dim_unmarked=False):
    half, r, c = slot
    x, y = position(half, r, c)
    cls = ["key", k.kind]
    style = f"--x:{x};--y:{y};"
    if led:
        cls.append("lit")
        style += f"--led:{led_rgb(led)};"
    if mini:
        if mark:
            cls.append("mark")
        elif dim_unmarked:
            cls.append("faded")
        inner = f'<span class="m">{html.escape(k.main) if (mark or not dim_unmarked) else ""}</span>'
        if mark:
            inner += f'<span class="tag">{mark}</span>'
        return f'<div class="{" ".join(cls)}" style="{style}">{inner}</div>'
    if r == 4:
        cls.append("thumb")  # taller cap: thumb keys carry the most actions
    parts = []
    main = k.main
    if main:
        parts.append(f'<span class="m{" long" if len(main) > 5 else ""}">{html.escape(main)}</span>')
    for mk, t in k.sub:
        parts.append(f'<span class="s"><i>{html.escape(mk)}</i>{html.escape(t)}</span>')
    if k.hint:
        parts.append(f'<span class="h">{html.escape(k.hint)}</span>')
    if k.kind == "trans" or (k.kind == "none" and main):
        parts.append('<span class="tv">▽</span>')
    title = html.escape(k.desc, quote=True)
    return f'<button type="button" class="{" ".join(cls)}" style="{style}" data-desc="{title}">{"".join(parts)}</button>'

def h_board(layer, mini=False, marks=None, dim_unmarked=False, extra=""):
    keys = layer_keys(layer)
    halves = {"L": [], "R": []}
    for slot, k, led in keys:
        mark = (marks or {}).get(SLOTS.index(slot))
        halves[slot[0]].append(h_key(slot, k, led, mini, mark, dim_unmarked))
    cls = ("board mini" if mini else "board") + (" " + extra if extra else "")
    return (f'<div class="{cls}"><div class="half">{"".join(halves["L"])}</div>'
            f'<div class="half">{"".join(halves["R"])}</div></div>')

def layer_accent(L):
    """The colour that stands for layer L (Layer map table, HTML accents).

    It is the colour lit on the most keys. If colours are tied, the one whose
    first key comes earliest in LED order (see ledmap in keymap.c) wins, e.g.
    Media has 3 blue and 3 pink keys, and blue wins through LED 0 (→Left).
    max() keeps the first of equal items, so that is the order of the list.
    Don't make it a set(): a set's order is arbitrary, so a tie could change
    colour whenever an unrelated LED is edited. Returns None for unlit layers.
    """
    if L not in LEDS:
        return None
    lit = [l for l in LEDS[L] if l != (0, 0, 0)]
    return max(lit, key=lit.count)

def h_leds(L):
    if L not in LEDS:
        return '<p class="ledline muted">LEDs: normal RGB effect — no per-key colours on this layer.</p>'
    groups = {}
    for slot, k, led in layer_keys(L):
        if led:
            groups.setdefault(led, []).append(k.main or "▽")
    chips = []
    for led, labels in groups.items():
        chips.append(f'<span class="swatch"><i style="--led:{led_rgb(led)}"></i>{html.escape(led_name(led)[0])}'
                     f'<small>{html.escape(" ".join(labels[:8]) + (" …" if len(labels) > 8 else ""))}</small></span>')
    return f'<div class="ledline">{"".join(chips)}</div>'

def build_html():
    nav = []
    sections = []
    for n, L in enumerate(ORDER):
        acc = layer_accent(L)
        dot = f'<i style="--led:{led_rgb(acc)}"></i>' if acc else '<i class="rgb"></i>'
        nav.append(f'<a href="#{anchor(L)}" data-sheet="layers">{dot}{html.escape(LAYERS[L].short)}</a>')
        info = LAYERS[L]
        style = f' style="--acc:{led_rgb(acc)}"' if acc else ""
        notes = "".join(f"<li>{h_inline(x)}</li>" for x in info.notes)
        sections.append(f'''
<section class="layer" id="{anchor(L)}"{style}>
  <header><span class="num">{n}</span><h2>{html.escape(LAYERS[L].full)}</h2></header>
  <p class="reach"><b>Get here:</b> {h_inline(info.reach)}</p>
  {h_board(L)}
  <p class="detail" aria-live="polite">Tap or hover a key for its full behaviour.</p>
  {h_leds(L)}
  <ul class="notes">{notes}</ul>
</section>''')

    legend = "".join(f"<li><b>{h_inline(t)}</b> — {h_inline(x)}</li>" for t, x in GLOBAL_NOTES)
    key_legend = "".join(f"<li><b>{html.escape(m)}</b> {html.escape(x)}</li>" for m, _, x in KEY_LEGEND if m)

    ov_cards = []
    for n, L in enumerate(ORDER):
        acc = layer_accent(L)
        dot = f'<i style="--led:{led_rgb(acc)}"></i>' if acc else '<i class="rgb"></i>'
        ov_cards.append(f'''
<div class="combo ovcard">
  <div class="ctop"><a class="ovname" href="#{anchor(L)}" data-sheet="layers"><span class="ovnum">{n}</span>{html.escape(LAYERS[L].full)}</a><span class="ovdot">{dot}</span></div>
  {h_board(L, mini=True, extra="ov")}
  <p class="cmeta">{html.escape(LAYERS[L].how)}</p>
</div>''')

    combo_groups = []
    for title, intro, cards in COMBO_GROUPS:
        html_cards = []
        for card in cards:
            layer = COMBO_INFO[card["combos"][0]]["layer"]
            marks, rows = {}, {"left": [], "right": [], "both hands": [], "either hand": []}
            for name in card["combos"]:
                keys = next(k for n, k, _ in COMBOS if n == name)
                labs, sep, hand, note = combo_variant(name)
                halves = ("L", "R") if hand == "either hand" else (COMBO_INFO[name].get("half"),)
                for half in halves:
                    for i in combo_slots(layer, keys, half):
                        marks[i] = "•"
                kb = html.escape(sep).join(f"<kbd>{html.escape(l)}</kbd>" for l in labs)
                rows[hand].append(kb + (f' <span class="cnote">{html.escape(note)}</span>' if note else ""))
            vrows = "".join(f'<div class="cvar"><span class="chand">{h}</span><span class="ckeys">{" <span class=cor>or</span> ".join(v)}</span></div>'
                            for h, v in rows.items() if v)
            kind = f' <span class="ckind">{card["kind"]}</span>' if card.get("kind") else ""
            meta = "" if layer == "_DVORAK" else f'<p class="cmeta">Layer: <b>{LAYERS[layer].full}</b></p>'
            html_cards.append(f'''
<div class="combo">
  <div class="ctop"><div class="cwhat">{html.escape(card["what"])}{kind}</div></div>
  {h_board(layer, mini=True, marks=marks, dim_unmarked=False)}
  {vrows}
  <p class="cdesc">{h_inline(card["desc"])}</p>
  {meta}
</div>''')
        intro_html = f'<p class="cintro">{h_inline(intro)}</p>' if intro else ""
        combo_groups.append(f'<h3 class="cgroup">{html.escape(title)}</h3>{intro_html}<div class="combos">{"".join(html_cards)}</div>')
    rules = "".join(f"<li>{h_inline(x)}</li>" for x in COMBO_RULES)

    notes = []
    for title, blocks in NOTES:
        body = "".join(
            f'<ul class="gnotes">{"".join(f"<li>{h_inline(x)}</li>" for x in b)}</ul>' if isinstance(b, list)
            else f"<p>{h_inline(b)}</p>"
            for b in blocks)
        notes.append(f'<div class="panel note"><h2>{html.escape(title)}</h2>{body}</div>')

    tpl = (Path(__file__).parent / "cheatsheet_template.html").read_text()
    return (tpl.replace("{{NAV}}", "".join(nav))
               .replace("{{LEGEND}}", legend)
               .replace("{{KEY_LEGEND}}", key_legend)
               .replace("{{SECTIONS}}", "".join(sections))
               .replace("{{COMBO_RULES}}", rules)
               .replace("{{COMBOS}}", "".join(combo_groups))
               .replace("{{OVERVIEW}}", "".join(ov_cards))
               .replace("{{NOTES}}", "".join(notes)))

(KDIR / "CHEATSHEET.md").write_text(build_md())
(KDIR / "cheatsheet.html").write_text(build_html())
print("ok", len(LAYOUTS), "layers", len(DANCES), "dances", len(TAPHOLD), "tap-holds", len(COMBOS), "combos")
