# Iris CE — Programmer Dvorak HRM cheat sheet

Generated from `keymap.c`. Sheets: **[Overview](#overview)**, **[Layers](#layers)**, **[Combos](#combos)** and **[Notes](#notes)**.

## How to read a key

| Mark | Meaning |
|---|---|
| **A** | tap (the big / bold label) |
| ▾X | hold |
| ²X | double-tap |
| ²▾X | double-tap, then hold |
| ³X | triple-tap |
| 4×🔒 | tap 4× to lock that layer (tap once to unlock) |
| →Layer | switch to that layer (stays) |
| ▾Layer | that layer while held |
| <sub>one-shot</sub> | applies to the next key only |
| ▽ | transparent: same as the Base key |
| · | does nothing |
| 🔒 | Layer Lock |
| ⌃ ⌥ ⇧ ⌘ | Ctrl Opt Shift Cmd |

Thumb row: left keys are outer → inner, right keys are inner → outer. The extra row-4 key next to the thumbs sits in the empty middle columns.

## General notes

1. **Tap vs hold** — A hold is longer than **224 ms** (175 ms on the Space/Enter thumb keys, so those must be held or double-tapped a bit quicker).
2. **Home row mods** — Quick same-hand rolls type letters; hold the mod past **224 ms** first and it works with either hand. Holding a mod and tapping an other-hand key counts as the mod even if quick. Details in **Notes**.
3. **One-shot keys** — One-shot layers and mods affect only the next key and time out after **3 s**. Tap **3×** to lock (once more to unlock). Details in **Notes**.
4. **Layer Lock 🔒** — Press while a held layer is on to keep it on after you let go. Press again to unlock.
5. **Layer timeouts** — Layers you switch to, toggle or lock turn off when no key is pressed for a while (60 s: Media, Numpad, Arrows, Symbols, Brackets, Function Keys, Shortcuts). Details in **Notes**.
6. **Sticky home row mods** — Hold a home-row mod alone, let go, and it applies to the next key: hold `U`, release, tap `H` → ⌘H. Details in **Notes**.
7. **Hyper / Meh** — Hyper = ⌃⌥⇧⌘, Meh = ⌃⌥⇧. Handy for global app shortcuts.
8. **Tap dances** — Tapping a tap-dance key 3+ times quickly repeats its tap key (e.g. `///`). They decide tap vs hold differently from home row mods; see **Notes**.
9. **Media key** — The bottom-left Media key is momentary on hold; tap it **3×** to toggle Media on.
10. **LEDs** — Lit layers show per-key colours on both halves; Base and Shift run the normal RGB effect. LEDs time out after **60 s** idle. **💡** (Media layer, right outer column, home row) turns all LEDs off or on; it's remembered after unplugging.

## Layer map

| Layer | LEDs | How to get there |
|---|---|---|
| [Dvorak (base)](#dvorak) | RGB effect | Default layer. Most other layers have a **→Base** key (often bottom-left) to come back. |
| [Shift](#shift) | RGB effect | Hold Space (left inner thumb) or Enter (right inner thumb), or tap the one-shot **Shift** key (right middle thumb). |
| [Left Hand](#left-hand) | 🟦 teal | Tap **→Left Hand** (left outer column, top row) on Base or Media. |
| [QWERTY](#qwerty) | 🟧 orange | Tap **→Qwerty** on Media (left outer column, home row). |
| [Gaming QWERTY](#gaming-qwerty) | 🟥 red | Tap **→Game** on Media (left outer column, bottom row). |
| [Media](#media) | 🟦 blue | Hold the bottom-left key on Base (tap it 3× to lock), double-tap Enter (the key above the left thumbs), or hold the **→Base** key on most layers. |
| [Numpad](#numpad) | 🟪 purple | Hold a Num key (left outer column, bottom row / the key above the right thumbs). Combo `W`+`Z` or `;`+`J` = one-shot. Press 🔒 to keep it on. |
| [Arrows](#arrows) | 🟩 pale lime | Hold `/` (left pinky column, row 4) or the Arrows key (right outer column, bottom row). To make it stick: combo Home+End on Arrows (either hand), `G`+`L` or `P`+`'` on Base, or double-tap the Num key (the key above the right thumbs). |
| [Symbols](#symbols) | 🟦 teal | One-shot key (left middle thumb / right outer column, row 4). Combo `G`+`C`, `G`+`R` or `P`+`.`. |
| [Brackets](#brackets) | 🟦 teal | One-shot key (left ring column, row 4 / right pinky column, row 4). Combo `R` then `C`, or `,` then `.` (in that order), or 8+9 on Numpad. |
| [Function Keys](#function-keys) | 🟦 teal | Double-tap & hold a Num key (left outer column, bottom row / the key above the right thumbs). One-shot key on Base (left outer thumb) or Shift (left outer column, bottom row). Combo `;`+`P`. |
| [Shortcuts](#shortcuts) | 🟥 pink | Double-tap & hold Enter (the key above the left thumbs) or Space (left inner thumb). |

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
→Base ▾Arro   ▽     ▽     ·     ▽     ▽       ▽     ·     ·     ·     ·     ▽     ▽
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
→Base ▾Arro   ▽     ▽     ⌥     ⌘     ▽       ▽     ⌘     ⌥     ⌃     ·     ▽     ▽
                          ▽   Enter Space   Enter   ▽   ▾Arro
```

**4. [Gaming QWERTY](#gaming-qwerty)** — Media → →Game

```
 Del    Q     W     E     R     T                   Y     U     I     O     P     \
  ⌫     A     S     D     F     G                   H     J     K     L     ;     '
  ⇧     Z     X     C     V     B                   N     M     ,     .     /     ⇧
→Base   ▽     ▽     ▽     ⌥     ⌘     ▽       ▽     ⌘     ⌥     ⌃     ·     ▽     ▽
                          ▽   Enter Space     ▽     ▽   ▾Arro
```

**5. [Media](#media)** — Hold bottom-left (3× lock)

```
→Left   ·    Vol−  Mute  Vol+  LED+                 ·     ·     ·     ·     ·    BOOT
→Qwer   ·     ⏮     ⏯     ⏭     ·                   ·     ·     ·     ·     ·     💡
→Game   ·     ⌘-    ·    ⇧⌘=   LED−                 ·     ·     ·     ·     ·     ⏱
  ▽     ·     ·     ·     ·     ·     ·       ·     ·     ·     ·     ·     ·     ·
                          ▽     ·     ▽       ·     ·     ·
```

**6. [Numpad](#numpad)** — Hold a Num key · W+Z

```
 Del    🔒     7     8     9     ·                   ·     7     8     9     🔒    Del
  ·     0     4     5     6    Sym                 Sym    4     5     6     0     ⌫
  ▽     ,     1     2     3     #                   #     1     2     3     ,     ·
→Base   ·    Brkt   ,     0     ▽     ▽       ▽     ·     0     ,    Brkt   ·     ·
                          ▽     ▽     ▽       ▽     ▽     ·
```

**7. [Arrows](#arrows)** — Hold / (row 4) or far-right row 3 · G+L

```
 Del   PgUp  Home   ↑    End   Sel                 Sel   Home   ↑    End   PgUp  Del
  ⌫     ⌥     ←     ↓     →    Sel                 Sel    ←     ↓     →     ⌥     ⌫
  ·    PgDn  Sel   Esc   Sel    ·                   ·    Sel   Esc   Sel   PgDn   ▽
→Base   ▽     ⇧     ▽    Brkt   ⌘   Enter   Space   ⌘    Brkt   ⌘C    ⇧    Sym    ·
                          ·     ▽   Space   Enter   ⌥     ·
```

**8. [Symbols](#symbols)** — One-shot Sym key · G+C / G+R

```
  /     ^     ~     #     *     %                   %     &     |     *     ^     ▽
  |     &     @     !     =     $                   $     ?     !     =     ~     ▽
  _     +     -     `     ?     /                   \     #     `     @     /     ?
→Base   ·     ·     ·     ·     ·     ▽       ▽     `     ·     +     -     ·     ·
                          ▽   Enter   ▽     Enter Space   ·
```

**9. [Brackets](#brackets)** — One-shot Brkt key · R→C

```
 Del    🔒     ·     {     }     +                   +     {     }     ·     🔒    Del
  ⌫     <     >     (     )     -                   -     (     )     <     >     ⌫
  ·     {     }     [     ]     #                   #     [     ]     {     }     ·
→Base   ·     ·     ·     ·     ·     ·       ▽   →Base   ·     >     ·     ·     ·
                          ▽     ▽   Space     ▽     ▽     ·
```

**10. [Function Keys](#function-keys)** — 2×▾ a Num key · ;+P

```
  ·    ⇧F6    F8    F7    F9   F10                  ▽    F20   F21   F22   F23    ▽
  ·     ▾⇧    F4    F5    F6   F11                  ▽    F17   F18   F19   F24    ▽
  ▽    F12    F1    F2    F3   F12                 Esc   F13   F14   F15   F16    ▽
→Base   ⇧     ·     ·     ·   →Base   ▽       ▽   →Base   ·     ·     ·     ▽     ▽
                          ⌥     ▽     ▾⇧      ▽     ▽     ·
```

**11. [Shortcuts](#shortcuts)** — 2×▾ Enter (above left thumbs) or Space

```
  ·     ·     ⌘T    ⌘P    ⌘R    ⌘H                  ·     ·     ·     ·     ·     ·
  ⌘W    ⌘A    ⌃L    ⌃C    ⌘D   ⇧⌘D                  ·     ·     ·     ·     ·     ·
  ·     ⌘Z    ⌘B    ⌘U    ⌘I    ·                   ·     ·     ·     ·     ·     ·
→Base   ·     ·     ·     ·     ·     ·       ·     ·     ·     ·     ·     ·     ·
                          ·     ▽     ▽       ·     ·     ·
```

---

# Layers

<a id="dvorak"></a>

## 0. Dvorak (base)

**Get here:** Default layer. Most other layers have a **→Base** key (often bottom-left) to come back.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **→Left** | **'**<br>+P🔒 | **,** | **.** | **P**<br>+'🔒 | **Y** |  |  |  | **F** | **G**<br>+L🔒 | **C** | **R** | **L**<br>+G🔒 | **/**<br>▾\\ |
| **⌫** | **A**<br>▾⇧ | **O**<br>▾⌃ | **E**<br>▾⌥ | **U**<br>▾⌘ | **I**<br>▾Hyper |  |  |  | **D**<br>▾Meh | **H**<br>▾⌘ | **T**<br>▾⌥ | **N**<br>▾⌃ | **S**<br>▾⇧ | **-**<br>▾\_ |
| **▾Num**<br>²▾Fn | **;** | **Q**<br>▾Esc | **J** | **K**<br>▾Tab | **X** |  |  |  | **B** | **M**<br>▾Tab | **W** | **V**<br>▾Esc | **Z** | **▾Arrows**<br>²▾Arrows |
| **Media**<br><sub>3× lock</sub> | **/**<br>▾Arrows<br>²▾Arrows | **Brkt**<br><sub>one-shot</sub> | **⌘C**<br>▾⌘X<br>²⌘V<br>²▾⌘Z | · | **⌘S**<br>▾⌘H<br>²⌘Z<br>²▾⇧⌘Z | **Enter**<br>▾Enter<br>²→Media<br>²▾Shortcut |  | **▾Num**<br>²→Arrows<br>²▾Fn | · | · | · | · | **Brkt**<br><sub>one-shot</sub> | **Sym**<br><sub>one-shot</sub> |
|  |  |  |  | **Fn**<br><sub>one-shot</sub> | **Sym**<br><sub>one-shot</sub> | **Space**<br>▾Shift<br>²▾Shortcut |  | **Enter**<br>▾Shift | **Shift**<br>▾Shift<br>²Space<br>²▾Space<br>³Space+Shift<br>4×🔒 | · |  |  |  |  |

_LEDs: normal RGB effect (no per-key colours)._

**Notes**

- Home row mods: `A O E U I` = ⇧ ⌃ ⌥ ⌘ Hyper, `D H T N S` = Meh ⌘ ⌥ ⌃ ⇧. Quick same-hand rolls type letters; see **Notes**.
- Space (left inner thumb): hold = [Shift](#shift) layer, double-tap & hold = [Shortcuts](#shortcuts).
- Enter (the key above the left thumbs): double-tap = →Media, double-tap & hold = [Shortcuts](#shortcuts).
- Num key (the key above the right thumbs): hold = [Numpad](#numpad), double-tap = →Arrows, double-tap & hold = [Function Keys](#function-keys). The other Num key (left outer column, bottom row) holds the same two layers.
- One-shot [Function Keys](#function-keys) on the left outer thumb, one-shot [Symbols](#symbols) on the left middle thumb.
- Enter (right inner thumb): hold = [Shift](#shift) layer.
- One-shot Shift (right middle thumb): tap = one-shot [Shift](#shift) for the next key, hold = [Shift](#shift) layer, double-tap = Space, triple-tap = Space then one-shot Shift (for `. The`), tap **4×** = lock [Shift](#shift) like Caps Lock (tap once to unlock).
- Hold for [Arrows](#arrows): `/` (left pinky column, row 4) or the Arrows key (right outer column, bottom row).
- Clipboard key: tap Copy, hold Cut, double-tap Paste, double-tap & hold Undo.
- Save key: tap Save, hold ⌘H, double-tap Undo, double-tap & hold Redo.
- This is the only layer where most combos work — see the Combos sheet.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="shift"></a>

## 1. Shift

**Get here:** Hold Space (left inner thumb) or Enter (right inner thumb), or tap the one-shot **Shift** key (right middle thumb).

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **⇧Tab**<br><sub>Back-tab</sub> | **"** | **&lt;** | **&gt;** | **P** | **Y** |  |  |  | **F** | **G** | **C** | **R** | **L** | **\\** |
| **Del** | **A**<br>▾⇧ | **O**<br>▾⌃ | **E**<br>▾⌥ | **U**<br>▾⌘ | **I** |  |  |  | **D** | **H**<br>▾⌘ | **T**<br>▾⌥ | **N**<br>▾⌃ | **S**<br>▾⇧ | ▽ - |
| **Fn**<br><sub>one-shot</sub> | **:** | **Q** | **J** | **K** | **X** |  |  |  | **B** | **M** | **W** | **V** | **Z** | ▽ ▾Arrows |
| **→Base** | **▾Arrows** | ▽ Brkt | ▽ ⌘C | · | ▽ ⌘S | ▽ Enter |  | ▽ ▾Num | · | · | · | · | ▽ Brkt | ▽ Sym |
|  |  |  |  | ▽ Fn | ▽ Sym | ▽ Space |  | ▽ Enter | ▽ Shift | · |  |  |  |  |

_LEDs: normal RGB effect (no per-key colours)._

**Notes**

- Letters come out capitalised; home row still holds mods (tap = capital, hold = mod).
- Top row gives `" < >` and `\`; `;` becomes `:`.
- Far left: ⇧Tab, Del, one-shot Fn; **▾Arrows** (tap sticky ⇧ there to select).

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="left-hand"></a>

## 2. Left Hand

**Get here:** Tap **→Left Hand** (left outer column, top row) on Base or Media.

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

**Get here:** Tap **→Qwerty** on Media (left outer column, home row).

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Del** | **Q** | **W** | **E** | **R** | **T** |  |  |  | **Y** | **U** | **I** | **O** | **P** | **\\** |
| **⌫** | **A**<br>²▾⇧ | **S**<br>²▾⌃ | **D**<br>²▾⌥ | **F**<br>²▾⌘ | **G** |  |  |  | **H** | **J**<br>▾⌘ | **K**<br>▾⌥ | **L**<br>▾⌃ | **;**<br>▾⇧ | **'** |
| **⇧** | **Z** | **X** | **C** | **V** | **B** |  |  |  | **N** | **M** | **,** | **.** | **/** | **⇧** |
| **→Base**<br>▾→Media | **▾Arrows**<br>²▾Arrows | ▽ Brkt | ▽ ⌘C | **⌥**<br><sub>one-shot</sub> | **⌘**<br><sub>one-shot</sub> | ▽ Enter |  | ▽ ▾Num | **⌘**<br><sub>one-shot</sub> | **⌥**<br><sub>one-shot</sub> | **⌃**<br><sub>one-shot</sub> | · | ▽ Brkt | ▽ Sym |
|  |  |  |  | ▽ Fn | **Enter**<br>▾Tab | **Space**<br>▾⇧ |  | **Enter**<br>▾⇧ | ▽ Shift | **▾Arrows**<br>²▾Arrows |  |  |  |  |

**LEDs**

- 🟧 **orange** `#ff9000` — `Del` `Q` `W` `E` `R` `T` `Y` `U` `I` `O` `P` `\` `⌫` `A` `S` `D` `F` `G` `H` `J` `K` `L` `;` `'` `⇧` `Z` `X` `C` `V` `B` `N` `M` `,` `.` `/` `⇧` `▾Arrows` `Brkt` `⌘C` `⌥` `⌘` `Enter` `▾Num` `⌘` `⌥` `⌃` `Brkt` `Sym` `Fn` `Enter` `Space` `Enter` `Shift` `▾Arrows`
- 🟦 **blue** `#006cff` — `→Base`

**Notes**

- Left home row mods need a **double-tap & hold** (single hold does nothing) so QWERTY typing stays safe; right home row mods are normal holds.
- Bottom row: one-shot ⌥ ⌘ on the left and ⌘ ⌥ on the right, same spots as [Gaming QWERTY](#gaming-qwerty).
- Right outer thumb: hold = [Arrows](#arrows) (as on [Gaming QWERTY](#gaming-qwerty)).
- Leave with the bottom-left key: tap → Base, hold → Media.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="gaming-qwerty"></a>

## 4. Gaming QWERTY

**Get here:** Tap **→Game** on Media (left outer column, bottom row).

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Del** | **Q** | **W** | **E** | **R** | **T** |  |  |  | **Y** | **U** | **I** | **O** | **P** | **\\** |
| **⌫** | **A** | **S** | **D** | **F** | **G** |  |  |  | **H** | **J** | **K** | **L** | **;** | **'** |
| **⇧** | **Z** | **X** | **C** | **V** | **B** |  |  |  | **N** | **M** | **,** | **.** | **/** | **⇧** |
| **→Base**<br>▾→Media | ▽ / | ▽ Brkt | ▽ ⌘C | **⌥**<br><sub>one-shot</sub> | **⌘**<br><sub>one-shot</sub> | ▽ Enter |  | ▽ ▾Num | **⌘**<br><sub>one-shot</sub> | **⌥**<br><sub>one-shot</sub> | **⌃**<br><sub>one-shot</sub> | · | ▽ Brkt | ▽ Sym |
|  |  |  |  | ▽ Fn | **Enter**<br>²▾Num | **Space** |  | ▽ Enter | ▽ Shift | **▾Arrows**<br>²▾Arrows |  |  |  |  |

**LEDs**

- 🟥 **red** `#ff0000` — `Del` `Q` `W` `E` `R` `T` `Y` `U` `I` `O` `P` `\` `⌫` `A` `S` `D` `F` `G` `H` `J` `K` `L` `;` `'` `⇧` `Z` `X` `C` `V` `B` `N` `M` `,` `.` `/` `⇧` `/` `Brkt` `⌘C` `⌥` `⌘` `Enter` `▾Num` `⌘` `⌥` `⌃` `Brkt` `Sym` `Fn` `Enter` `Space` `Enter` `Shift` `▾Arrows`
- 🟦 **blue** `#006cff` — `→Base`

**Notes**

- No home row mods, no combos — every key is instant.
- Left middle thumb: tap Enter, double-tap & hold = [Numpad](#numpad).
- Right outer thumb: hold = [Arrows](#arrows).
- ⇧ at both ends of the Z row (the right one is Left Shift too). Bottom row: one-shot ⌥ ⌘ on the left and ⌘ ⌥ on the right.
- Leave with the bottom-left key: tap → Base, hold → Media.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="media"></a>

## 5. Media

**Get here:** Hold the bottom-left key on Base (tap it 3× to lock), double-tap Enter (the key above the left thumbs), or hold the **→Base** key on most layers.

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **→Left** | · | **Vol−** | **Mute** | **Vol+** | **LED+** |  |  |  | · | · | · | · | · | ⚠️ **BOOT**<br><sub>bootloader</sub> |
| **→Qwerty** | · | **⏮** | **⏯** | **⏭** | · |  |  |  | · | · | · | · | · | **💡**<br><sub>on/off</sub> |
| **→Game** | · | **⌘-**<br><sub>Zoom out</sub> | · | **⇧⌘=**<br><sub>Zoom in</sub> | **LED−** |  |  |  | · | · | · | · | · | **⏱**<br><sub>on/off</sub> |
| ▽ Media | · | · | · | · | · | · |  | · | · | · | · | · | · | · |
|  |  |  |  | ▽ Fn | · | ▽ Space |  | · | · | · |  |  |  |  |

**LEDs**

- 🟦 **blue** `#006cff` — `→Left` `→Qwerty` `→Game`
- 🟪 **purple** `#4800ff` — `Vol−`
- 🟪 **dim purple** `#1e008d` — `Mute`
- 🟦 **blue** `#004eff` — `Vol+`
- 🟨 **yellow** `#ffea00` — `LED+` `💡` `LED−`
- 🟥 **red** `#ff1f1f` — `BOOT`
- 🟥 **pink** `#ff007e` — `⏮` `⏯` `⏭`
- 🟧 **orange** `#ffb369` — `⌘-` `⇧⌘=`

**Notes**

- Leave with the bottom-left Media key (it unlocks Media and drops you back on Base), or wait out the idle timeout.
- Left column switches layouts: Left Hand, Qwerty, Gaming.
- **BOOT** (top-right) puts the board in flashing mode — it will stop typing until reflashed or unplugged.
- LED+/LED− change backlight brightness; 💡 turns all LEDs off and back on.
- **⏱** (right outer column, bottom row) turns layer idle timeouts on/off; see **Notes**.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="numpad"></a>

## 6. Numpad

**Get here:** Hold a Num key (left outer column, bottom row / the key above the right thumbs). Combo `W`+`Z` or `;`+`J` = one-shot. Press 🔒 to keep it on.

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
- Combo: 8 + 9 (either hand) = one-shot Brackets.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="arrows"></a>

## 7. Arrows

**Get here:** Hold `/` (left pinky column, row 4) or the Arrows key (right outer column, bottom row). To make it stick: combo Home+End on Arrows (either hand), `G`+`L` or `P`+`'` on Base, or double-tap the Num key (the key above the right thumbs).

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Del** | **PgUp** | **Home**<br>▾⌥←<br>²⌘←<br>+End🔒 | **↑** | **End**<br>▾⌥→<br>²⌘→<br>+Home🔒 | **Sel**<br><sub>line ↑</sub> |  |  |  | **Sel**<br><sub>line ↑</sub> | **Home**<br>▾⌥←<br>²⌘←<br>+End🔒 | **↑** | **End**<br>▾⌥→<br>²⌘→<br>+Home🔒 | **PgUp** | **Del** |
| **⌫** | **⌥** | **←** | **↓** | **→** | **Sel**<br><sub>line ↓</sub> |  |  |  | **Sel**<br><sub>line ↓</sub> | **←** | **↓** | **→** | **⌥** | **⌫** |
| · | **PgDn** | **Sel**<br><sub>word ←</sub> | **Esc** | **Sel**<br><sub>word</sub> | · |  |  |  | · | **Sel**<br><sub>word ←</sub> | **Esc** | **Sel**<br><sub>word</sub> | **PgDn** | ▽ ▾Arrows |
| **→Base**<br>▾→Media | ▽ / | **⇧**<br><sub>sticky</sub> | ▽ ⌘C | **Brkt**<br><sub>one-shot</sub> | **⌘** | **Enter**<br>▾⌥ |  | **Space**<br>▾⌥ | **⌘** | **Brkt**<br><sub>one-shot</sub> | **⌘C**<br>▾⌘X<br>²⌘V<br>²▾⌘Z | **⇧**<br><sub>sticky</sub> | **Sym**<br><sub>one-shot</sub> | · |
|  |  |  |  | · | ▽ Sym | **Space**<br>▾⌘ |  | **Enter**<br>▾⌘ | **⌥** | · |  |  |  |  |

**LEDs**

- 🟩 **pale lime** `#e3fc97` — `PgUp` `Home` `End` `Sel` `Sel` `Home` `End` `PgUp` `Sel` `Sel` `PgDn` `Sel` `Sel` `Sel` `Sel` `PgDn`
- 🟩 **green** `#42ff00` — `↑` `↑` `←` `↓` `→` `←` `↓` `→`
- 🟩 **dim pale mint** `#538070` — `⌥` `⌥` `⌘` `Enter` `Space` `⌘` `Sym` `Space` `Enter` `⌥`
- 🟥 **red** `#dc2f2f` — `Esc` `Esc`
- 🟦 **blue** `#006cff` — `→Base`
- 🟩 **mint** `#00ffa8` — `⇧` `⇧`

**Notes**

- Built for one hand: every hand has the arrows (ring/middle/index), its own mods on the thumb and pinky, and the select keys around the arrows.
- Thumbs: ⌥ (word jumps) on the middle, Space / Enter with ⌘ on hold (line and document jumps) on the inner. ⌥ is on pinky home too. **Sticky ⇧** is on row 4 under the ring finger.
- **Sticky ⇧**: tap to keep Shift down so everything selects (arrows, ⌥/⌘ jumps, Home/End, clicks); tap again to stop. It turns off by itself when Arrows turns off. While it's on, the arrows light mint.
- Select keys: under ← and → select word backward / forward; inner column selects line up (top) / down (home). Press again to extend.
- Home/End: tap Home/End, hold ⌥←/⌥→, double-tap ⌘←/⌘→. PgUp/PgDn on the pinky, above and below ⌥.
- **Home+End** together (same hand) locks Arrows on, even mid-hold; press them again to unlock. The bottom-left corner key (tap → Base) also leaves. Inner row 4 is plain ⌘; next to it, toward the thumbs: Enter / hold ⌥ (left) and Space / hold ⌥ (right).

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

<a id="symbols"></a>

## 8. Symbols

**Get here:** One-shot key (left middle thumb / right outer column, row 4). Combo `G`+`C`, `G`+`R` or `P`+`.`.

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

## 9. Brackets

**Get here:** One-shot key (left ring column, row 4 / right pinky column, row 4). Combo `R` then `C`, or `,` then `.` (in that order), or 8+9 on Numpad.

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

## 10. Function Keys

**Get here:** Double-tap & hold a Num key (left outer column, bottom row / the key above the right thumbs). One-shot key on Base (left outer thumb) or Shift (left outer column, bottom row). Combo `;`+`P`.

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

## 11. Shortcuts

**Get here:** Double-tap & hold Enter (the key above the left thumbs) or Space (left inner thumb).

|  | pinky | ring | mid | index |  |  |   |  |  | index | mid | ring | pinky |  |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| · | · | **⌘T**<br>▾⇧⌘T | **⌘P** | **⌘R** | **⌘H**<br><sub>Hide app</sub> |  |  |  | · | · | · | · | · | · |
| **⌘W**<br><sub>Close</sub> | **⌘A**<br><sub>Select all</sub> | **⌃L** | **⌃C** | **⌘D** | **⇧⌘D** |  |  |  | · | · | · | · | · | · |
| · | **⌘Z**<br>▾⇧⌘Z | **⌘B**<br><sub>Bold</sub> | **⌘U**<br><sub>Underline</sub> | **⌘I**<br><sub>Italic</sub> | · |  |  |  | · | · | · | · | · | · |
| **→Base**<br>▾→Media | · | · | · | · | · | · |  | · | · | · | · | · | · | · |
|  |  |  |  | · | ▽ Sym | ▽ Space |  | · | · | · |  |  |  |  |

**LEDs**

- 🟥 **pink** `#cc1e8c` — `⌘R` `⌘A` `⌃L` `⌃C` `⌘Z` `⌘B` `⌘U` `⌘I`
- 🟦 **blue** `#006cff` — `→Base`

**Notes**

- macOS shortcuts. New tab key: hold to reopen a closed tab. Undo key: hold to redo.

[↑ top](#iris-ce--programmer-dvorak-hrm-cheat-sheet)

---

# Combos

Press the keys of a combo at the same time.

- Press the keys together: all within **35 ms** of the first one.
- Base-layer combos only fire after a short pause (**150 ms**) since your last key, so rolls like *cr* in “create” stay letters. Pause a beat, then chord.
- Combos fire in any order, except those written “X then Y”.
- Each combo only works on its own layer (Base unless listed), never on Qwerty or Gaming.

## Layers

One-shot: the layer applies to the next key only. Toggle: stays on until you turn it off.

| Does | Left hand | Right hand | Notes |
|---|---|---|---|
| **Symbols (one-shot)** | `P` + `.` | `G` + `C`<br>`G` + `R` (skips over C) | One-shot [Symbols](#symbols) layer. |
| **Brackets (one-shot)** | `,` then `.` | `R` then `C` | One-shot [Brackets](#brackets) layer. Order matters: outer key first (ring → middle finger). |
| **Arrows (toggle)** | `P` + `'` | `G` + `L` | Toggles [Arrows](#arrows) on until you turn it off. |
| **Numpad (one-shot)** | `;` + `J` (skips over Q) | `W` + `Z` | One-shot [Numpad](#numpad) layer. |
| **Function keys (one-shot)** | `;` + `P` | — | One-shot [Function Keys](#function-keys) layer. |

## Editing

| Does | Left hand | Right hand | Notes |
|---|---|---|---|
| **Delete word** | `J` + `K` (previous word ←) | `M` + `W` (next word →) | Left hand deletes the previous word, right hand the next one (⌥ on macOS, Ctrl elsewhere). Hold to repeat. |
| **Delete** | — | `B` + `M` | Forward Delete (⌦). Hold to repeat. |
| **Caps Word** | `K` + `M` | *(one key on each hand)* | Types CAPITALS until the next space or non-word key. Tapping `-` types `_` while it's on, so SNAKE_CASE_NAMES need no hold. |

## Shortcuts

| Does | Left hand | Right hand | Notes |
|---|---|---|---|
| **⌘/** | `Q` + `J` | `W` + `V` | Cmd+/ (toggle comment in most editors). |

## On other layers

These only work while their layer is on.

| Does | Left hand | Right hand | Notes |
|---|---|---|---|
| **Arrows lock** | `Home` + `End` | `Home` + `End` | Home+End: locks [Arrows](#arrows) on (even while holding it), or unlocks it. *Arrows layer.* |
| **Brackets (one-shot)** | `8` + `9` | `8` + `9` | One-shot [Brackets](#brackets) from the numpad: 8 + 9 on either hand (one 8 and the other side's 9 also works). *Num layer.* |

### Where they sit

Base layer, combo keys marked with the combo's letter:

```
 →Left    '·f     ,·d     .·ad   P·afj     Y          F     G·bcg    C·be    R·ce    L·g      /
   ⌫       A       O       E       U       I          D       H       T       N       S       -
  ▾Num    ;·hj    Q·o    J·hko    K·kn     X         B·m    M·lmn   W·ilp    V·p     Z·i    ▾Arro

  a: P + .    → Symbols (one-shot)
  b: G + C    → Symbols (one-shot)
  c: G + R    → Symbols (one-shot)
  d: , + .    → Brackets (one-shot)
  e: R + C    → Brackets (one-shot)
  f: P + '    → Arrows (toggle)
  g: G + L    → Arrows (toggle)
  h: ; + J    → Numpad (one-shot)
  i: W + Z    → Numpad (one-shot)
  j: ; + P    → Function keys (one-shot)
  k: J + K    → Delete word
  l: M + W    → Delete word
  m: B + M    → Delete
  n: K + M    → Caps Word
  o: Q + J    → ⌘/
  p: W + V    → ⌘/
```

---

# Notes

## Home row mods: letter or mod?

When you press a home-row key it starts out *undecided*. The first of these to happen decides whether it types its letter or acts as its mod, and it stays that way until you let go:

- **Typing fast (Flow Tap)**: pressed within **150 ms** of the previous typing key (letters, Space, `. , ; /`), it's the letter straight away and can't become a mod. This is skipped while ⌘, ⌃ or ⌥ is already held, so you can chain shortcuts.
- **Released quickly on its own**: let go within **224 ms** with nothing else pressed → the letter.
- **Held long enough**: still down after **224 ms** → the mod. From then on it works with *any* key, on either hand.
- **Another key on the same hand (Chordal Hold)**: the home-row key becomes its letter at once, then the other key types. This is what keeps rolls like `ue` or `th` from turning into shortcuts.
- **Another key on the other hand, released first (Permissive Hold)**: you tapped that key while still holding the home-row key → the mod, even if it was quick. `U` down, tap `C`, `U` up → ⌘C.
- **Another key on the other hand, home-row key released first**: an ordinary cross-hand roll → both letters.

Thumb keys, and the two row-4 keys next to the thumbs, count as either hand, so they act like the other hand: holding a home-row mod and tapping a thumb key gives the mod.

## Same-hand shortcuts

Chordal Hold only steps in while the key is undecided, i.e. during the first **224 ms**. A deliberate hold still works with one hand:

- **Pause first**: hold the mod, wait about a quarter of a second, then press the key. `U` held, pause, `A` → ⌘A.
- **Sticky**: hold the mod on its own for 224 ms to 1.5 s, let go, then tap the key. `U`, release, `A` → ⌘A.
- **Other hand**: use the mirrored mod on the other half (⌘ is `U` on the left, `H` on the right) and press the key normally.

## When it gets it wrong

- **Got a letter, wanted a mod**: you pressed the next key too soon on the same hand, or pressed the mod within 150 ms of typing. Pause a moment before the mod and after it.
- **Got a mod, wanted a letter**: you rested on a home-row key past 224 ms mid-word (slow roll), then pressed the next key. Let go of the previous key sooner.

## One-shot keys

- One-shot layers and mods affect only the next key. Unused ones time out after **3 s**.
- Tap **3×** to lock one on; tap once more to unlock. A locked one-shot layer then times out like any locked layer (see Layer timeouts), except Shift.
- The right middle thumb Shift key is the exception: it locks on **4×**, because 3× there means Space then one-shot Shift.

## Layer timeouts

- A layer you switch to, toggle on or lock (Layer Lock, or a one-shot tapped 3×) turns off when no key is pressed for a while (60 s: Media, Numpad, Arrows, Symbols, Brackets, Function Keys, Shortcuts).
- Holds and single one-shot taps work as normal; the timeout only affects layers that stay on.
- Base, Shift, Left Hand, Qwerty and Gaming never time out.
- **⏱ on/off** (Media layer, right outer column, bottom row) turns timeouts off for every layer but Media. Its LED shows green for on, red for off.

## Sticky home row mods

Hold a home-row mod on its own for longer than **224 ms** but under **1.5 s**, let go, and it becomes a one-shot mod for the next key: hold `U`, release, tap `H` → ⌘H.

- Pressing another key while holding works as a normal mod and arms nothing.
- Only mod-taps whose tap is a letter arm: the Dvorak home row (incl. Hyper/Meh on `I`/`D`) and the right-hand QWERTY mods. Thumb mod-taps, the left-hand QWERTY tap dances and the Shift layer's home row don't.
- Holds over 1.5 s don't arm, so ⌘-click with the mouse doesn't leave a stray one-shot ⌘ behind.
- An armed mod times out after **3 s** like other one-shots.

## Tap-dance keys

Some keys with hold or double-tap actions are *tap dances* (custom code) rather than QMK mod-taps, and they decide tap vs hold more simply:

- **Any** other key pressed before the hold kicks in, on either hand, makes it a tap. Chordal Hold, Permissive Hold and Flow Tap don't apply: to use the hold, wait until it's held, then press the next key.
- The hold kicks in after **224 ms** (**175 ms** on the Space/Enter thumb keys).
- The tap is only sent once the double-tap window has passed or another key interrupts, so these keys type a touch later than plain keys.
- Sticky home row mods don't apply to them.

Where you'll meet them: Space and Enter around the thumbs, the left-hand QWERTY home row (mods on double-tap & hold), most Numpad digits, Home/End on Arrows, and F6. The right inner thumb (Enter, hold Shift layer) is a real layer-tap instead, so a quick hold + letter there still gives a capital, whereas on the left Space thumb it types a space and then the letter.

## Hold-for-Esc/Tab keys

Permissive Hold also applies to the letter keys that hold Esc/Tab: holding `Q` and tapping a right-hand key sends Esc + key, not `q` + key.

