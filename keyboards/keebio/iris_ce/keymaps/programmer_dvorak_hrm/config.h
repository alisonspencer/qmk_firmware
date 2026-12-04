// Copyright 2026 Alison Spencer
// SPDX-License-Identifier: GPL-2.0-or-later

#undef DEBOUNCE
#define DEBOUNCE 5

#undef TAPPING_TERM
#define TAPPING_TERM 224

// Per-key tapping terms: get_tapping_term() in keymap.c uses this shorter term
// for the Enter/Space tap dances on the thumbs.
// https://docs.qmk.fm/tap_hold#tapping-term
#define TAPPING_TERM_PER_KEY
#define TAPPING_TERM_ENTER_SPACE 175

// Home row mod misfire protection. All three are core QMK (no extra code):
// https://docs.qmk.fm/tap_hold
//
// Chordal Hold: a tap-hold key pressed together with another key on the SAME
// hand is settled as a tap, so rolls like "a"+"o" type "ao" instead of Shift+O.
// Handedness is set by chordal_hold_layout in keymap.c.
// https://docs.qmk.fm/tap_hold#chordal-hold
#define CHORDAL_HOLD
// Permissive Hold: for OPPOSITE-hand chords (the case Chordal Hold leaves
// alone), hold the mod as soon as the other key is pressed and released while
// the tap-hold key is still down. Chordal Hold is designed to pair with this.
// Watch for: this also applies to the TH_* keys, e.g. holding TH_Q_ESC and
// tapping a right-hand key inside it gives Esc+key, not "q" + key.
// https://docs.qmk.fm/tap_hold#permissive-hold
#define PERMISSIVE_HOLD
// Flow Tap: a tap-hold key pressed within FLOW_TAP_TERM ms of the previous
// letter key always taps, so mods can't fire mid-word during fast typing.
// Which keys count as letters: is_flow_tap_key() in keymap.c.
// https://docs.qmk.fm/tap_hold#flow-tap
#define FLOW_TAP_TERM 150

// Combos: https://docs.qmk.fm/features/combo
// All keys of a combo must be pressed within COMBO_TERM ms (default 50).
#define COMBO_TERM 35
// Start the COMBO_TERM timer on the first key and don't extend it on later
// keys, so the whole chord really has to land within COMBO_TERM.
// https://docs.qmk.fm/features/combo#combo-strict-timer
#define COMBO_STRICT_TIMER
// Lets get_combo_must_press_in_order() in keymap.c pick combos that only fire
// when their keys are pressed in the order listed (e.g. R then C).
// https://docs.qmk.fm/features/combo#per-combo-timing-holding-tapping-and-key-press-order
#define COMBO_MUST_PRESS_IN_ORDER_PER_COMBO
// Not a QMK option: used by the typing-streak guard in keymap.c. Dvorak-layer
// combos only fire after a pause of at least this many ms since the last key.
// Watch for: a combo started right after typing (e.g. Caps Word straight after
// a space) gets blocked. Lower this if that happens; raise it if rolls still
// trigger combos.
#define COMBO_IDLE_MS 150

// Tap a one-shot key (OSL/OSM) this many times to lock it on.
#define ONESHOT_TAP_TOGGLE 3
// Not a QMK option: tap dances whose tap is a one-shot layer (TD_OSSFT_SPC)
// lock that layer after this many taps, instead of ONESHOT_TAP_TOGGLE. Must be
// above 3, since 3 taps there mean "double tap, then one-shot" (see
// dance_osl_taps() in keymap.c).
#define OSL_DANCE_LOCK_TAPS 4
// Tap a TT() key (e.g. TT(_MEDIA)) this many times to toggle its layer on
// (default 5). https://docs.qmk.fm/keycodes#layer-switching
#define TAPPING_TOGGLE 3

#undef ONESHOT_TIMEOUT
#define ONESHOT_TIMEOUT 3000

// Not a QMK option: used by the sticky home row mods in keymap.c (see
// update_sticky_hrm()). A home row mod held alone for longer than the tapping
// term but less than this many ms becomes a one-shot mod when released, e.g.
// hold U, let go, tap H -> Cmd+H. Longer holds don't arm, so a Cmd+click with
// the mouse doesn't leave a stray one-shot Cmd behind.
// Watch for: raise this if slow deliberate holds aren't sticking; lower it if
// you get stray mods after mod+click.
#define HRM_STICKY_MAX_MS 1500

#undef RGB_MATRIX_TIMEOUT
#define RGB_MATRIX_TIMEOUT 60000

#define USB_SUSPEND_WAKEUP_DELAY 0
#define LAYER_STATE_16BIT
#define COMBO_SHOULD_TRIGGER

