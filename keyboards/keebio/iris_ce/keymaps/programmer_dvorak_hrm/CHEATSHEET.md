# Iris CE — Programmer Dvorak HRM cheat sheet

Generated from `keymap.c`. Two sheets: **[Layers](#layers)** and **[Combos](#combos)**.

## How to read a key

| Mark | Meaning |
|---|---|
| **bold** | tap |
| ▾X | hold |
| ²X | double-tap |
| ²▾X | double-tap, then hold |
| ³X | triple-tap |
| 4×🔒 | tap 4× to lock that layer (tap once to unlock) |
| →Layer | switch to that layer (stays) |
| ▾Layer | layer while held |
| <sub>one-shot</sub> | applies to the next key only |
| ▽ | transparent — same as the Base key |
| · | does nothing |
| 🔒 | Layer Lock |
| ⌘ ⌥ ⌃ ⇧ | Cmd, Option/Alt, Control, Shift |

Thumb row: left keys are outer → inner, right keys are inner → outer. The extra row-4 key next to the thumbs sits in the empty middle columns.

## General notes

1. **Tap vs hold** — A hold is longer than **224 ms** (175 ms on the Space/Enter thumb keys, so those must be held or double-tapped a bit quicker).
2. **Home row mods** — **Chordal Hold**: a home-row key only becomes a mod with a key on the *other* hand; same-hand rolls always type letters. **Flow Tap**: within **150 ms** of typing a letter, mod keys always tap. **Permissive Hold**: hold a mod, tap an other-hand key, and it counts as the mod even if quick.
3. **Sticky home row mods** — Hold a home-row mod on its own for longer than **224 ms** (but under **1.5 s**), let go, and it becomes a one-shot mod for the next key: hold `U`, release, tap `H` → ⌘H. Pressing another key while holding works as a normal mod and arms nothing. Times out after **3 s** like other one-shots.
4. **Hold-for-Esc/Tab keys** — Permissive Hold also applies to the letter keys that hold Esc/Tab: holding `Q` and tapping a right-hand key sends Esc + key, not `q` + key.
5. **Hyper / Meh** — Hyper = ⌃⌥⇧⌘, Meh = ⌃⌥⇧. Handy for global app shortcuts.
6. **One-shot keys** — One-shot layers and mods affect only the next key. Unused one-shots time out after **3 s**. Tap **3×** to lock (tap once more to unlock); a locked one-shot layer then times out like a locked layer (see Layer timeouts), except Shift. The right middle thumb Shift key is the exception: it locks on **4×**, because 3× there means Space then one-shot Shift.
7. **Media key** — The bottom-left Media key is momentary on hold; tap it **3×** to toggle Media on.
8. **Layer Lock 🔒** — Press while a held layer is on to keep it on after you let go. Press again to unlock.
9. **Layer timeouts** — A layer you switch to, toggle on or lock (Layer Lock, or a one-shot tapped 3×) turns off after this long with no key pressed: Media 60 s, Numpad 60 s, Arrows 60 s, Shifted Arrows 60 s, Symbols 60 s, Brackets 60 s, Function Keys 60 s, Shortcuts 60 s. Holds and single one-shot taps work as normal. Base, Shift, Left Hand, Qwerty and Gaming never time out. **⏱ on/off** (Media layer, right outer column, two below BOOT) turns them off for every layer but Media; its LED shows green for on, red for off.
10. **Tap dances** — Tapping a tap-dance key 3+ times quickly repeats its tap key (e.g. `///`).
11. **Transparent keys ▽** — Fall through to the Base layer key in the same spot, so thumbs usually still work as on Base.
12. **Shortcuts** — ⌘ shortcuts assume macOS.
13. **LEDs** — Lit layers show per-key colours on both halves; Base and Shift run the normal RGB effect. LEDs time out after **60 s** idle.

## Layer map

| Layer | LEDs | How to get there |
|---|---|---|
| [Dvorak (base)](#dvorak) | RGB effect | Default layer. Most other layers have a **→Base** key (often bottom-left) to come back. |
| [Shift](#shift) | RGB effect | Hold Space (left inner thumb) or Enter (right inner thumb), or tap the one-shot **Shift** key on the right middle thumb. |
| [Left Hand](#left-hand) | 🟦 teal | Tap the top-left key on Base (or Media). |
| [QWERTY](#qwerty) | 🟧 orange | Media layer → left column, 2nd key (**→Qwerty**). |
| [Gaming QWERTY](#gaming-qwerty) | 🟥 red | Media layer → left column, 3rd key (**→Game**). |
| [Media](#media) | 🟦 blue | Hold the bottom-left key on Base (tap it 3× to lock), double-tap the left inner Enter, or hold the **→Base** key on most layers. |
| [Numpad](#numpad) | 🟪 purple | Hold the far-left key of row 3 or the Num key (right hand, row 4, first key). Combo `W`+`Z` = one-shot. Press 🔒 to keep it on. |
| [Arrows](#arrows) | 🟩 pale lime | Hold `/` (row 4, 2nd key) or the far-right key of row 3. Double-tap the Num key (right hand, row 4, first key) (→Arrows) or use combo `G`+`L` to make it stick. |
| [Shifted Arrows](#shifted-arrows) | 🟩 pale lime | Double-tap & hold an Arrows key, hold the ⇧Arrows key on Shift, or tap the inner row-3 key on Arrows. |
| [Symbols](#symbols) | 🟦 teal | One-shot: row 4 innermost key on the left (next to the thumbs), or the far-right key of row 4. Combo `G`+`C` or `G`+`R`. |
| [Brackets](#brackets) | 🟦 teal | One-shot: row 4 ring key on the left, or row 4 2nd-from-right. Combo `R` then `C` (in that order), or 8+9 on Numpad. |
| [Function Keys](#function-keys) | 🟦 teal | Double-tap & hold the far-left row-3 key or the Num key (right hand, row 4, first key). One-shot from Shift (far left, row 3). Combo `;`+`P`. |
| [Shortcuts](#shortcuts) | 🟥 pink | Double-tap & hold the left middle thumb (Enter) or Space. |

---

# Overview

Tap labels only (▾ = hold-only key, ▽ = same as Base, · = nothing). Full details in [Layers](#layers).

**0. [Dvorak (base)](#dvorak)** — Default layer

```
→Left   '     ,     .     P     Y                   F     G     C     R     L     /
  ⌫     A     O     E     U     I                   D     H     T     N     S     -
 ▾Num   ;     Q     J     K     X                   B     M     W     V     Z   ▾Arro
Media   /    Brkt   ⌘C    ·     ⌘S  Enter    ▾Num   ·     ·     ·     ·    Brkt  Sym
                          Fn   Sym  Space   Enter Shift   ·
```

**1. [Shift](#shift)** — Hold Space or right inner thumb; tap right middle thumb (4× locks)

```
 ⇧Tab   "     <     >     P     Y                   F     G     C     R     L     \
 Del    A     O     E     U     I                   D     H     T     N     S     ▽
  Fn    :     Q     J     K     X                   B     M     W     V     Z     ▽
→Base ▾⇧Arr   ▽     ▽     ·     ▽     ▽       ▽     ·     ·     ·     ·     ▽     ▽
                          ▽     ▽     ▽       ▽     ▽     ·
```

**2. [Left Hand](#left-hand)** — Tap top-left key

```
  ▽     '     ,     .     P     Y                   ·    Home   ↑    End    ⌥     ·
  ⌫     A     O     E     U     I                  Sel    ←     ↓     →     ⌥⇧    ⌫
  ▽     ;     Q     J     K     X                   ·     ⌘     ⌥     ⌃     ⇧     ·
→Base   ▽     ▽     ▽     ·     ▽     ▽       ▽     ·     ·     ·     ·     ·     ·
                          ▽     ▽   Space     ▽     ⌘     ·
```

**3. [QWERTY](#qwerty)** — Media → →Qwerty

```
 Del    Q     W     E     R     T                   Y     U     I     O     P     \
  ⌫     A     S     D     F     G                   H     J     K     L     ;     '
  ⇧     Z     X     C     V     B                   N     M     ,     .     /     ⇧
→Base ▾Arro   ▽     ▽     ⌥     ⌘     ▽       ▽     ⌘     ⌥     ·     ·     ▽     ▽
                          ▽   Enter Space   Enter   ▽   ▾Arro
```

**4. [Gaming QWERTY](#gaming-qwerty)** — Media → →Game

```
 Del    Q     W     E     R     T                   Y     U     I     O     P     \
  ⌫     A     S     D     F     G                   H     J     K     L     ;     '
  ⇧     Z     X     C     V     B                   N     M     ,     .     /     ⇧
→Base   ▽     ▽     ▽     ⌥     ⌘     ▽       ▽     ⌘     ⌥     ·     ·     ▽     ▽
                          ▽   Enter Space     ▽     ▽   ▾Arro
```

**5. [Media](#media)** — Hold bottom-left (3× lock)

```
→Left   ·    Vol−  Mute  Vol+  LED+                 ·     ·     ·     ·     ·    BOOT
→Qwer   ·     ⏮     ⏯     ⏭     ·                   ·     ·     ·     ·     ·     ·
→Game   ·     ⌘-    ·    ⇧⌘=   LED−                 ·     ·     ·     ·     ·     ⏱
  ▽     ·     ·     ·     ·     ·     ·       ·     ·     ·     ·     ·     ·     ·
                          ▽     ·     ▽       ·     ·     ·
```

**6. [Numpad](#numpad)** — Hold far-left row 3 / right Num key (row 4) · W+Z

```
 Del    🔒     7     8     9     ·                   ·     7     8     9     🔒    Del
  ·     0     4     5     6    Sym                 Sym    4     5     6     0     ⌫
  ▽     ,     1     2     3     #                   #     1     2     3     ,     ·
→Base   ·    Brkt   ,     0     ▽     ▽       ▽     ·     0     ,    Brkt   ·     ·
                          ▽     ▽     ▽       ▽     ▽     ·
```

**7. [Arrows](#arrows)** — Hold / (row 4) or far-right row 3 · G+L

```
 Del    🔒    Home   ↑    End   PgUp                PgUp  Home   ↑    End    🔒     ⌫
  ⌫     ⌥     ←     ↓     →    PgDn                PgDn   ←     ↓     →     ⌥     ⌫
  ·     ⇧     ·    Sel    ·   →⇧Arr               →⇧Arr   ·    Sel    ·     ⇧     ▽
→Base   ▽     ·     ▽     ·   →Base   ▽       ▽   →Base   ·     ·     ·     ·     ▽
                          ⌃     ⌥   Space   Enter   ⌥     ⌃
```

**8. [Shifted Arrows](#shifted-arrows)** — 2×▾ an Arrows key

```
 Del    🔒    Home   ⇧↑   End   PgUp                PgUp  Home   ⇧↑   End    🔒    Del
  ⌫     ⌥     ⇧←    ⇧↓    ⇧→   PgDn                PgDn   ⇧←    ⇧↓    ⇧→    ⌥     ⌫
  ·     ·     ·    Sel    ·   →Arro               →Arro   ·    Sel    ·     ·     ▽
→Base   ▽     ·     ·     ·   →Base   ▽       ▽   →Base   ·     ·     ·     ·     ▽
                          ⌃     ⌥   Space     ▽     ⌥     ⌃
```

**9. [Symbols](#symbols)** — One-shot Sym key · G+C / G+R

```
  /     ^     ~     #     *     %                   %     &     |     *     ^     ▽
  |     &     @     !     =     $                   $     ?     !     =     ~     ▽
  _     +     -     `     ?     /                   \     #     `     @     /     ?
→Base   ·     ·     ·     ·     ·     ▽       ▽     `     ·     +     -     ·     ·
                          ▽   Enter   ▽     Enter Space   ·
```

**10. [Brackets](#brackets)** — One-shot Brkt key · R→C

```
 Del    🔒     ·     {     }     +                   +     {     }     ·     🔒    Del
  ⌫     <     >     (     )     -                   -     (     )     <     >     ⌫
  ·     {     }     [     ]     #                   #     [     ]     {     }     ·
→Base   ·     ·     ·     ·     ·     ·       ▽   →Base   ·     >     ·     ·     ·
                          ▽     ▽   Space     ▽     ▽     ·
```

**11. [Function Keys](#function-keys)** — 2×▾ a Num key · ;+P

```
  ·    ⇧F6    F8    F7    F9   F10                  ▽    F20   F21   F22   F23    ▽
  ·     ▾⇧    F4    F5    F6   F11                  ▽    F17   F18   F19   F24    ▽
  ▽    F12    F1    F2    F3   F12                 Esc   F13   F14   F15   F16    ▽
→Base   ⇧     ·     ·     ·   →Base   ▽       ▽   →Base   ·     ·     ·     ▽     ▽
                          ⌥     ▽     ▾⇧      ▽     ▽     ·
```

**12. [Shortcuts](#shortcuts)** — 2×▾ left middle thumb (Enter) · 2×▾ Space

```
  ·     ·     ⌘T    ⌘P    ⌘R    ⌘H                  ·     ·     ·     ·     ·     ·
  ⌘W    ⌘A    ⌃L    ⌃C    ⌘D   ⇧⌘D                  ·     ·     ·     ·     ·     ·
  ·     ⌘Z    ⌘B    ⌘U    ⌘I   Sel                  ·     ·     ·     ·     ·     ·
→Base   ·     ·    Sel   Sel   Sel    ·       ·     ·     ·     ·     ·     ·     ·
                          ·     ▽     ▽       ·     ·     ·
```

---

# Layers

<a id="dvorak"></a>

## 0. Dvorak (base)

**Get here:** Default layer. Most other layers have a **→Base** key (often bottom-left) to come back.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **→Left** | **'** | **,** | **.** | **P** | **Y** |  |  |  | **F** | **G** | **C** | **R** | **L** | **/**<br>▾\\ |
| **⌫** | **A**<br>▾⇧ | **O**<br>▾⌃ | **E**<br>▾⌥ | **U**<br>▾⌘ | **I**<br>▾Hyper |  |  |  | **D**<br>▾Meh | **H**<br>▾⌘ | **T**<br>▾⌥ | **N**<br>▾⌃ | **S**<br>▾⇧ | **-**<br>▾\_ |
| **▾Num**<br>²▾Fn | **;** | **Q**<br>▾Esc | **J** | **K**<br>▾Tab | **X** |  |  |  | **B** | **M**<br>▾Tab | **W** | **V**<br>▾Esc | **Z** | **▾Arrows**<br>²▾⇧Arrows |
| **Media**<br><sub>3× lock</sub> | **/**<br>▾Arrows<br>²▾⇧Arrows | **Brkt**<br><sub>one-shot</sub> | **⌘C**<br>▾⌘X<br>²⌘V<br>²▾⌘Z | · | **⌘S**<br>▾⌘H<br>²⌘Z<br>²▾⇧⌘Z | **Enter**<br>▾Enter<br>²→Media<br>²▾Shortcut |  | **▾Num**<br>²→Arrows<br>²▾Fn | · | · | · | · | **Brkt**<br><sub>one-shot</sub> | **Sym**<br><sub>one-shot</sub> |
|  |  |  |  | **Fn**<br><sub>one-shot</sub> | **Sym**<br><sub>one-shot</sub> | **Space**<br>▾Shift<br>²▾Shortcut |  | **Enter**<br>▾Shift | **Shift**<br>▾Shift<br>²Space<br>²▾Space<br>³Space+Shift<br>4×🔒 | · |  |  |  |  |

_LEDs: normal RGB effect (no per-key colours)._

**Notes**

- Home row mods: `A O E U I` = ⇧ ⌃ ⌥ ⌘ Hyper, `D H T N S` = Meh ⌘ ⌥ ⌃ ⇧. They only act as mods together with a key on the **other** hand.
- Space (left inner thumb): hold = [Shift](#shift) layer, double-tap & hold = [Shortcuts](#shortcuts).
- Enter (left middle thumb): double-tap = →Media, double-tap & hold = [Shortcuts](#shortcuts).
- Num key (right hand, row 4, first key): hold = [Numpad](#numpad), double-tap = →Arrows, double-tap & hold = [Function Keys](#function-keys).
- Right inner thumb (Enter): hold = [Shift](#shift) layer.
- Right middle thumb (one-shot Shift): tap = one-shot [Shift](#shift) for the next key, hold = [Shift](#shift) layer, double-tap = Space, triple-tap = Space then one-shot Shift (for `. The`), tap **4×** = lock [Shift](#shift) like Caps Lock (tap once to unlock).
- Bottom-left pair: `/` key hold = [Arrows](#arrows) (double-tap & hold = [Shifted Arrows](#shifted-arrows)); far-left of row 3 is the Numpad/Fn hold key.
- Clipboard key: tap Copy, hold Cut, double-tap Paste, double-tap & hold Undo.
- Save key: tap Save, hold ⌘H, double-tap Undo, double-tap & hold Redo.
- This is the only layer where most combos work — see the Combos sheet.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="shift"></a>

## 1. Shift

**Get here:** Hold Space (left inner thumb) or Enter (right inner thumb), or tap the one-shot **Shift** key on the right middle thumb.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **⇧Tab**<br><sub>Back-tab</sub> | **"** | **&lt;** | **&gt;** | **P** | **Y** |  |  |  | **F** | **G** | **C** | **R** | **L** | **\\** |
| **Del** | **A**<br>▾⇧ | **O**<br>▾⌃ | **E**<br>▾⌥ | **U**<br>▾⌘ | **I** |  |  |  | **D** | **H**<br>▾⌘ | **T**<br>▾⌥ | **N**<br>▾⌃ | **S**<br>▾⇧ | ▽ - |
| **Fn**<br><sub>one-shot</sub> | **:** | **Q** | **J** | **K** | **X** |  |  |  | **B** | **M** | **W** | **V** | **Z** | ▽ ▾Arrows |
| **→Base** | **▾⇧Arrows** | ▽ Brkt | ▽ ⌘C | · | ▽ ⌘S | ▽ Enter |  | ▽ ▾Num | · | · | · | · | ▽ Brkt | ▽ Sym |
|  |  |  |  | ▽ Fn | ▽ Sym | ▽ Space |  | ▽ Enter | ▽ Shift | · |  |  |  |  |

_LEDs: normal RGB effect (no per-key colours)._

**Notes**

- Letters come out capitalised; home row still holds mods (tap = capital, hold = mod).
- Top row gives `" < >` and `\`; `;` becomes `:`.
- Far left: ⇧Tab, Del, one-shot Fn; **▾⇧Arrows** for shift-selecting.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="left-hand"></a>

## 2. Left Hand

**Get here:** Tap the top-left key on Base (or Media).

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| ▽ →Left | **'**<br>▾L | **,**<br>▾R | **.**<br>▾C | **P**<br>▾G | **Y**<br>▾F |  |  |  | · | **Home**<br>▾⌥←<br>²⌘← | **↑** | **End**<br>▾⌥→<br>²⌘→ | **⌥** | · |
| **⌫** | **A**<br>▾S<br>²▾⇧ | **O**<br>▾N<br>²▾⌃ | **E**<br>▾T<br>²▾⌥ | **U**<br>▾H<br>²▾⌘ | **I**<br>▾D |  |  |  | **Sel**<br><sub>word</sub> | **←** | **↓** | **→** | **⌥⇧** | **⌫** |
| ▽ ▾Num | **;**<br>▾Z<br>²: | **Q**<br>▾V | **J**<br>▾W | **K**<br>▾M<br>²▾Tab | **X**<br>▾B<br>²▾Esc |  |  |  | · | **⌘**<br><sub>one-shot</sub> | **⌥**<br><sub>one-shot</sub> | **⌃**<br><sub>one-shot</sub> | **⇧**<br><sub>one-shot</sub> | · |
| **→Base**<br>▾→Media | ▽ / | ▽ Brkt | ▽ ⌘C | · | ▽ ⌘S | ▽ Enter |  | ▽ ▾Num | · | · | · | · | · | · |
|  |  |  |  | ▽ Fn | ▽ Sym | **Space**<br>▾⇧ |  | ▽ Enter | **⌘** | · |  |  |  |  |

**LEDs**

- 🟦 **teal** `#23c0fa` — `,` `.` `P` `Y` `↑` `A` `O` `E` `U` `I` `Sel` `←` `↓` `→` `;` `Q` `J` `K` `X` `Space`
- 🟦 **blue** `#006cff` — `→Base`

**Notes**

- One-handed typing: **tap** a left key for its usual letter, **hold** it for the mirrored right-hand letter (hold `A` → `S`, `E` → `T`, `P` → `G`, …).
- Double-tap & hold on the home row gives the mods; `K` 2×▾ = Tab, `X` 2×▾ = Esc.
- Right hand: arrows, Home/End and one-shot mods for the mouse hand.
- Leave with the bottom-left key: tap → Base, hold → Media.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="qwerty"></a>

## 3. QWERTY

**Get here:** Media layer → left column, 2nd key (**→Qwerty**).

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Del** | **Q** | **W** | **E** | **R** | **T** |  |  |  | **Y** | **U** | **I** | **O** | **P** | **\\** |
| **⌫** | **A**<br>²▾⇧ | **S**<br>²▾⌃ | **D**<br>²▾⌥ | **F**<br>²▾⌘ | **G** |  |  |  | **H** | **J**<br>▾⌘ | **K**<br>▾⌥ | **L**<br>▾⌃ | **;**<br>▾⇧ | **'** |
| **⇧** | **Z** | **X** | **C** | **V** | **B** |  |  |  | **N** | **M** | **,** | **.** | **/** | **⇧** |
| **→Base**<br>▾→Media | **▾Arrows**<br>²▾⇧Arrows | ▽ Brkt | ▽ ⌘C | **⌥**<br><sub>one-shot</sub> | **⌘**<br><sub>one-shot</sub> | ▽ Enter |  | ▽ ▾Num | **⌘**<br><sub>one-shot</sub> | **⌥**<br><sub>one-shot</sub> | · | · | ▽ Brkt | ▽ Sym |
|  |  |  |  | ▽ Fn | **Enter**<br>▾Tab | **Space**<br>▾⇧ |  | **Enter**<br>▾⇧ | ▽ Shift | **▾Arrows**<br>²▾⇧Arrows |  |  |  |  |

**LEDs**

- 🟧 **orange** `#ff9000` — `Del` `Q` `W` `E` `R` `T` `Y` `U` `I` `O` `P` `\` `⌫` `A` `S` `D` `F` `G` `H` `J` `K` `L` `;` `'` `⇧` `Z` `X` `C` `V` `B` `N` `M` `,` `.` `/` `⇧` `▾Arrows` `Brkt` `⌘C` `⌥` `⌘` `Enter` `▾Num` `⌘` `⌥` `Brkt` `Sym` `Fn` `Enter` `Space` `Enter` `Shift` `▾Arrows`
- 🟦 **blue** `#006cff` — `→Base`

**Notes**

- Left home row mods need a **double-tap & hold** (single hold does nothing) so QWERTY typing stays safe; right home row mods are normal holds.
- Bottom row: one-shot ⌥ ⌘ on the left and ⌘ ⌥ on the right, same spots as [Gaming QWERTY](#gaming-qwerty).
- Right outer thumb: hold = [Arrows](#arrows), double-tap & hold = [Shifted Arrows](#shifted-arrows) (as on [Gaming QWERTY](#gaming-qwerty)).
- Leave with the bottom-left key: tap → Base, hold → Media.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="gaming-qwerty"></a>

## 4. Gaming QWERTY

**Get here:** Media layer → left column, 3rd key (**→Game**).

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Del** | **Q** | **W** | **E** | **R** | **T** |  |  |  | **Y** | **U** | **I** | **O** | **P** | **\\** |
| **⌫** | **A** | **S** | **D** | **F** | **G** |  |  |  | **H** | **J** | **K** | **L** | **;** | **'** |
| **⇧** | **Z** | **X** | **C** | **V** | **B** |  |  |  | **N** | **M** | **,** | **.** | **/** | **⇧** |
| **→Base**<br>▾→Media | ▽ / | ▽ Brkt | ▽ ⌘C | **⌥**<br><sub>one-shot</sub> | **⌘**<br><sub>one-shot</sub> | ▽ Enter |  | ▽ ▾Num | **⌘**<br><sub>one-shot</sub> | **⌥**<br><sub>one-shot</sub> | · | · | ▽ Brkt | ▽ Sym |
|  |  |  |  | ▽ Fn | **Enter**<br>²▾Num | **Space** |  | ▽ Enter | ▽ Shift | **▾Arrows**<br>²▾⇧Arrows |  |  |  |  |

**LEDs**

- 🟥 **red** `#ff0000` — `Del` `Q` `W` `E` `R` `T` `Y` `U` `I` `O` `P` `\` `⌫` `A` `S` `D` `F` `G` `H` `J` `K` `L` `;` `'` `⇧` `Z` `X` `C` `V` `B` `N` `M` `,` `.` `/` `⇧` `/` `Brkt` `⌘C` `⌥` `⌘` `Enter` `▾Num` `⌘` `⌥` `Brkt` `Sym` `Fn` `Enter` `Space` `Enter` `Shift` `▾Arrows`
- 🟦 **blue** `#006cff` — `→Base`

**Notes**

- No home row mods, no combos — every key is instant.
- Left middle thumb: tap Enter, double-tap & hold = [Numpad](#numpad).
- Right outer thumb: hold = [Arrows](#arrows), double-tap & hold = [Shifted Arrows](#shifted-arrows).
- ⇧ at both ends of the Z row (the right one is Left Shift too). Bottom row: one-shot ⌥ ⌘ on the left and ⌘ ⌥ on the right.
- Leave with the bottom-left key: tap → Base, hold → Media.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="media"></a>

## 5. Media

**Get here:** Hold the bottom-left key on Base (tap it 3× to lock), double-tap the left inner Enter, or hold the **→Base** key on most layers.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **→Left** | · | **Vol−** | **Mute** | **Vol+** | **LED+** |  |  |  | · | · | · | · | · | ⚠️ **BOOT**<br><sub>bootloader</sub> |
| **→Qwerty** | · | **⏮** | **⏯** | **⏭** | · |  |  |  | · | · | · | · | · | · |
| **→Game** | · | **⌘-**<br><sub>Zoom out</sub> | · | **⇧⌘=**<br><sub>Zoom in</sub> | **LED−** |  |  |  | · | · | · | · | · | **⏱**<br><sub>on/off</sub> |
| ▽ Media | · | · | · | · | · | · |  | · | · | · | · | · | · | · |
|  |  |  |  | ▽ Fn | · | ▽ Space |  | · | · | · |  |  |  |  |

**LEDs**

- 🟦 **blue** `#006cff` — `→Left` `→Qwerty` `→Game`
- 🟪 **purple** `#4800ff` — `Vol−`
- 🟪 **dim purple** `#1e008d` — `Mute`
- 🟦 **blue** `#004eff` — `Vol+`
- 🟨 **yellow** `#ffea00` — `LED+` `LED−`
- 🟥 **red** `#ff1f1f` — `BOOT`
- 🟥 **pink** `#ff007e` — `⏮` `⏯` `⏭`
- 🟧 **orange** `#ffb369` — `⌘-` `⇧⌘=`

**Notes**

- Leave with the bottom-left Media key (it unlocks Media and drops you back on Base), or wait out the idle timeout.
- Left column switches layouts: Left Hand, Qwerty, Gaming.
- **BOOT** (top-right) puts the board in flashing mode — it will stop typing until reflashed or unplugged.
- LED+/LED− change backlight brightness.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="numpad"></a>

## 6. Numpad

**Get here:** Hold the far-left key of row 3 or the Num key (right hand, row 4, first key). Combo `W`+`Z` = one-shot. Press 🔒 to keep it on.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Del** | **🔒**<br><sub>lock</sub> | **7**<br>▾(<br>²▾\[ | **8**<br>▾. | **9**<br>▾)<br>²▾\] | · |  |  |  | · | **7**<br>▾\[ | **8**<br>▾. | **9**<br>▾\] | **🔒**<br><sub>lock</sub> | **Del** |
| · | **0**<br>▾.<br>²\_<br>²▾⇧ | **4**<br>▾/<br>²▾⌃ | **5**<br>▾-<br>²▾⌥ | **6**<br>▾\*<br>²▾⌘ | **Sym**<br><sub>one-shot</sub> |  |  |  | **Sym**<br><sub>one-shot</sub> | **4**<br>▾\*<br>²▾⌘ | **5**<br>▾-<br>²▾⌥ | **6**<br>▾/<br>²▾⌃ | **0**<br>▾.<br>²\_<br>²▾⇧ | **⌫** |
| ▽ ▾Num | **,**<br>▾: | **1**<br>▾. | **2**<br>▾+ | **3**<br>▾Tab | **#**<br>▾Esc<br>²▾→Base |  |  |  | **#**<br>▾Esc<br>²▾→Base | **1**<br>▾Tab | **2**<br>▾+ | **3** | **,**<br>▾: | · |
| **→Base**<br>▾→Media | · | **Brkt**<br><sub>one-shot</sub> | **,**<br>▾Space | **0**<br>▾. | ▽ ⌘S | ▽ Enter |  | ▽ ▾Num | · | **0**<br>▾. | **,**<br>▾Space | **Brkt**<br><sub>one-shot</sub> | · | · |
|  |  |  |  | ▽ Fn | ▽ Sym | ▽ Space |  | ▽ Enter | ▽ Shift | · |  |  |  |  |

**LEDs**

- 🟥 **red** `#f21c4e` — `🔒` `🔒`
- 🟪 **purple** `#6c00ff` — `7` `8` `9` `7` `8` `9` `0` `4` `5` `6` `4` `5` `6` `0` `1` `2` `3` `1` `2` `3` `0` `0`
- 🟦 **teal** `#08c2b7` — `Sym` `Sym`
- 🟪 **magenta** `#e575cf` — `,` `#` `#` `,`
- 🟦 **blue** `#006cff` — `→Base`
- 🟦 **teal** `#08a6c2` — `Brkt` `Brkt`

**Notes**

- Same digits on both hands: 7 8 9 / 4 5 6 / 1 2 3 / 0.
- Hold a digit for its operator: hold 4 5 6 for `/ - *` (left) or `* - /` (right), hold 8 / 0 / 1 for `.`, 2 for `+`.
- Hold 7/9 for brackets: left `(` `)` (double-tap & hold `[` `]`), right `[` `]`.
- Home-row digits 0 4 5 6 give mods on double-tap & hold; double-tap 0 = `_`.
- `#` key: hold Esc, double-tap & hold → Base.
- Combo: 8 + 9 (right) = one-shot Brackets.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="arrows"></a>

## 7. Arrows

**Get here:** Hold `/` (row 4, 2nd key) or the far-right key of row 3. Double-tap the Num key (right hand, row 4, first key) (→Arrows) or use combo `G`+`L` to make it stick.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Del** | **🔒**<br><sub>lock</sub> | **Home**<br>▾⌥←<br>²⌘← | **↑** | **End**<br>▾⌥→<br>²⌘→ | **PgUp** |  |  |  | **PgUp** | **Home**<br>▾⌥←<br>²⌘← | **↑** | **End**<br>▾⌥→<br>²⌘→ | **🔒**<br><sub>lock</sub> | **⌫** |
| **⌫** | **⌥** | **←** | **↓** | **→** | **PgDn** |  |  |  | **PgDn** | **←** | **↓** | **→** | **⌥** | **⌫** |
| · | **⇧** | · | **Sel**<br><sub>word</sub> | · | **→⇧Arrows**<br>▾Esc |  |  |  | **→⇧Arrows**<br>▾Esc | · | **Sel**<br><sub>word</sub> | · | **⇧** | ▽ ▾Arrows |
| **→Base**<br>▾→Media | ▽ / | · | ▽ ⌘C | · | **→Base**<br>▾⌘<br>²▾⇧ | ▽ Enter |  | ▽ ▾Num | **→Base**<br>▾⌘<br>²▾⇧ | · | · | · | · | ▽ Sym |
|  |  |  |  | **⌃** | **⌥** | **Space**<br>▾⇧ |  | **Enter**<br>▾⇧ | **⌥** | **⌃** |  |  |  |  |

**LEDs**

- 🟥 **pink** `#ff0084` — `🔒` `🔒`
- 🟩 **pale lime** `#e3fc97` — `Home` `End` `PgUp` `PgUp` `Home` `End` `PgDn` `PgDn` `Sel` `Sel`
- 🟩 **green** `#42ff00` — `↑` `↑` `←` `↓` `→` `←` `↓` `→`
- 🟩 **dim pale mint** `#538070` — `⌥` `⌥` `⇧` `⇧` `⌃` `⌥` `⌥` `⌃`
- 🟩 **mint** `#00ffa8` — `→⇧Arrows` `→⇧Arrows`
- 🟦 **blue** `#006cff` — `→Base` `→Base` `→Base`

**Notes**

- Arrows on both hands under ring/middle/index; Home/End above, PgUp/PgDn on the inner column.
- Inner row-3 key: tap → Shifted Arrows, hold Esc. Inner row-4 key: tap → Base, hold ⌘.
- Turn a toggled Arrows layer off with combo Home+🔒 (same keys as `G`+`L`), or tap a **→Base** key.
- Mods sit where the arrow fingers aren't, mirrored on both hands: ⌥ pinky home and middle thumb, ⌃ outer thumb, ⇧ inner thumb (hold Space/Enter) and pinky row 3. ⌘: hold the inner row-4 key.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="shifted-arrows"></a>

## 8. Shifted Arrows

**Get here:** Double-tap & hold an Arrows key, hold the ⇧Arrows key on Shift, or tap the inner row-3 key on Arrows.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Del** | **🔒**<br><sub>lock</sub> | **Home**<br>▾⌥⇧←<br>²⇧⌘← | **⇧↑** | **End**<br>▾⌥⇧→<br>²⇧⌘→ | **PgUp** |  |  |  | **PgUp** | **Home**<br>▾⌥⇧←<br>²⇧⌘← | **⇧↑** | **End**<br>▾⌥⇧→<br>²⇧⌘→ | **🔒**<br><sub>lock</sub> | **Del** |
| **⌫** | **⌥** | **⇧←** | **⇧↓** | **⇧→** | **PgDn** |  |  |  | **PgDn** | **⇧←** | **⇧↓** | **⇧→** | **⌥** | **⌫** |
| · | · | · | **Sel**<br><sub>word</sub> | · | **→Arrows**<br>▾Esc |  |  |  | **→Arrows**<br>▾Esc | · | **Sel**<br><sub>word</sub> | · | · | ▽ ▾Arrows |
| **→Base**<br>▾→Media | ▽ / | · | · | · | **→Base**<br>▾⌘ | ▽ Enter |  | ▽ ▾Num | **→Base**<br>▾⌘ | · | · | · | · | ▽ Sym |
|  |  |  |  | **⌃** | **⌥** | **Space** |  | ▽ Enter | **⌥** | **⌃** |  |  |  |  |

**LEDs**

- 🟥 **pink** `#ff007e` — `🔒` `🔒`
- 🟩 **pale lime** `#e3fc97` — `Home` `End` `PgUp` `PgUp` `Home` `End` `PgDn` `PgDn` `Sel` `Sel`
- 🟩 **mint** `#00ffa8` — `⇧↑` `⇧↑` `⇧←` `⇧↓` `⇧→` `⇧←` `⇧↓` `⇧→`
- ⬜ **pale mint** `#c2fce7` — `⌥` `⌥` `⌃` `⌥` `⌥` `⌃`
- 🟩 **green** `#42ff00` — `→Arrows` `→Arrows`
- 🟦 **blue** `#006cff` — `→Base` `→Base` `→Base`

**Notes**

- Same shape as Arrows but every arrow is shift+arrow, for selecting text.
- Inner row-3 key: tap → Arrows, hold Esc. Inner row-4 key: tap → Base, hold ⌘.
- Same mods as Arrows (⌥ pinky home and middle thumb, ⌃ outer thumb) minus ⇧.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="symbols"></a>

## 9. Symbols

**Get here:** One-shot: row 4 innermost key on the left (next to the thumbs), or the far-right key of row 4. Combo `G`+`C` or `G`+`R`.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **/** | **^** | **\~** | **#** | **\*** | **%** |  |  |  | **%** | **&** | **\|** | **\*** | **^** | ▽ / |
| **\|** | **&** | **@** | **!** | **=** | **$** |  |  |  | **$** | **?** | **!** | **=** | **\~** | ▽ - |
| **\_** | **+** | **-** | **&#96;** | **?**<br>▾Tab | **/**<br>▾Esc<br>²\\ |  |  |  | **\\**<br>▾Esc | **#**<br>▾Tab | **&#96;** | **@** | **/** | **?** |
| **→Base**<br>▾→Media | · | · | · | · | · | ▽ Enter |  | ▽ ▾Num | **&#96;**<br>▾→Base | · | **+** | **-** | · | · |
|  |  |  |  | ▽ Fn | **Enter**<br>▾⇧Enter<br>²⌘Enter | ▽ Space |  | **Enter**<br>▾⇧Enter<br>²⌘Enter | **Space**<br>▾Tab | · |  |  |  |  |

**LEDs**

- 🟦 **teal** `#08c2b7` — `/` `^` `~` `#` `*` `%` `%` `&` `|` `*` `^` `/` `|` `&` `@` `!` `=` `$` `$` `?` `!` `=` `~` `-` `_` `+` `-` `` ` `` `?` `/` `\` `#` `` ` `` `@` `/` `?` `` ` `` `+` `-`
- 🟦 **blue** `#006cff` — `→Base`

**Notes**

- One-shot: it turns off after the next key. Tap the one-shot key 3× to lock it.
- Inner keys: `?` hold Tab, `/` hold Esc (double-tap `\`), `\` hold Esc, `#` hold Tab.
- Thumbs: Enter keys (hold ⇧Enter, double-tap ⌘Enter) and Space (hold Tab).

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="brackets"></a>

## 10. Brackets

**Get here:** One-shot: row 4 ring key on the left, or row 4 2nd-from-right. Combo `R` then `C` (in that order), or 8+9 on Numpad.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Del** | **🔒**<br><sub>lock</sub> | · | **{**<br>▾&lt; | **}**<br>▾&gt; | **+** |  |  |  | **+** | **{**<br>▾&lt; | **}**<br>▾&gt; | · | **🔒**<br><sub>lock</sub> | **Del** |
| **⌫** | **&lt;** | **&gt;** | **(** | **)** | **-** |  |  |  | **-** | **(**<br>▾{ | **)**<br>▾} | **&lt;** | **&gt;** | **⌫** |
| · | **{** | **}** | **\[** | **\]** | **#**<br>▾Esc |  |  |  | **#**<br>▾Esc | **\[** | **\]** | **{** | **}** | · |
| **→Base** | · | · | · | · | · | · |  | ▽ ▾Num | **→Base** | · | **&gt;**<br>▾&lt; | · | · | · |
|  |  |  |  | ▽ Fn | ▽ Sym | **Space**<br>▾⌘ |  | ▽ Enter | ▽ Shift | · |  |  |  |  |

**LEDs**

- 🟦 **teal** `#08a6c2` — `🔒` `{` `}` `+` `+` `{` `}` `🔒` `<` `>` `(` `)` `-` `-` `(` `)` `<` `>` `{` `}` `[` `]` `#` `#` `[` `]` `{` `}` `>`
- 🟦 **blue** `#006cff` — `→Base` `→Base`

**Notes**

- Pairs read left→right: `< >`, `( )`, `{ }`, `[ ]`.
- Hold `{ }` for `< >`; on the right, hold `( )` for `{ }`.
- Inner keys: `+`, `-`, `#` (hold Esc).

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="function-keys"></a>

## 11. Function Keys

**Get here:** Double-tap & hold the far-left row-3 key or the Num key (right hand, row 4, first key). One-shot from Shift (far left, row 3). Combo `;`+`P`.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| · | **⇧F6** | **F8** | **F7** | **F9** | **F10** |  |  |  | ▽ F | **F20** | **F21** | **F22** | **F23** | ▽ / |
| · | **▾⇧**<br>²▾⌥ | **F4**<br>▾⌃ | **F5**<br>▾⌥ | **F6**<br>▾⌘<br>²▾⌘F6 | **F11** |  |  |  | ▽ D | **F17**<br>▾⌘ | **F18**<br>▾⌥ | **F19**<br>▾⌃ | **F24**<br>▾⇧ | ▽ - |
| ▽ ▾Num | **F12** | **F1** | **F2** | **F3** | **F12**<br>▾Esc |  |  |  | **Esc** | **F13** | **F14** | **F15** | **F16** | ▽ ▾Arrows |
| **→Base**<br>▾→Media | **⇧** | · | · | · | **→Base**<br>▾⌘ | ▽ Enter |  | ▽ ▾Num | **→Base**<br>▾⌘ | · | · | · | ▽ Brkt | ▽ Sym |
|  |  |  |  | **⌥** | ▽ Sym | **▾⇧**<br>²▾⌃ |  | ▽ Enter | ▽ Shift | · |  |  |  |  |

**LEDs**

- 🟨 **yellow** `#ffe400` — `⇧F6` `F12`
- 🟦 **teal** `#00eaff` — `F8` `F7` `F9` `F10` `F20` `F21` `F22` `F23` `F4` `F5` `F6` `F11` `F17` `F18` `F19` `F24` `F1` `F2` `F3` `F12` `F13` `F16`
- ⬜ **pale mint** `#c2fce7` — `▾⇧` `⇧`
- 🟨 **yellow** `#eaff00` — `F14` `F15`
- 🟦 **blue** `#006cff` — `→Base` `→Base` `→Base`

**Notes**

- Left: F1–F12 (home row holds mods); right: F13–F24.
- F6 key: hold ⌘, double-tap & hold ⌘F6. F12 (inner): hold Esc.
- Left thumbs: ⌥, and a key that is ⇧ on hold / ⌃ on double-tap & hold.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="shortcuts"></a>

## 12. Shortcuts

**Get here:** Double-tap & hold the left middle thumb (Enter) or Space.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| · | · | **⌘T**<br>▾⇧⌘T | **⌘P** | **⌘R** | **⌘H**<br><sub>Hide app</sub> |  |  |  | · | · | · | · | · | · |
| **⌘W**<br><sub>Close</sub> | **⌘A**<br><sub>Select all</sub> | **⌃L** | **⌃C** | **⌘D** | **⇧⌘D** |  |  |  | · | · | · | · | · | · |
| · | **⌘Z**<br>▾⇧⌘Z | **⌘B**<br><sub>Bold</sub> | **⌘U**<br><sub>Underline</sub> | **⌘I**<br><sub>Italic</sub> | **Sel**<br><sub>word</sub> |  |  |  | · | · | · | · | · | · |
| **→Base**<br>▾→Media | · | · | **Sel**<br><sub>line ↑</sub> | **Sel**<br><sub>line ↓</sub> | **Sel**<br><sub>word ←</sub> | · |  | · | · | · | · | · | · | · |
|  |  |  |  | · | ▽ Sym | ▽ Space |  | · | · | · |  |  |  |  |

**LEDs**

- 🟥 **pink** `#cc1e8c` — `⌘R` `⌘A` `⌃L` `⌃C` `⌘Z` `⌘B` `⌘U` `⌘I`
- 🟦 **blue** `#006cff` — `→Base`

**Notes**

- macOS shortcuts. New tab key: hold to reopen a closed tab. Undo key: hold to redo.
- **Sel** keys come from the Select Word module: press again to extend the selection.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

# Combos

Press the keys of a combo at the same time.

- Press the keys together: all within **35 ms** of the first one.
- Base-layer combos only fire after a short pause (**150 ms**) since your last key, so rolls like *cr* in “create” stay letters. Pause a beat, then chord.
- Combos fire in any order unless the description says otherwise.
- Each combo only works on its own layer (Base unless listed), never on Qwerty or Gaming.

| Keys | Does | Layer | Where (fingers) | Notes |
|---|---|---|---|---|
| `Q` + `J` | **⌘/** | Base | L bottom ring, L bottom middle | Cmd+/ (toggle comment in most editors) |
| `K` + `M` | **Caps Word** | Base | L bottom index, R bottom index | Types CAPITALS until the next space or non-word key. Uses both hands. |
| `R` + `C` | **Brkt (one-shot)** | Base | R top ring, R top middle | One-shot [Brackets](#brackets) layer. Order matters: press R first, then C. |
| `G` + `R` | **Sym (one-shot)** | Base | R top index, R top ring | One-shot [Symbols](#symbols) layer (skips over C) |
| `;` + `P` | **Fn (one-shot)** | Base | L bottom pinky, L top index | One-shot [Function Keys](#function-keys) layer |
| `G` + `C` | **Sym (one-shot)** | Base | R top index, R top middle | One-shot [Symbols](#symbols) layer |
| `G` + `L` | **Arrows on** | Base | R top index, R top pinky | Toggles [Arrows](#arrows) on until you turn it off |
| `Home` + `🔒` | **Arrows off** | Arrows | R top index, R top pinky | Same physical keys as G+L; turns toggled [Arrows](#arrows) back off. The left-hand Home+🔒 pair works too. |
| `W` + `Z` | **Num (one-shot)** | Base | R bottom middle, R bottom pinky | One-shot [Numpad](#numpad) layer |
| `8` + `9` | **Brkt (one-shot)** | Num | R top middle, R top ring | One-shot [Brackets](#brackets) from the numpad. Uses the right-hand 8 and 9 (left 8 + right 9 also counts). |

### Where they sit

Base layer, combo keys marked with the combo's letter:

```
 →Left     '       ,       .      P·e      Y          F     G·dfg    C·cf    R·cd    L·g      /
   ⌫       A       O       E       U       I          D       H       T       N       S       -
  ▾Num    ;·e     Q·a     J·a     K·b      X          B      M·b     W·h      V      Z·h    ▾Arro

  a: Q + J    → ⌘/
  b: K + M    → Caps Word
  c: R + C    → Brkt (one-shot)
  d: G + R    → Sym (one-shot)
  e: ; + P    → Fn (one-shot)
  f: G + C    → Sym (one-shot)
  g: G + L    → Arrows on
  h: W + Z    → Num (one-shot)
```

