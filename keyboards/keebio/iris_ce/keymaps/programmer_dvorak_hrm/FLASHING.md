# Iris CE: build & flash cheat sheet

Keymap `programmer_dvorak_hrm` on `keebio/iris_ce/rev1` (RP2040). Run every
command from the `qmk_firmware` folder.

## Key facts

- **Both halves get the same `.uf2` file.** Each half reads pin `GP4` to know
  whether it is the left or right half.
- **Flash both halves** every time. They talk to each other, so mismatched
  firmware can break things like layer colors on the right half.
- **Flashing is a file copy.** In bootloader mode a half shows up as a USB
  drive called `RPI-RP2`; copying the `.uf2` onto it flashes and reboots it.

## One-time setup

Set defaults so plain `qmk compile` / `qmk flash` work without `-kb`/`-km`:

```sh
qmk config user.keyboard=keebio/iris_ce/rev1 user.keymap=programmer_dvorak_hrm
```

On a fresh clone, fetch submodules (including the Select Word module):

```sh
qmk git-submodule
```

## Build

```sh
qmk compile -kb keebio/iris_ce/rev1 -km programmer_dvorak_hrm
```

Output: `keebio_iris_ce_rev1_programmer_dvorak_hrm.uf2` in the repo root.
For a from-scratch build, run `qmk clean` first.

## Flash (repeat for each half)

1. **Unplug USB**, then disconnect the cable between the halves. Never plug or
   unplug that cable while USB is connected.
2. Plug USB into **one** half.
3. Run:
   ```sh
   qmk flash -kb keebio/iris_ce/rev1 -km programmer_dvorak_hrm
   ```
4. Enter the bootloader (any one):
   - **Reset button:** hold the button on the back of the PCB for about 1 s,
     then let go.
   - **Bootmagic:** hold the half's outer top key (top-left on the left half,
     top-right on the right) while plugging in. *This also erases saved
     settings such as RGB brightness.*
   - **`QK_BOOT`:** top-right key on the Media layer. Reach Media by tapping
     the bottom-left key 3 times, or double-tap-hold Space. Only reboots the
     half plugged into USB.
5. `qmk flash` copies the file and the half reboots. A "disk not ejected
   properly" warning from macOS is normal.
6. Move USB to the other half and repeat steps 3 to 5.
7. Unplug USB, reconnect the halves, plug USB back in.

**Fallback:** drag the `.uf2` onto the `RPI-RP2` drive in Finder. It does the
same thing as `qmk flash`.

## Fix: `PermissionError: Operation not permitted: /Volumes/RPI-RP2/...`

macOS is blocking the terminal app from reading removable drives.

1. **To finish this flash right now:** drag the `.uf2` onto `RPI-RP2` in Finder.
2. **System Settings → Privacy & Security → Files & Folders.**
3. Find the app running `qmk` (CLion, Terminal, iTerm) and turn on
   **Removable Volumes**.
4. If the app isn't listed or the error persists, add it under
   **Privacy & Security → Full Disk Access** instead.
5. Quit and reopen that app, then run `qmk flash` again.

## Smoke test after flashing

- [ ] **Select Word:** on the Shortcuts layer, `SELWORD` selects a word and
      repeated taps extend it. Also try `SELLINE`, `SELWBAK`, `SELLUP`.
- [ ] **Combos:** typing "create", "program" and "grep" fast opens no layers.
      Pausing, then pressing C+R together on purpose opens Brackets.
- [ ] **Home-row mods:** fast rolls ("ao", "test") type letters. A home-row
      key held on one hand plus a key on the other gives the shortcut.
- [ ] **Space:** double-tap Space, then pause, types two spaces.
- [ ] **Gaming layer:** holding Space repeats Space; the bottom-left key goes
      back to Dvorak.
- [ ] **`TT(_MEDIA)`:** 3 taps locks the Media layer.

## Tuning knobs (`config.h`)

Rebuild and reflash both halves after changing any of these.

| Setting | Now | Change it if... |
| --- | --- | --- |
| `TAPPING_TERM` | 224 | Holds feel slow (lower) or taps turn into holds (raise). |
| `TAPPING_TERM_ENTER_SPACE` | 175 | Enter/Space holds or double taps are hard to hit (raise). |
| `FLOW_TAP_TERM` | 150 | Mods misfire mid-word (raise) or mods are hard to use right after typing (lower). |
| `COMBO_TERM` | 35 | Deliberate combos fail (raise) or rolls still trigger them (lower). |
| `COMBO_IDLE_MS` | 150 | Combos right after typing get blocked (lower) or rolls trigger them (raise). |
| `TAPPING_TOGGLE` | 3 | You want a different number of taps to lock `TT()` layers. |

Docs: [Tap-hold](https://docs.qmk.fm/tap_hold) ·
[Combos](https://docs.qmk.fm/features/combo) ·
[Select Word](https://getreuer.info/posts/keyboards/select-word)

## Updating the Select Word module

The module is a git submodule at `modules/getreuer`, pinned to one commit.

```sh
git submodule update --remote modules/getreuer   # pull the latest
qmk compile                                       # build and test
git add modules/getreuer && git commit -m "bump getreuer modules"
```
