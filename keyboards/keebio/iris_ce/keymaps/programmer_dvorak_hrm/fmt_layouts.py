#!/usr/bin/env python3
# Copyright 2026 Alison Spencer
# SPDX-License-Identifier: GPL-2.0-or-later
"""Re-align the LAYOUT() blocks and their box-drawing outlines in keymap.c.

Usage: python3 fmt_layouts.py [keymap.c]   (defaults to keymap.c next to this script)

Column widths come from the longest keycode in each column; only whitespace and
the outline comments change. Run by the pre-commit hook before the cheatsheet.
"""
import re
import sys
from pathlib import Path

path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent / "keymap.c"
src = path.read_text()
lines = src.split("\n")

BOX = set("┌┬┐├┼┤└┴┘─│ /")
GAP = 7  # spaces between the halves on row 4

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

CHARS = {  # (left, right, up, down) -> char
    (0, 1, 0, 1): "┌", (1, 0, 0, 1): "┐", (0, 1, 1, 0): "└", (1, 0, 1, 0): "┘",
    (1, 1, 0, 1): "┬", (1, 1, 1, 0): "┴", (0, 1, 1, 1): "├", (1, 0, 1, 1): "┤",
    (1, 1, 1, 1): "┼", (1, 1, 0, 0): "─", (0, 0, 1, 1): "│",
}

def border(above, below, prefix="  //"):
    """above/below: lists of (start, end) cells. Edge chars at start/end x."""
    cells = above + below
    width = max(e for _, e in cells) + 1
    row = [" "] * width
    for s, e in cells:
        for x in range(s + 1, e):
            row[x] = "─"
    xs = {x for c in cells for x in c}
    for x in xs:
        l = any(e == x for s, e in cells)
        r = any(s == x for s, e in cells)
        u = any(x in c for c in above)
        d = any(x in c for c in below)
        row[x] = CHARS.get((int(l), int(r), int(u), int(d)), " ")
    return (prefix + "".join(row[len(prefix):])).rstrip()

def keyline(cells, toks):
    width = max(e for _, e in cells) + 1
    row = [" "] * width
    for (s, e), t in zip(cells, toks):
        row[s + 1:s + 1 + len(t)] = list(t)
    return "".join(row).rstrip()

def render(head, toks):
    assert len(toks) == 56, (head, len(toks))
    toks = [t + "," for t in toks[:-1]] + [toks[-1]]
    rows = [toks[0:12], toks[12:24], toks[24:36], toks[36:50]]
    thumbs = toks[50:56]
    # columns: L0..L5, L6 (row 4 only), R6 (row 4 only), R0..R5
    def w(ts):
        return max(len(t) for t in ts) + 1
    wl = [w([r[c] for r in rows]) for c in range(6)] + [w([rows[3][6]])]
    wr = [w([rows[3][7]])] + [w([r[c + 6] for r in rows[:3]] + [rows[3][c + 8]]) for c in range(6)]
    x, L = 4, []
    for wd in wl:
        L.append((x, x + 1 + wd)); x += 1 + wd
    x += GAP + 1
    R = []
    for wd in wr:
        R.append((x, x + 1 + wd)); x += 1 + wd
    main = L[:6] + R[1:]
    r4 = L + R
    out = [head]
    grid = [main, main, main, r4]
    out.append(border([], grid[0]))
    for i in range(4):
        out.append(keyline(grid[i], rows[i]))
        out.append(border(grid[i], grid[i + 1] if i < 3 else []))
    # thumbs: left block ends at L6's right edge, right block starts at R6's left edge
    wt = [len(t) + 1 for t in thumbs]
    end = L[6][1]
    TL = []
    x = end - sum(1 + wd for wd in wt[:3])
    for wd in wt[:3]:
        TL.append((x, x + 1 + wd)); x += 1 + wd
    x, TR = R[0][0], []
    for wd in wt[3:]:
        TR.append((x, x + 1 + wd)); x += 1 + wd
    out.append(border([], TL + TR))
    out.append(keyline(TL + TR, thumbs))
    out.append(border(TL + TR, []))
    out.append("  ),")
    return out

result, i, n = [], 0, 0
start = next(k for k, l in enumerate(lines) if "keymaps[][MATRIX_ROWS][MATRIX_COLS]" in l)
while i < len(lines):
    m = re.match(r"\s*\[(_\w+)\]\s*=\s*LAYOUT\($", lines[i])
    if i > start and m:
        j = i + 1
        while not re.match(r"\s*\),\s*$", lines[j]):
            j += 1
        body = lines[i + 1:j]
        for l in body:
            s = l.strip()
            if s.startswith("//") and not set(s) <= BOX:
                sys.exit(f"non-outline comment in {m.group(1)}: {s}")
        code = " ".join(l for l in body if not l.strip().startswith("//"))
        result += render(lines[i], split_args(code))
        n += 1
        i = j + 1
    else:
        result.append(lines[i])
        i += 1
new = "\n".join(result)
if new != src:
    path.write_text(new)
    print(f"re-aligned {n} layouts in {path.name}")