// Not QMK options: per-layer idle timeouts, used by layer_timeout_task() in
// keymap.c. A layer you switched to (TO), toggled on (TG, TT tapped
// TAPPING_TOGGLE times), locked (QK_LLCK) or locked as a one-shot (OSL tapped
// ONESHOT_TAP_TOGGLE times) turns off after this many ms with no key pressed.
// Holds and plain one-shot taps are not affected. 0 = never time out.
// Every layer except Media can have its timeout switched off from the board
// with LYR_TMO (Media layer); Media always times out.
// These replace QMK's single LAYER_LOCK_IDLE_TIMEOUT, so don't define that too.
#define LAYER_TIMEOUT_MEDIA          60000
#define LAYER_TIMEOUT_NUMPAD         60000
#define LAYER_TIMEOUT_ARROWS         60000
#define LAYER_TIMEOUT_SHIFTED_ARROWS 60000
#define LAYER_TIMEOUT_SYMBOLS        60000
#define LAYER_TIMEOUT_BRACKETS       60000
#define LAYER_TIMEOUT_FUNCTION_KEYS  60000
#define LAYER_TIMEOUT_SHORTCUTS      60000

// Split RPC that sends the LYR_TMO on/off state to the other half, so its LED
// can show it whichever half has the USB cable.
#define SPLIT_TRANSACTION_IDS_USER LAYER_TIMEOUT_SYNC

// Base-layer animation (layers without an ledmap row show this). It is also
// forced in keyboard_post_init_user(), so a mode saved in EEPROM can't override it.
// To change it, pick any RGB_MATRIX_<NAME>, and remove its
// "#undef ENABLE_RGB_MATRIX_<NAME>" line below so it gets compiled in.
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_GRADIENT_LEFT_RIGHT
#define RGB_MATRIX_DEFAULT_SPD 6

#undef ENABLE_RGB_MATRIX_ALPHAS_MODS
#undef ENABLE_RGB_MATRIX_GRADIENT_UP_DOWN
// #undef ENABLE_RGB_MATRIX_GRADIENT_LEFT_RIGHT
#undef ENABLE_RGB_MATRIX_BREATHING
#undef ENABLE_RGB_MATRIX_BAND_SAT
#undef ENABLE_RGB_MATRIX_BAND_VAL
#undef ENABLE_RGB_MATRIX_BAND_PINWHEEL_SAT
#undef ENABLE_RGB_MATRIX_BAND_PINWHEEL_VAL
#undef ENABLE_RGB_MATRIX_BAND_SPIRAL_SAT
#undef ENABLE_RGB_MATRIX_BAND_SPIRAL_VAL
#undef ENABLE_RGB_MATRIX_CYCLE_ALL
#undef ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT
// iris default:
#undef ENABLE_RGB_MATRIX_CYCLE_UP_DOWN
#undef ENABLE_RGB_MATRIX_CYCLE_OUT_IN
#undef ENABLE_RGB_MATRIX_CYCLE_OUT_IN_DUAL
#undef ENABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON
#undef ENABLE_RGB_MATRIX_CYCLE_PINWHEEL
#undef ENABLE_RGB_MATRIX_CYCLE_SPIRAL
#undef ENABLE_RGB_MATRIX_DUAL_BEACON
#undef ENABLE_RGB_MATRIX_RAINBOW_BEACON
#undef ENABLE_RGB_MATRIX_RAINBOW_PINWHEELS
#undef ENABLE_RGB_MATRIX_FLOWER_BLOOMING
#undef ENABLE_RGB_MATRIX_RAINDROPS
#undef ENABLE_RGB_MATRIX_JELLYBEAN_RAINDROPS
#undef ENABLE_RGB_MATRIX_HUE_BREATHING
#undef ENABLE_RGB_MATRIX_HUE_PENDULUM
#undef ENABLE_RGB_MATRIX_HUE_WAVE
#undef ENABLE_RGB_MATRIX_PIXEL_FRACTAL
#undef ENABLE_RGB_MATRIX_PIXEL_FLOW
#undef ENABLE_RGB_MATRIX_PIXEL_RAIN
#undef ENABLE_RGB_MATRIX_TYPING_HEATMAP
#undef ENABLE_RGB_MATRIX_DIGITAL_RAIN
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_SIMPLE
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_WIDE
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTIWIDE
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_CROSS
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTICROSS
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_NEXUS
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTINEXUS
#undef ENABLE_RGB_MATRIX_SPLASH
#undef ENABLE_RGB_MATRIX_MULTISPLASH
#undef ENABLE_RGB_MATRIX_SOLID_SPLASH
#undef ENABLE_RGB_MATRIX_SOLID_MULTISPLASH
#undef ENABLE_RGB_MATRIX_STARLIGHT
#undef ENABLE_RGB_MATRIX_STARLIGHT_DUAL_HUE
#undef ENABLE_RGB_MATRIX_STARLIGHT_DUAL_SAT
#undef ENABLE_RGB_MATRIX_RIVERFLOW

// Sync the active layer to the right half so per-layer LEDs work on both sides.
#define SPLIT_LAYER_STATE_ENABLE

