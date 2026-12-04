// Copyright 2026 Alison Spencer
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "transactions.h"

enum layers {
  _DVORAK,
  _SHIFT,
  _LEFT_HAND,
  _QWERTY,
  _GAMING_QWERTY,
  _MEDIA,
  _NUMPAD,
  _ARROWS,
  _SYMBOLS,
  _BRACKETS,
  _FUNCTION_KEYS,
  _SHORTCUTS,
};

enum tap_dance_codes {
  DANCE_NUM_FN,
  DANCE_SLSH_ARROWS,
  DANCE_CLIPBOARD,
  DANCE_SAVE_UNDO,
  DANCE_SPC_SHIFT,
  DANCE_OSSFT_SPC,
  DANCE_ENT_SHORTCUTS,
  DANCE_ARROWS,
  DANCE_NUM_ARROWS,
  DANCE_A_S,
  DANCE_O_N,
  DANCE_E_T,
  DANCE_U_H,
  DANCE_SCLN_Z,
  DANCE_K_M,
  DANCE_X_B,
  DANCE_QW_A,
  DANCE_QW_S,
  DANCE_QW_D,
  DANCE_QW_F,
  DANCE_QW_ARROWS,
  DANCE_ENT_NUM,
  DANCE_7_LPRN,
  DANCE_9_RPRN,
  DANCE_0_DOT_L,
  DANCE_4_SLSH,
  DANCE_5_MINS_L,
  DANCE_6_ASTR,
  DANCE_HASH_ESC_L,
  DANCE_4_ASTR,
  DANCE_5_MINS_R,
  DANCE_6_SLSH,
  DANCE_0_DOT_R,
  DANCE_HASH_ESC_R,
  DANCE_SLSH_ESC,
  DANCE_ENT_L,
  DANCE_ENT_R,
  DANCE_SFT_ALT,
  DANCE_F6_GUI,
  DANCE_SFT_CTL,
  DANCE_HOME,
  DANCE_END,
  DANCE_SHOME,
  DANCE_SEND,
  DANCE_COUNT, // keep last: number of tap dances
};

enum custom_keycodes {
  LYR_TMO = SAFE_RANGE, // layer timeouts on/off, see layer_timeout_task()
  STKY_SFT,             // Arrows: sticky Shift (selecting) on/off, see sticky_shift_set()
  LED_TOG,              // all LEDs on/off, see toggle_leds()
  DEL_WBAK,             // delete previous word: Alt+Bksp on macOS/iOS, else Ctrl+Bksp
  DEL_WFWD,             // delete next word: Alt+Del on macOS/iOS, else Ctrl+Del
};

// Layer timeouts (see layer_timeout_task()): defined here because the LEDs
// and keyboard_post_init_user() use them before that code.
static bool layer_timeouts_on = true;
// Sticky Shift on the Arrows layer (see sticky_shift_set()); also read by the
// LEDs, and synced to the other half along with the layer timeout state.
static bool sticky_shift_on = false;
static void layer_timeout_init(void);
// User EEPROM bits (eeconfig_read_user()): LAYER_TIMEOUTS_OFF_BIT is 0x1.
#define LEDS_OFF_BIT 0x2

#define TD_NUM_FN         TD(DANCE_NUM_FN)
#define TD_SLSH_ARROWS    TD(DANCE_SLSH_ARROWS)
#define TD_CLIPBOARD      TD(DANCE_CLIPBOARD)
#define TD_SAVE_UNDO      TD(DANCE_SAVE_UNDO)
#define TD_SPC_SHIFT      TD(DANCE_SPC_SHIFT)
#define TD_OSSFT_SPC      TD(DANCE_OSSFT_SPC)
#define TD_ENT_SHORTCUTS  TD(DANCE_ENT_SHORTCUTS)
#define TD_ARROWS         TD(DANCE_ARROWS)
#define TD_NUM_ARROWS     TD(DANCE_NUM_ARROWS)
#define TD_A_S            TD(DANCE_A_S)
#define TD_O_N            TD(DANCE_O_N)
#define TD_E_T            TD(DANCE_E_T)
#define TD_U_H            TD(DANCE_U_H)
#define TD_SCLN_Z         TD(DANCE_SCLN_Z)
#define TD_K_M            TD(DANCE_K_M)
#define TD_X_B            TD(DANCE_X_B)
#define TD_QW_A           TD(DANCE_QW_A)
#define TD_QW_S           TD(DANCE_QW_S)
#define TD_QW_D           TD(DANCE_QW_D)
#define TD_QW_F           TD(DANCE_QW_F)
#define TD_QW_ARROWS      TD(DANCE_QW_ARROWS)
#define TD_ENT_NUM        TD(DANCE_ENT_NUM)
#define TD_7_LPRN         TD(DANCE_7_LPRN)
#define TD_9_RPRN         TD(DANCE_9_RPRN)
#define TD_0_DOT_L        TD(DANCE_0_DOT_L)
#define TD_4_SLSH         TD(DANCE_4_SLSH)
#define TD_5_MINS_L       TD(DANCE_5_MINS_L)
#define TD_6_ASTR         TD(DANCE_6_ASTR)
#define TD_HASH_ESC_L     TD(DANCE_HASH_ESC_L)
#define TD_4_ASTR         TD(DANCE_4_ASTR)
#define TD_5_MINS_R       TD(DANCE_5_MINS_R)
#define TD_6_SLSH         TD(DANCE_6_SLSH)
#define TD_0_DOT_R        TD(DANCE_0_DOT_R)
#define TD_HASH_ESC_R     TD(DANCE_HASH_ESC_R)
#define TD_SLSH_ESC       TD(DANCE_SLSH_ESC)
#define TD_ENT_L          TD(DANCE_ENT_L)
#define TD_ENT_R          TD(DANCE_ENT_R)
#define TD_SFT_ALT        TD(DANCE_SFT_ALT)
#define TD_F6_GUI         TD(DANCE_F6_GUI)
#define TD_SFT_CTL        TD(DANCE_SFT_CTL)
#define TD_HOME           TD(DANCE_HOME)
#define TD_END            TD(DANCE_END)
#define TD_SHOME          TD(DANCE_SHOME)
#define TD_SEND           TD(DANCE_SEND)

// Inner right thumb: tap Enter, hold Shift layer. A real layer-tap rather than a tap
// dance, so core's Permissive Hold applies: press it, tap a letter, release ->
// Shift+letter, even if done faster than the tapping term. (A tap dance
// settles as a tap whenever another key interrupts it, so a quick shift sent
// Enter.) Rolling off it (release it before the letter) still sends Enter.
#define LT_ENT_SHIFT      LT(_SHIFT, KC_ENTER)
// Middle right thumb (TD_OSSFT_SPC, a tap dance): tap one-shot Shift layer,
// hold Shift layer, double tap Space (double tap and hold to repeat Space),
// triple tap Space then one-shot Shift (". The"), tap OSL_DANCE_LOCK_TAPS (4)
// times to lock Shift, tap once to unlock.

// Tap/hold keys: TH_<tap>_<hold>. The LT() layer number is only a unique tag,
// it is not a layer -- the real tap/hold behaviour lives in the tap_holds table.
#define TH_Q_ESC          LT(2, KC_V)    // tap Q, hold Esc
#define TH_K_TAB          LT(5, KC_F10)  // tap K, hold TAB
#define TH_ESC_TAB        LT(5, KC_T)    // tap Esc, hold TAB
#define TH_SLSH_BSLS      LT(11, KC_7)   // tap SLASH, hold BSLS
#define TH_MINS_UNDS      LT(3, KC_T)    // tap MINUS, hold UNDS
#define TH_M_TAB          LT(10, KC_F2)  // tap M, hold TAB
#define TH_V_ESC          LT(6, KC_V)    // tap V, hold Esc
#define TH_CAP_A_LSFT     LT(3, KC_7)    // tap Shift+A, hold LShift
#define TH_CAP_O_LCTL     LT(6, KC_4)    // tap Shift+O, hold LCtrl
#define TH_CAP_E_LALT     LT(15, KC_S)   // tap Shift+E, hold LAlt
#define TH_CAP_U_LGUI     LT(6, KC_F17)  // tap Shift+U, hold LGui
#define TH_CAP_H_RGUI     LT(10, KC_6)   // tap Shift+H, hold RGui
#define TH_CAP_T_LALT     LT(14, KC_F11) // tap Shift+T, hold LAlt
#define TH_CAP_N_RCTL     LT(7, KC_D)    // tap Shift+N, hold RCtrl
#define TH_CAP_S_RSFT     LT(15, KC_F7)  // tap Shift+S, hold RShift
#define TH_QUOT_L         LT(14, KC_F16) // tap QUOTE, hold L
#define TH_COMM_R         LT(14, KC_F24) // tap COMMA, hold R
#define TH_DOT_C          LT(10, KC_F)   // tap DOT, hold C
#define TH_P_G            LT(8, KC_F3)   // tap P, hold G
#define TH_Y_F            LT(13, KC_F16) // tap Y, hold F
#define TH_I_D            LT(11, KC_E)   // tap I, hold D
#define TH_Q_V            LT(5, KC_F2)   // tap Q, hold V
#define TH_J_W            LT(15, KC_F11) // tap J, hold W
#define TH_BASE_MEDIA     LT(15, KC_N)   // tap go to Dvorak, hold go to media
#define TH_ENT_TAB        LT(8, KC_O)    // tap Enter, hold TAB
#define TH_8_DOT          LT(5, KC_6)    // tap 8, hold DOT
#define TH_COMM_COLN      LT(3, KC_A)    // tap COMMA, hold COLN
#define TH_1_DOT          LT(12, KC_7)   // tap 1, hold DOT
#define TH_2_PLUS         LT(5, KC_2)    // tap 2, hold PLUS
#define TH_3_TAB          LT(8, KC_2)    // tap 3, hold TAB
#define TH_COMM_SPC       LT(7, KC_F16)  // tap COMMA, hold Space
#define TH_0_DOT          LT(1, KC_F9)   // tap 0, hold DOT
#define TH_7_LBRC         LT(11, KC_M)   // tap 7, hold LBRC
#define TH_9_RBRC         LT(7, KC_F19)  // tap 9, hold RBRC
#define TH_1_TAB          LT(10, KC_F7)  // tap 1, hold TAB
#define TH_BASE_LGUI      LT(8, KC_F17)  // tap go to Dvorak, hold LGui
#define TH_BASE_RGUI      LT(8, KC_F13)  // tap go to Dvorak, hold RGui
#define TH_QUES_TAB       LT(6, KC_F22)  // tap QUES, hold TAB
#define TH_BSLS_ESC       LT(8, KC_Q)    // tap BSLS, hold Esc
#define TH_HASH_TAB       LT(7, KC_C)    // tap HASH, hold TAB
#define TH_GRV_BASE       LT(7, KC_F5)   // tap GRAVE, hold go to Dvorak
#define TH_SPC_TAB        LT(4, KC_Q)    // tap Space, hold TAB
#define TH_LCBR_LABK      LT(6, KC_F15)  // tap LCBR, hold LABK
#define TH_RCBR_RABK      LT(10, KC_R)   // tap RCBR, hold RABK
#define TH_HASH_ESC       LT(5, KC_V)    // tap HASH, hold Esc
#define TH_LPRN_LCBR      LT(15, KC_U)   // tap LPRN, hold LCBR
#define TH_RPRN_RCBR      LT(1, KC_F19)  // tap RPRN, hold RCBR
#define TH_RABK_LABK      LT(9, KC_H)    // tap RABK, hold LABK
#define TH_F12_ESC        LT(8, KC_K)    // tap F12, hold Esc
#define TH_NEWTAB_REOPEN  LT(2, KC_F17)  // tap Gui+T, hold Gui+Shift+T
#define TH_UNDO_REDO      LT(8, KC_F23)  // tap Gui+Z, hold Gui+Shift+Z

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_DVORAK] = LAYOUT(
  //┌────────────────┬────────────────┬────────────────┬──────────────┬──────────────┬──────────────┐                                          ┌─────────────┬──────────────┬──────────────┬──────────────┬────────────────┬───────────────┐
     TO(_LEFT_HAND),  KC_QUOTE,        KC_COMMA,        KC_DOT,        KC_P,          KC_Y,                                                     KC_F,         KC_G,          KC_C,          KC_R,          KC_L,            TH_SLSH_BSLS,
  //├────────────────┼────────────────┼────────────────┼──────────────┼──────────────┼──────────────┤                                          ├─────────────┼──────────────┼──────────────┼──────────────┼────────────────┼───────────────┤
     KC_BSPC,         LSFT_T(KC_A),    LCTL_T(KC_O),    LALT_T(KC_E),  LGUI_T(KC_U),  ALL_T(KC_I),                                              MEH_T(KC_D),  RGUI_T(KC_H),  RALT_T(KC_T),  RCTL_T(KC_N),  RSFT_T(KC_S),    TH_MINS_UNDS,
  //├────────────────┼────────────────┼────────────────┼──────────────┼──────────────┼──────────────┤                                          ├─────────────┼──────────────┼──────────────┼──────────────┼────────────────┼───────────────┤
     TD_NUM_FN,       KC_SCLN,         TH_Q_ESC,        KC_J,          TH_K_TAB,      KC_X,                                                     KC_B,         TH_M_TAB,      KC_W,          TH_V_ESC,      KC_Z,            TD_ARROWS,
  //├────────────────┼────────────────┼────────────────┼──────────────┼──────────────┼──────────────┼──────────────────┐       ┌───────────────┼─────────────┼──────────────┼──────────────┼──────────────┼────────────────┼───────────────┤
     TT(_MEDIA),      TD_SLSH_ARROWS,  OSL(_BRACKETS),  TD_CLIPBOARD,  XXXXXXX,       TD_SAVE_UNDO,  TD_ENT_SHORTCUTS,          TD_NUM_ARROWS,  XXXXXXX,      XXXXXXX,       XXXXXXX,       XXXXXXX,       OSL(_BRACKETS),  OSL(_SYMBOLS),
  //└────────────────┴────────────────┴────────────────┴──────────────┴──────────────┴──────────────┴──────────────────┘       └───────────────┴─────────────┴──────────────┴──────────────┴──────────────┴────────────────┴───────────────┘
  //                                                              ┌─────────────────────┬───────────────┬──────────────┐       ┌──────────────┬──────────────┬────────┐
                                                                   OSL(_FUNCTION_KEYS),  OSL(_SYMBOLS),  TD_SPC_SHIFT,          LT_ENT_SHIFT,  TD_OSSFT_SPC,  XXXXXXX
  //                                                              └─────────────────────┴───────────────┴──────────────┘       └──────────────┴──────────────┴────────┘
  ),

  [_SHIFT] = LAYOUT(
  //┌─────────────────────┬───────────────┬───────────────┬───────────────┬───────────────┬────────────┐                           ┌────────────┬───────────────┬───────────────┬───────────────┬───────────────┬─────────┐
     LSFT(KC_TAB),         KC_DQUO,        KC_LABK,        KC_RABK,        LSFT(KC_P),     LSFT(KC_Y),                              LSFT(KC_F),  LSFT(KC_G),     LSFT(KC_C),     LSFT(KC_R),     LSFT(KC_L),     KC_BSLS,
  //├─────────────────────┼───────────────┼───────────────┼───────────────┼───────────────┼────────────┤                           ├────────────┼───────────────┼───────────────┼───────────────┼───────────────┼─────────┤
     KC_DELETE,            TH_CAP_A_LSFT,  TH_CAP_O_LCTL,  TH_CAP_E_LALT,  TH_CAP_U_LGUI,  LSFT(KC_I),                              LSFT(KC_D),  TH_CAP_H_RGUI,  TH_CAP_T_LALT,  TH_CAP_N_RCTL,  TH_CAP_S_RSFT,  _______,
  //├─────────────────────┼───────────────┼───────────────┼───────────────┼───────────────┼────────────┤                           ├────────────┼───────────────┼───────────────┼───────────────┼───────────────┼─────────┤
     OSL(_FUNCTION_KEYS),  KC_COLN,        LSFT(KC_Q),     LSFT(KC_J),     LSFT(KC_K),     LSFT(KC_X),                              LSFT(KC_B),  LSFT(KC_M),     LSFT(KC_W),     RSFT(KC_V),     RSFT(KC_Z),     _______,
  //├─────────────────────┼───────────────┼───────────────┼───────────────┼───────────────┼────────────┼─────────┐       ┌─────────┼────────────┼───────────────┼───────────────┼───────────────┼───────────────┼─────────┤
     TO(_DVORAK),          MO(_ARROWS),    _______,        _______,        _______,        _______,     _______,          _______,  _______,     _______,        _______,        _______,        _______,        _______,
  //└─────────────────────┴───────────────┴───────────────┴───────────────┴───────────────┴────────────┴─────────┘       └─────────┴────────────┴───────────────┴───────────────┴───────────────┴───────────────┴─────────┘
  //                                                                               ┌─────────┬─────────┬─────────┐       ┌─────────┬─────────┬────────┐
                                                                                    _______,  _______,  _______,          _______,  _______,  _______
  //                                                                               └─────────┴─────────┴─────────┘       └─────────┴─────────┴────────┘
  ),

  [_LEFT_HAND] = LAYOUT(
  //┌───────────────┬───────────┬───────────┬──────────┬─────────┬─────────┐                           ┌─────────┬───────────────┬───────────────┬───────────────┬───────────────────┬─────────┐
     _______,        TH_QUOT_L,  TH_COMM_R,  TH_DOT_C,  TH_P_G,   TH_Y_F,                               XXXXXXX,  TD_HOME,        KC_UP,          TD_END,         KC_LEFT_ALT,        XXXXXXX,
  //├───────────────┼───────────┼───────────┼──────────┼─────────┼─────────┤                           ├─────────┼───────────────┼───────────────┼───────────────┼───────────────────┼─────────┤
     KC_BSPC,        TD_A_S,     TD_O_N,     TD_E_T,    TD_U_H,   TH_I_D,                               SELWORD,  KC_LEFT,        KC_DOWN,        KC_RIGHT,       LSFT(KC_LEFT_ALT),  KC_BSPC,
  //├───────────────┼───────────┼───────────┼──────────┼─────────┼─────────┤                           ├─────────┼───────────────┼───────────────┼───────────────┼───────────────────┼─────────┤
     _______,        TD_SCLN_Z,  TH_Q_V,     TH_J_W,    TD_K_M,   TD_X_B,                               XXXXXXX,  OSM(MOD_RGUI),  OSM(MOD_RALT),  OSM(MOD_RCTL),  OSM(MOD_RSFT),      XXXXXXX,
  //├───────────────┼───────────┼───────────┼──────────┼─────────┼─────────┼─────────┐       ┌─────────┼─────────┼───────────────┼───────────────┼───────────────┼───────────────────┼─────────┤
     TH_BASE_MEDIA,  _______,    _______,    _______,   _______,  _______,  _______,          _______,  XXXXXXX,  XXXXXXX,        XXXXXXX,        XXXXXXX,        XXXXXXX,            XXXXXXX,
  //└───────────────┴───────────┴───────────┴──────────┴─────────┴─────────┴─────────┘       └─────────┴─────────┴───────────────┴───────────────┴───────────────┴───────────────────┴─────────┘
  //                                          ┌─────────┬─────────┬──────────────────┐       ┌─────────┬─────────────┬────────┐
                                               _______,  _______,  LSFT_T(KC_SPACE),          _______,  KC_LEFT_GUI,  _______
  //                                          └─────────┴─────────┴──────────────────┘       └─────────┴─────────────┴────────┘
  ),

  [_QWERTY] = LAYOUT(
  //┌───────────────┬──────────────┬─────────┬─────────┬───────────────┬───────────────┐                           ┌───────────────┬───────────────┬───────────────┬──────────────┬─────────────────┬────────────────┐
     KC_DELETE,      KC_Q,          KC_W,     KC_E,     KC_R,           KC_T,                                       KC_Y,           KC_U,           KC_I,           KC_O,          KC_P,             KC_BSLS,
  //├───────────────┼──────────────┼─────────┼─────────┼───────────────┼───────────────┤                           ├───────────────┼───────────────┼───────────────┼──────────────┼─────────────────┼────────────────┤
     KC_BSPC,        TD_QW_A,       TD_QW_S,  TD_QW_D,  TD_QW_F,        KC_G,                                       KC_H,           RGUI_T(KC_J),   RALT_T(KC_K),   RCTL_T(KC_L),  RSFT_T(KC_SCLN),  KC_QUOTE,
  //├───────────────┼──────────────┼─────────┼─────────┼───────────────┼───────────────┤                           ├───────────────┼───────────────┼───────────────┼──────────────┼─────────────────┼────────────────┤
     KC_LEFT_SHIFT,  KC_Z,          KC_X,     KC_C,     KC_V,           KC_B,                                       KC_N,           KC_M,           KC_COMMA,       KC_DOT,        KC_SLASH,         KC_RIGHT_SHIFT,
  //├───────────────┼──────────────┼─────────┼─────────┼───────────────┼───────────────┼─────────┐       ┌─────────┼───────────────┼───────────────┼───────────────┼──────────────┼─────────────────┼────────────────┤
     TH_BASE_MEDIA,  TD_QW_ARROWS,  _______,  _______,  OSM(MOD_LALT),  OSM(MOD_LGUI),  _______,          _______,  OSM(MOD_RGUI),  OSM(MOD_RALT),  OSM(MOD_RCTL),  _______,       _______,          _______,
  //└───────────────┴──────────────┴─────────┴─────────┴───────────────┴───────────────┴─────────┘       └─────────┴───────────────┴───────────────┴───────────────┴──────────────┴─────────────────┴────────────────┘
  //                                                   ┌─────────┬────────────┬──────────────────┐       ┌──────────────────┬─────────┬──────────┐
                                                        _______,  TH_ENT_TAB,  LSFT_T(KC_SPACE),          RSFT_T(KC_ENTER),  _______,  TD_ARROWS
  //                                                   └─────────┴────────────┴──────────────────┘       └──────────────────┴─────────┴──────────┘
  ),

  [_GAMING_QWERTY] = LAYOUT(
  //┌───────────────┬─────────┬─────────┬─────────┬───────────────┬───────────────┐                           ┌───────────────┬───────────────┬───────────────┬─────────┬──────────┬───────────────┐
     KC_DELETE,      KC_Q,     KC_W,     KC_E,     KC_R,           KC_T,                                       KC_Y,           KC_U,           KC_I,           KC_O,     KC_P,      KC_BSLS,
  //├───────────────┼─────────┼─────────┼─────────┼───────────────┼───────────────┤                           ├───────────────┼───────────────┼───────────────┼─────────┼──────────┼───────────────┤
     KC_BSPC,        KC_A,     KC_S,     KC_D,     KC_F,           KC_G,                                       KC_H,           KC_J,           KC_K,           KC_L,     KC_SCLN,   KC_QUOTE,
  //├───────────────┼─────────┼─────────┼─────────┼───────────────┼───────────────┤                           ├───────────────┼───────────────┼───────────────┼─────────┼──────────┼───────────────┤
     KC_LEFT_SHIFT,  KC_Z,     KC_X,     KC_C,     KC_V,           KC_B,                                       KC_N,           KC_M,           KC_COMMA,       KC_DOT,   KC_SLASH,  KC_LEFT_SHIFT,
  //├───────────────┼─────────┼─────────┼─────────┼───────────────┼───────────────┼─────────┐       ┌─────────┼───────────────┼───────────────┼───────────────┼─────────┼──────────┼───────────────┤
     TH_BASE_MEDIA,  _______,  _______,  _______,  OSM(MOD_LALT),  OSM(MOD_LGUI),  _______,          _______,  OSM(MOD_RGUI),  OSM(MOD_RALT),  OSM(MOD_RCTL),  _______,  _______,   _______,
  //└───────────────┴─────────┴─────────┴─────────┴───────────────┴───────────────┴─────────┘       └─────────┴───────────────┴───────────────┴───────────────┴─────────┴──────────┴───────────────┘
  //                                                        ┌─────────┬────────────┬────────┐       ┌─────────┬─────────┬──────────┐
                                                             _______,  TD_ENT_NUM,  KC_SPC,          _______,  _______,  TD_ARROWS
  //                                                        └─────────┴────────────┴────────┘       └─────────┴─────────┴──────────┘
  ),

  [_MEDIA] = LAYOUT(
  //┌────────────────────┬─────────┬─────────────────────┬─────────────────────┬──────────────────────┬─────────┐                           ┌─────────┬─────────┬─────────┬─────────┬─────────┬─────────┐
     TO(_LEFT_HAND),      XXXXXXX,  KC_AUDIO_VOL_DOWN,    KC_AUDIO_MUTE,        KC_AUDIO_VOL_UP,       RM_VALU,                              XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  QK_BOOT,
  //├────────────────────┼─────────┼─────────────────────┼─────────────────────┼──────────────────────┼─────────┤                           ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
     TO(_QWERTY),         XXXXXXX,  KC_MEDIA_PREV_TRACK,  KC_MEDIA_PLAY_PAUSE,  KC_MEDIA_NEXT_TRACK,   XXXXXXX,                              XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  LED_TOG,
  //├────────────────────┼─────────┼─────────────────────┼─────────────────────┼──────────────────────┼─────────┤                           ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
     TO(_GAMING_QWERTY),  XXXXXXX,  LGUI(KC_MINUS),       XXXXXXX,              LGUI(LSFT(KC_EQUAL)),  RM_VALD,                              XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  LYR_TMO,
  //├────────────────────┼─────────┼─────────────────────┼─────────────────────┼──────────────────────┼─────────┼─────────┐       ┌─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
     _______,             XXXXXXX,  XXXXXXX,              XXXXXXX,              XXXXXXX,               XXXXXXX,  XXXXXXX,          XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
  //└────────────────────┴─────────┴─────────────────────┴─────────────────────┴──────────────────────┴─────────┴─────────┘       └─────────┴─────────┴─────────┴─────────┴─────────┴─────────┴─────────┘
  //                                                                                        ┌─────────┬─────────┬─────────┐       ┌─────────┬─────────┬────────┐
                                                                                             _______,  XXXXXXX,  _______,          XXXXXXX,  XXXXXXX,  XXXXXXX
  //                                                                                        └─────────┴─────────┴─────────┘       └─────────┴─────────┴────────┘
  ),

  [_NUMPAD] = LAYOUT(
  //┌───────────────┬──────────────┬────────────────┬─────────────┬───────────┬───────────────┐                           ┌───────────────┬───────────┬─────────────┬────────────────┬──────────────┬───────────┐
     KC_DELETE,      QK_LLCK,       TD_7_LPRN,       TH_8_DOT,     TD_9_RPRN,  XXXXXXX,                                    XXXXXXX,        TH_7_LBRC,  TH_8_DOT,     TH_9_RBRC,       QK_LLCK,       KC_DELETE,
  //├───────────────┼──────────────┼────────────────┼─────────────┼───────────┼───────────────┤                           ├───────────────┼───────────┼─────────────┼────────────────┼──────────────┼───────────┤
     XXXXXXX,        TD_0_DOT_L,    TD_4_SLSH,       TD_5_MINS_L,  TD_6_ASTR,  OSL(_SYMBOLS),                              OSL(_SYMBOLS),  TD_4_ASTR,  TD_5_MINS_R,  TD_6_SLSH,       TD_0_DOT_R,    KC_BSPC,
  //├───────────────┼──────────────┼────────────────┼─────────────┼───────────┼───────────────┤                           ├───────────────┼───────────┼─────────────┼────────────────┼──────────────┼───────────┤
     _______,        TH_COMM_COLN,  TH_1_DOT,        TH_2_PLUS,    TH_3_TAB,   TD_HASH_ESC_L,                              TD_HASH_ESC_R,  TH_1_TAB,   TH_2_PLUS,    KC_3,            TH_COMM_COLN,  XXXXXXX,
  //├───────────────┼──────────────┼────────────────┼─────────────┼───────────┼───────────────┼─────────┐       ┌─────────┼───────────────┼───────────┼─────────────┼────────────────┼──────────────┼───────────┤
     TH_BASE_MEDIA,  XXXXXXX,       OSL(_BRACKETS),  TH_COMM_SPC,  TH_0_DOT,   _______,        _______,          _______,  _______,        TH_0_DOT,   TH_COMM_SPC,  OSL(_BRACKETS),  XXXXXXX,       XXXXXXX,
  //└───────────────┴──────────────┴────────────────┴─────────────┴───────────┴───────────────┴─────────┘       └─────────┴───────────────┴───────────┴─────────────┴────────────────┴──────────────┴───────────┘
  //                                                                      ┌─────────┬─────────┬─────────┐       ┌─────────┬─────────┬────────┐
                                                                           _______,  _______,  _______,          _______,  _______,  _______
  //                                                                      └─────────┴─────────┴─────────┘       └─────────┴─────────┴────────┘
  ),

  // Lock: press Home+End together (either hand, COMBO_ARROWS_LOCK) to keep
  // Arrows on after you let go of the key holding it; press them again to
  // unlock. Works mid-hold, one-handed. G+L on Base and double-tapping the Num
  // key also lock it. A locked Arrows layer times out (LAYER_TIMEOUT_ARROWS).
  [_ARROWS] = LAYOUT(
  //┌───────────────┬─────────────┬──────────┬───────────┬────────────────┬─────────────┐                                             ┌──────────────┬────────────────┬──────────────┬──────────┬───────────────┬───────────┐
     KC_DELETE,      KC_PAGE_UP,   TD_HOME,   KC_UP,      TD_END,          SELLUP,                                                     SELLUP,        TD_HOME,         KC_UP,         TD_END,    KC_PAGE_UP,     KC_DELETE,
  //├───────────────┼─────────────┼──────────┼───────────┼────────────────┼─────────────┤                                             ├──────────────┼────────────────┼──────────────┼──────────┼───────────────┼───────────┤
     KC_BSPC,        KC_LEFT_ALT,  KC_LEFT,   KC_DOWN,    KC_RIGHT,        SELLINE,                                                    SELLINE,       KC_LEFT,         KC_DOWN,       KC_RIGHT,  KC_RIGHT_ALT,   KC_BSPC,
  //├───────────────┼─────────────┼──────────┼───────────┼────────────────┼─────────────┤                                             ├──────────────┼────────────────┼──────────────┼──────────┼───────────────┼───────────┤
     XXXXXXX,        KC_PGDN,      SELWBAK,   KC_ESCAPE,  SELWORD,         XXXXXXX,                                                    XXXXXXX,       SELWBAK,         KC_ESCAPE,     SELWORD,   KC_PGDN,        _______,
  //├───────────────┼─────────────┼──────────┼───────────┼────────────────┼─────────────┼──────────────────┐       ┌──────────────────┼──────────────┼────────────────┼──────────────┼──────────┼───────────────┼───────────┤
     TH_BASE_MEDIA,  _______,      STKY_SFT,  _______,    OSL(_BRACKETS),  KC_LEFT_GUI,  LALT_T(KC_ENTER),          RALT_T(KC_SPACE),  KC_RIGHT_GUI,  OSL(_BRACKETS),  TD_CLIPBOARD,  STKY_SFT,  OSL(_SYMBOLS),  XXXXXXX,
  //└───────────────┴─────────────┴──────────┴───────────┴────────────────┴─────────────┴──────────────────┘       └──────────────────┴──────────────┴────────────────┴──────────────┴──────────┴───────────────┴───────────┘
  //                                                                ┌─────────┬─────────┬──────────────────┐       ┌──────────────────┬──────────────┬────────┐
                                                                     XXXXXXX,  _______,  LGUI_T(KC_SPACE),          RGUI_T(KC_ENTER),  KC_RIGHT_ALT,  XXXXXXX
  //                                                                └─────────┴─────────┴──────────────────┘       └──────────────────┴──────────────┴────────┘
  ),

  [_SYMBOLS] = LAYOUT(
  //┌───────────────┬─────────┬──────────┬──────────┬─────────────┬─────────────┐                           ┌─────────────┬─────────────┬──────────┬──────────┬──────────┬─────────┐
     KC_SLASH,       KC_CIRC,  KC_TILD,   KC_HASH,   KC_ASTR,      KC_PERC,                                  KC_PERC,      KC_AMPR,      KC_PIPE,   KC_ASTR,   KC_CIRC,   _______,
  //├───────────────┼─────────┼──────────┼──────────┼─────────────┼─────────────┤                           ├─────────────┼─────────────┼──────────┼──────────┼──────────┼─────────┤
     KC_PIPE,        KC_AMPR,  KC_AT,     KC_EXLM,   KC_EQUAL,     KC_DLR,                                   KC_DLR,       KC_QUES,      KC_EXLM,   KC_EQUAL,  KC_TILD,   _______,
  //├───────────────┼─────────┼──────────┼──────────┼─────────────┼─────────────┤                           ├─────────────┼─────────────┼──────────┼──────────┼──────────┼─────────┤
     KC_UNDS,        KC_PLUS,  KC_MINUS,  KC_GRAVE,  TH_QUES_TAB,  TD_SLSH_ESC,                              TH_BSLS_ESC,  TH_HASH_TAB,  KC_GRAVE,  KC_AT,     KC_SLASH,  KC_QUES,
  //├───────────────┼─────────┼──────────┼──────────┼─────────────┼─────────────┼─────────┐       ┌─────────┼─────────────┼─────────────┼──────────┼──────────┼──────────┼─────────┤
     TH_BASE_MEDIA,  XXXXXXX,  XXXXXXX,   XXXXXXX,   XXXXXXX,      XXXXXXX,      _______,          _______,  TH_GRV_BASE,  XXXXXXX,      KC_PLUS,   KC_MINUS,  XXXXXXX,   XXXXXXX,
  //└───────────────┴─────────┴──────────┴──────────┴─────────────┴─────────────┴─────────┘       └─────────┴─────────────┴─────────────┴──────────┴──────────┴──────────┴─────────┘
  //                                                       ┌─────────┬──────────┬─────────┐       ┌──────────┬────────────┬────────┐
                                                            _______,  TD_ENT_L,  _______,          TD_ENT_R,  TH_SPC_TAB,  _______
  //                                                       └─────────┴──────────┴─────────┘       └──────────┴────────────┴────────┘
  ),

  [_BRACKETS] = LAYOUT(
  //┌─────────────┬─────────┬─────────┬──────────────┬──────────────┬─────────────┐                           ┌─────────────┬──────────────┬──────────────┬─────────┬─────────┬───────────┐
     KC_DELETE,    QK_LLCK,  XXXXXXX,  TH_LCBR_LABK,  TH_RCBR_RABK,  KC_PLUS,                                  KC_PLUS,      TH_LCBR_LABK,  TH_RCBR_RABK,  XXXXXXX,  QK_LLCK,  KC_DELETE,
  //├─────────────┼─────────┼─────────┼──────────────┼──────────────┼─────────────┤                           ├─────────────┼──────────────┼──────────────┼─────────┼─────────┼───────────┤
     KC_BSPC,      KC_LABK,  KC_RABK,  KC_LPRN,       KC_RPRN,       KC_MINUS,                                 KC_MINUS,     TH_LPRN_LCBR,  TH_RPRN_RCBR,  KC_LABK,  KC_RABK,  KC_BSPC,
  //├─────────────┼─────────┼─────────┼──────────────┼──────────────┼─────────────┤                           ├─────────────┼──────────────┼──────────────┼─────────┼─────────┼───────────┤
     XXXXXXX,      KC_LCBR,  KC_RCBR,  KC_LBRC,       KC_RBRC,       TH_HASH_ESC,                              TH_HASH_ESC,  KC_LBRC,       KC_RBRC,       KC_LCBR,  KC_RCBR,  XXXXXXX,
  //├─────────────┼─────────┼─────────┼──────────────┼──────────────┼─────────────┼─────────┐       ┌─────────┼─────────────┼──────────────┼──────────────┼─────────┼─────────┼───────────┤
     TO(_DVORAK),  XXXXXXX,  XXXXXXX,  XXXXXXX,       XXXXXXX,       XXXXXXX,      XXXXXXX,          _______,  TO(_DVORAK),  XXXXXXX,       TH_RABK_LABK,  _______,  XXXXXXX,  XXXXXXX,
  //└─────────────┴─────────┴─────────┴──────────────┴──────────────┴─────────────┴─────────┘       └─────────┴─────────────┴──────────────┴──────────────┴─────────┴─────────┴───────────┘
  //                                                 ┌─────────┬─────────┬──────────────────┐       ┌─────────┬─────────┬────────┐
                                                      _______,  _______,  LGUI_T(KC_SPACE),          _______,  _______,  _______
  //                                                 └─────────┴─────────┴──────────────────┘       └─────────┴─────────┴────────┘
  ),

  [_FUNCTION_KEYS] = LAYOUT(
  //┌───────────────┬───────────────┬───────────────┬───────────────┬───────────┬──────────────┐                           ┌──────────────┬────────────────┬────────────────┬────────────────┬────────────────┬─────────┐
     XXXXXXX,        LSFT(KC_F6),    KC_F8,          KC_F7,          KC_F9,      KC_F10,                                    _______,       KC_F20,          KC_F21,          KC_F22,          KC_F23,          _______,
  //├───────────────┼───────────────┼───────────────┼───────────────┼───────────┼──────────────┤                           ├──────────────┼────────────────┼────────────────┼────────────────┼────────────────┼─────────┤
     XXXXXXX,        TD_SFT_ALT,     LCTL_T(KC_F4),  LALT_T(KC_F5),  TD_F6_GUI,  KC_F11,                                    _______,       RGUI_T(KC_F17),  RALT_T(KC_F18),  RCTL_T(KC_F19),  RSFT_T(KC_F24),  _______,
  //├───────────────┼───────────────┼───────────────┼───────────────┼───────────┼──────────────┤                           ├──────────────┼────────────────┼────────────────┼────────────────┼────────────────┼─────────┤
     _______,        KC_F12,         KC_F1,          KC_F2,          KC_F3,      TH_F12_ESC,                                KC_ESCAPE,     KC_F13,          KC_F14,          KC_F15,          KC_F16,          _______,
  //├───────────────┼───────────────┼───────────────┼───────────────┼───────────┼──────────────┼─────────┐       ┌─────────┼──────────────┼────────────────┼────────────────┼────────────────┼────────────────┼─────────┤
     TH_BASE_MEDIA,  KC_LEFT_SHIFT,  XXXXXXX,        XXXXXXX,        XXXXXXX,    TH_BASE_LGUI,  _______,          _______,  TH_BASE_RGUI,  _______,         _______,         _______,         _______,         _______,
  //└───────────────┴───────────────┴───────────────┴───────────────┴───────────┴──────────────┴─────────┘       └─────────┴──────────────┴────────────────┴────────────────┴────────────────┴────────────────┴─────────┘
  //                                                                ┌─────────────┬─────────┬────────────┐       ┌─────────┬─────────┬────────┐
                                                                     KC_LEFT_ALT,  _______,  TD_SFT_CTL,          _______,  _______,  _______
  //                                                                └─────────────┴─────────┴────────────┘       └─────────┴─────────┴────────┘
  ),

  [_SHORTCUTS] = LAYOUT(
  //┌───────────────┬──────────────┬──────────────────┬────────────┬────────────┬──────────────────┐                           ┌─────────┬─────────┬─────────┬─────────┬─────────┬─────────┐
     XXXXXXX,        XXXXXXX,       TH_NEWTAB_REOPEN,  LGUI(KC_P),  LGUI(KC_R),  LGUI(KC_H),                                    XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
  //├───────────────┼──────────────┼──────────────────┼────────────┼────────────┼──────────────────┤                           ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
     LGUI(KC_W),     LGUI(KC_A),    LCTL(KC_L),        LCTL(KC_C),  LGUI(KC_D),  LGUI(LSFT(KC_D)),                              XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
  //├───────────────┼──────────────┼──────────────────┼────────────┼────────────┼──────────────────┤                           ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
     XXXXXXX,        TH_UNDO_REDO,  LGUI(KC_B),        LGUI(KC_U),  LGUI(KC_I),  XXXXXXX,                                       XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
  //├───────────────┼──────────────┼──────────────────┼────────────┼────────────┼──────────────────┼─────────┐       ┌─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
     TH_BASE_MEDIA,  XXXXXXX,       XXXXXXX,           XXXXXXX,     XXXXXXX,     XXXXXXX,           XXXXXXX,          XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
  //└───────────────┴──────────────┴──────────────────┴────────────┴────────────┴──────────────────┴─────────┘       └─────────┴─────────┴─────────┴─────────┴─────────┴─────────┴─────────┘
  //                                                                           ┌─────────┬─────────┬─────────┐       ┌─────────┬─────────┬────────┐
                                                                                XXXXXXX,  _______,  _______,          XXXXXXX,  XXXXXXX,  XXXXXXX
  //                                                                           └─────────┴─────────┴─────────┘       └─────────┴─────────┴────────┘
  ),
};

// Chordal Hold handedness: which hand each key belongs to. A tap-hold key only
// settles as held when the next key is on the other hand ('L' vs 'R'). Thumb
// keys are '*' so they can hold together with keys on either hand.
// https://docs.qmk.fm/tap_hold#chordal-hold-handedness
// The two keys beside the thumbs are '*' so the Arrows layer's Enter/⌥ and
// Space/⌥ work as ⌥ with arrows on the same hand.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
  'L', 'L', 'L', 'L', 'L', 'L',                'R', 'R', 'R', 'R', 'R', 'R',
  'L', 'L', 'L', 'L', 'L', 'L',                'R', 'R', 'R', 'R', 'R', 'R',
  'L', 'L', 'L', 'L', 'L', 'L',                'R', 'R', 'R', 'R', 'R', 'R',
  'L', 'L', 'L', 'L', 'L', 'L', '*',      '*', 'R', 'R', 'R', 'R', 'R', 'R',
                      '*', '*', '*',      '*', '*', '*'
);

enum combos {
  COMBO_GUI_SLASH,      // Q+J          -> Gui+/
  COMBO_CAPS_WORD,      // K+M          -> Caps Word
  COMBO_BRACKETS,       // R then C     -> one-shot brackets layer (order matters)
  COMBO_SYMBOLS,        // G+R          -> one-shot symbols layer
  COMBO_FUNCTION_KEYS,  // ;+P          -> one-shot F-keys layer
  COMBO_SYMBOLS_GC,     // G+C          -> one-shot symbols layer
  COMBO_ARROWS,         // G+L          -> toggle arrows layer on
  COMBO_ARROWS_LOCK,    // Home+End on the arrows layer -> lock / unlock arrows
  COMBO_NUMPAD,         // W+Z          -> one-shot numpad layer
  COMBO_NUM_BRACKETS,   // numpad 8+9 (right) -> one-shot brackets layer
  COMBO_NUM_BRACKETS_L, // numpad 8+9 (left)  -> one-shot brackets layer
  // Left-hand mirrors of the right-hand combos above (and vice versa).
  COMBO_GUI_SLASH_R,    // W+V          -> Gui+/            (mirrors Q+J)
  COMBO_NUMPAD_L,       // ;+J          -> one-shot numpad  (mirrors W+Z)
  COMBO_SYMBOLS_L,      // P+.          -> one-shot symbols (mirrors G+C)
  COMBO_BRACKETS_L,     // , then .     -> one-shot brackets, order matters (mirrors R then C)
  COMBO_ARROWS_L,       // P+'          -> toggle arrows    (mirrors G+L)
  // Editing.
  COMBO_DEL_WORD_BACK,  // J+K          -> delete previous word
  COMBO_DEL_WORD_FWD,   // M+W          -> delete next word (mirrors J+K)
  COMBO_DELETE,         // B+M          -> forward Delete
};

const uint16_t PROGMEM gui_slash_combo[]     = { TH_Q_ESC, KC_J, COMBO_END };
const uint16_t PROGMEM caps_word_combo[]     = { TH_K_TAB, TH_M_TAB, COMBO_END };
const uint16_t PROGMEM brackets_combo[]      = { KC_R, KC_C, COMBO_END };
const uint16_t PROGMEM symbols_combo[]       = { KC_G, KC_R, COMBO_END };
const uint16_t PROGMEM function_keys_combo[] = { KC_SCLN, KC_P, COMBO_END };
const uint16_t PROGMEM symbols_gc_combo[]    = { KC_G, KC_C, COMBO_END };
const uint16_t PROGMEM arrows_combo[]        = { KC_G, KC_L, COMBO_END };
const uint16_t PROGMEM arrows_lock_combo[]   = { TD_HOME, TD_END, COMBO_END };
const uint16_t PROGMEM numpad_combo[]        = { KC_W, KC_Z, COMBO_END };
const uint16_t PROGMEM num_brackets_combo[]  = { TH_8_DOT, TH_9_RBRC, COMBO_END };
// Both 8s are TH_8_DOT, so any 8 with either 9 fires one of these.
const uint16_t PROGMEM num_brackets_l_combo[] = { TH_8_DOT, TD_9_RPRN, COMBO_END };
const uint16_t PROGMEM gui_slash_r_combo[]   = { KC_W, TH_V_ESC, COMBO_END };
const uint16_t PROGMEM numpad_l_combo[]      = { KC_SCLN, KC_J, COMBO_END };
const uint16_t PROGMEM symbols_l_combo[]     = { KC_P, KC_DOT, COMBO_END };
const uint16_t PROGMEM brackets_l_combo[]    = { KC_COMMA, KC_DOT, COMBO_END };
const uint16_t PROGMEM arrows_l_combo[]      = { KC_P, KC_QUOTE, COMBO_END };
const uint16_t PROGMEM del_word_back_combo[] = { KC_J, TH_K_TAB, COMBO_END };
const uint16_t PROGMEM del_word_fwd_combo[]  = { TH_M_TAB, KC_W, COMBO_END };
const uint16_t PROGMEM delete_combo[]        = { KC_B, TH_M_TAB, COMBO_END };

combo_t key_combos[] = {
    [COMBO_GUI_SLASH]     = COMBO(gui_slash_combo, LGUI(KC_SLASH)),
    [COMBO_CAPS_WORD]     = COMBO(caps_word_combo, CW_TOGG),
    [COMBO_BRACKETS]      = COMBO(brackets_combo, OSL(_BRACKETS)),
    [COMBO_SYMBOLS]       = COMBO(symbols_combo, OSL(_SYMBOLS)),
    [COMBO_FUNCTION_KEYS] = COMBO(function_keys_combo, OSL(_FUNCTION_KEYS)),
    [COMBO_SYMBOLS_GC]    = COMBO(symbols_gc_combo, OSL(_SYMBOLS)),
    [COMBO_ARROWS]        = COMBO(arrows_combo, TG(_ARROWS)),
    [COMBO_ARROWS_LOCK]   = COMBO(arrows_lock_combo, TG(_ARROWS)),
    [COMBO_NUMPAD]        = COMBO(numpad_combo, OSL(_NUMPAD)),
    [COMBO_NUM_BRACKETS]  = COMBO(num_brackets_combo, OSL(_BRACKETS)),
    [COMBO_NUM_BRACKETS_L] = COMBO(num_brackets_l_combo, OSL(_BRACKETS)),
    [COMBO_GUI_SLASH_R]   = COMBO(gui_slash_r_combo, LGUI(KC_SLASH)),
    [COMBO_NUMPAD_L]      = COMBO(numpad_l_combo, OSL(_NUMPAD)),
    [COMBO_SYMBOLS_L]     = COMBO(symbols_l_combo, OSL(_SYMBOLS)),
    [COMBO_BRACKETS_L]    = COMBO(brackets_l_combo, OSL(_BRACKETS)),
    [COMBO_ARROWS_L]      = COMBO(arrows_l_combo, TG(_ARROWS)),
    [COMBO_DEL_WORD_BACK] = COMBO(del_word_back_combo, DEL_WBAK),
    [COMBO_DEL_WORD_FWD]  = COMBO(del_word_fwd_combo, DEL_WFWD),
    [COMBO_DELETE]        = COMBO(delete_combo, KC_DELETE),
};

// Typing-streak guard for the letter combos (like Flow Tap, but for combos).
// Rolls such as "cr" in "create" or "gr" in "program" can land inside
// COMBO_TERM, so a Dvorak combo only fires if there was a pause of at least
// COMBO_IDLE_MS before its first key. Keys pressed within COMBO_TERM of each
// other count as one chord and share the pause measured before the first one.
// pre_process_record_user() runs before combo processing, in real press order.
static uint32_t last_press_time  = 0;
static bool     combo_after_idle = true;

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed) {
    uint32_t now = timer_read32();
    uint32_t gap = TIMER_DIFF_32(now, last_press_time);
    if (gap > COMBO_TERM) {
      combo_after_idle = gap >= COMBO_IDLE_MS;
    }
    last_press_time = now;
  }
  return true;
}

// Ordered combos: these only fire when their keys are pressed in the order
// they're listed in the combo's key array. All others fire in any order.
bool get_combo_must_press_in_order(uint16_t combo_index, combo_t *combo) {
  switch (combo_index) {
    case COMBO_BRACKETS:
    case COMBO_BRACKETS_L:
      return true;
    default:
      return false;
  }
}

// Combos only fire on the layer they were designed for, so fast key-mashing on
// the QWERTY/gaming layers (or anywhere else) can't trigger them by accident.
bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
  switch (combo_index) {
    case COMBO_ARROWS_LOCK:
      return get_highest_layer(layer_state) == _ARROWS;
    case COMBO_NUM_BRACKETS:
    case COMBO_NUM_BRACKETS_L:
      return get_highest_layer(layer_state) == _NUMPAD;
    default:
      return get_highest_layer(layer_state) == _DVORAK && combo_after_idle;
  }
}

extern rgb_config_t rgb_matrix_config;

RGB hsv_to_rgb_with_value(HSV hsv) {
  RGB rgb = hsv_to_rgb( hsv );
  float f = (float)rgb_matrix_config.hsv.v / UINT8_MAX;
  return (RGB){ f * rgb.r, f * rgb.g, f * rgb.b };
}

void keyboard_post_init_user(void) {
  // Without the _noeeprom call, a mode saved in EEPROM (e.g. solid red) wins.
  // LEDs start on unless LED_TOG turned them off (see toggle_leds()).
  if (eeconfig_read_user() & LEDS_OFF_BIT) {
    rgb_matrix_disable_noeeprom();
  } else {
    rgb_matrix_enable_noeeprom();
  }
  rgb_matrix_mode_noeeprom(RGB_MATRIX_DEFAULT_MODE);
  layer_timeout_init();
}

// LED_TOG (Media layer, right outer column, below BOOT) switches every LED
// on and off, including the layer colors. Saved in the user EEPROM word as
// "off", so a fresh EEPROM means on. The other half follows through QMK's own
// RGB Matrix split sync.
static void toggle_leds(void) {
  uint32_t ee = eeconfig_read_user();
  if (rgb_matrix_is_enabled()) {
    rgb_matrix_disable_noeeprom();
    ee |= LEDS_OFF_BIT;
  } else {
    rgb_matrix_enable_noeeprom();
    ee &= ~LEDS_OFF_BIT;
  }
  eeconfig_update_user(ee);
}

// LED under LYR_TMO on the Media layer (index in the map below).
#define LYR_TMO_LED 49

// Per-layer LED colors. Each layer is 68 {hue, sat, val} entries (0-255 each),
// indexed in the Iris CE LED order from keebio/iris_ce/rev1/keyboard.json -- NOT
// the order keys appear in LAYOUT(). {0,0,0} means off. val is scaled by the
// current brightness (RM_VALU/RM_VALD), see hsv_to_rgb_with_value().
//
// LED index of each key, as seen from above:
//
//   left half                            right half
//    0   2   3   5   6   8               42  40  39  37  36  34
//   14  13  12  11  10   9               43  44  45  46  47  48
//   15  16  17  18  19  20               54  53  52  51  50  49
//   26  25  24  23  22  21  33       67  55  56  57  58  59  60
//               29  30  32               66  64  63
//
// Underglow (keep {0,0,0} unless you want it lit):
//   left 1 4 7 27 28 31, right 35 38 41 61 62 65
//
// To recolor a key: find its index above and edit that entry in the layer's row.
// To color a new layer: add a [_LAYER] = { ...68 entries... } row here AND a case
// for it in rgb_matrix_indicators_user() below. Layers not listed there keep the
// normal RGB animation.
// Extra ledmap row (not a layer): the Arrows layer while sticky Shift is on.
#define LED_ARROWS_STICKY_SHIFT (_SHORTCUTS + 1)

const uint8_t PROGMEM ledmap[][RGB_MATRIX_LED_COUNT][3] = {
    [_LEFT_HAND] = { {0,0,0}, {0,0,0}, {0,0,0}, {139,219,250}, {0,0,0}, {139,219,250}, {139,219,250}, {0,0,0}, {139,219,250}, {139,219,250}, {139,219,250}, {139,219,250}, {139,219,250}, {139,219,250}, {0,0,0}, {0,0,0}, {139,219,250}, {139,219,250}, {139,219,250}, {139,219,250}, {139,219,250}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {139,219,250}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {139,219,250}, {0,0,0}, {0,0,0}, {0,0,0}, {139,219,250}, {139,219,250}, {139,219,250}, {139,219,250}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

    [_QWERTY] = { {24,255,255}, {0,0,0}, {24,255,255}, {24,255,255}, {0,0,0}, {24,255,255}, {24,255,255}, {0,0,0}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {152,255,255}, {0,0,0}, {0,0,0}, {24,255,255}, {24,255,255}, {0,0,0}, {24,255,255}, {24,255,255}, {24,255,255}, {0,0,0}, {24,255,255}, {24,255,255}, {0,0,0}, {24,255,255}, {24,255,255}, {0,0,0}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {24,255,255}, {0,0,0}, {24,255,255}, {24,255,255}, {0,0,0}, {0,0,0}, {24,255,255}, {24,255,255}, {0,0,0}, {24,255,255}, {24,255,255} },
    [_GAMING_QWERTY] = { {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {152,255,255}, {0,0,0}, {0,0,0}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255}, {0,0,0}, {0,0,0}, {0,255,255}, {0,255,255}, {0,0,0}, {0,255,255}, {0,255,255} },
    [_MEDIA] = { {152,255,255}, {0,0,0}, {0,0,0}, {182,255,255}, {0,0,0}, {179,255,141}, {157,255,255}, {0,0,0}, {39,255,255}, {0,0,0}, {234,255,255}, {234,255,255}, {234,255,255}, {0,0,0}, {152,255,255}, {152,255,255}, {0,0,0}, {21,150,255}, {0,0,0}, {21,150,255}, {39,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,224,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {39,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

    [_NUMPAD] = { {0,0,0}, {0,0,0}, {245,226,242}, {188,255,255}, {0,0,0}, {188,255,255}, {188,255,255}, {0,0,0}, {0,0,0}, {125,244,194}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {0,0,0}, {0,0,0}, {221,125,229}, {188,255,255}, {188,255,255}, {188,255,255}, {221,125,229}, {0,0,0}, {188,255,255}, {0,0,0}, {134,244,194}, {0,0,0}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {245,226,242}, {188,255,255}, {0,0,0}, {188,255,255}, {188,255,255}, {0,0,0}, {0,0,0}, {125,244,194}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {0,0,0}, {0,0,0}, {221,125,229}, {188,255,255}, {188,255,255}, {188,255,255}, {221,125,229}, {0,0,0}, {188,255,255}, {0,0,0}, {134,244,194}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

    [_ARROWS] = { {0,0,0}, {0,0,0}, {53,102,252}, {53,102,252}, {0,0,0}, {74,255,255}, {53,102,252}, {0,0,0}, {53,102,252}, {53,102,252}, {74,255,255}, {74,255,255}, {74,255,255}, {112,89,128}, {0,0,0}, {0,0,0}, {53,102,252}, {53,102,252}, {0,200,220}, {53,102,252}, {0,0,0}, {112,89,128}, {0,0,0}, {0,0,0}, {113,255,255}, {0,0,0}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {112,89,128}, {0,0,0}, {112,89,128}, {112,89,128}, {0,0,0}, {0,0,0}, {53,102,252}, {53,102,252}, {0,0,0}, {74,255,255}, {53,102,252}, {0,0,0}, {53,102,252}, {53,102,252}, {74,255,255}, {74,255,255}, {74,255,255}, {112,89,128}, {0,0,0}, {0,0,0}, {53,102,252}, {53,102,252}, {0,200,220}, {53,102,252}, {0,0,0}, {112,89,128}, {0,0,0}, {0,0,0}, {113,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {112,89,128}, {0,0,0}, {112,89,128}, {112,89,128} },

    [LED_ARROWS_STICKY_SHIFT] = { {0,0,0}, {0,0,0}, {53,102,252}, {53,102,252}, {0,0,0}, {113,255,255}, {53,102,252}, {0,0,0}, {53,102,252}, {53,102,252}, {113,255,255}, {113,255,255}, {113,255,255}, {112,89,128}, {0,0,0}, {0,0,0}, {53,102,252}, {53,102,252}, {0,200,220}, {53,102,252}, {0,0,0}, {112,89,128}, {0,0,0}, {0,0,0}, {74,255,255}, {0,0,0}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {112,89,128}, {0,0,0}, {112,89,128}, {112,89,128}, {0,0,0}, {0,0,0}, {53,102,252}, {53,102,252}, {0,0,0}, {113,255,255}, {53,102,252}, {0,0,0}, {53,102,252}, {53,102,252}, {113,255,255}, {113,255,255}, {113,255,255}, {112,89,128}, {0,0,0}, {0,0,0}, {53,102,252}, {53,102,252}, {0,200,220}, {53,102,252}, {0,0,0}, {112,89,128}, {0,0,0}, {0,0,0}, {74,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {112,89,128}, {0,0,0}, {112,89,128}, {112,89,128} },

    [_SYMBOLS] = { {125,244,194}, {0,0,0}, {125,244,194}, {125,244,194}, {0,0,0}, {125,244,194}, {125,244,194}, {0,0,0}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {125,244,194}, {0,0,0}, {125,244,194}, {125,244,194}, {0,0,0}, {125,244,194}, {125,244,194}, {0,0,0}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {125,244,194}, {0,0,0}, {125,244,194}, {125,244,194}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

    [_BRACKETS] = { {0,0,0}, {0,0,0}, {134,244,194}, {0,0,0}, {0,0,0}, {134,244,194}, {134,244,194}, {0,0,0}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {0,0,0}, {0,0,0}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {134,244,194}, {0,0,0}, {0,0,0}, {134,244,194}, {134,244,194}, {0,0,0}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {0,0,0}, {0,0,0}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {134,244,194}, {152,255,255}, {0,0,0}, {134,244,194}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

    [_FUNCTION_KEYS] = { {0,0,0}, {0,0,0}, {38,255,255}, {131,255,255}, {0,0,0}, {131,255,255}, {131,255,255}, {0,0,0}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {112,59,252}, {0,0,0}, {0,0,0}, {38,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {112,59,252}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {131,255,255}, {131,255,255}, {0,0,0}, {131,255,255}, {131,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {0,0,0}, {0,0,0}, {131,255,255}, {46,255,255}, {46,255,255}, {131,255,255}, {0,0,0}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

    [_SHORTCUTS] = { {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {228,218,204}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {228,218,204}, {228,218,204}, {228,218,204}, {0,0,0}, {0,0,0}, {228,218,204}, {228,218,204}, {228,218,204}, {228,218,204}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {152,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

};

void set_layer_color(int layer) {
  for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
    HSV hsv = {
      .h = pgm_read_byte(&ledmap[layer][i][0]),
      .s = pgm_read_byte(&ledmap[layer][i][1]),
      .v = pgm_read_byte(&ledmap[layer][i][2]),
    };
    if (!hsv.h && !hsv.s && !hsv.v) {
        rgb_matrix_set_color( i, 0, 0, 0 );
    } else {
        RGB rgb = hsv_to_rgb_with_value(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
  }
}

// Runs on both halves. The right half only knows the active layer because
// SPLIT_LAYER_STATE_ENABLE is set in config.h -- without it the right half stays
// on the default animation. Only the highest active layer is checked.
bool rgb_matrix_indicators_user(void) {
  switch (get_highest_layer(layer_state)) {
    case _LEFT_HAND:
      set_layer_color(_LEFT_HAND);
      break;
    case _QWERTY:
      set_layer_color(_QWERTY); // amber
      break;
    case _GAMING_QWERTY:
      set_layer_color(_GAMING_QWERTY); // red
      break;
    case _MEDIA:
      set_layer_color(_MEDIA);
      // LYR_TMO key (right outer column, two below BOOT): green = layer
      // timeouts on, red = off (Media still times out).
      if (layer_timeouts_on) {
        rgb_matrix_set_color(LYR_TMO_LED, 0, 160, 0);
      } else {
        rgb_matrix_set_color(LYR_TMO_LED, 160, 0, 0);
      }
      break;
    case _NUMPAD:
      set_layer_color(_NUMPAD);
      break;
    case _ARROWS:
      // Sticky Shift on: arrows turn mint and the sticky Shift keys green.
      set_layer_color(sticky_shift_on ? LED_ARROWS_STICKY_SHIFT : _ARROWS);
      break;
    case _SYMBOLS:
      set_layer_color(_SYMBOLS);
      break;
    case _BRACKETS:
      set_layer_color(_BRACKETS);
      break;
    case _FUNCTION_KEYS:
      set_layer_color(_FUNCTION_KEYS);
      break;
    case _SHORTCUTS:
      set_layer_color(_SHORTCUTS);
      break;
   default:
      if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
        rgb_matrix_set_color_all(0, 0, 0);
      }
  }

  return true;
}

// Sticky Shift for the Arrows layer: STKY_SFT (bottom row, ring finger) holds Shift down
// until it is tapped again, so arrows, Home/End, ⌥/⌘ jumps and clicks all
// select. It turns off by itself when Arrows turns off (e.g. letting go of the
// base-layer key you held to get there).
static void sticky_shift_set(bool on) {
  sticky_shift_on = on;
  if (on) {
    register_mods(MOD_BIT_LSHIFT);
  } else {
    unregister_mods(MOD_BIT_LSHIFT);
  }
}

// Releasing any other held Left Shift also drops ours: put it back. Runs every scan, so before the next key.
static void sticky_shift_task(void) {
  if (sticky_shift_on && !(get_mods() & MOD_BIT_LSHIFT)) {
    register_mods(MOD_BIT_LSHIFT);
  }
}

layer_state_t layer_state_set_user(layer_state_t state) {
  if (sticky_shift_on && !layer_state_cmp(state, _ARROWS)) {
    sticky_shift_set(false);
  }
  return state;
}

// Layer timeouts. Every non-letter layer that gets switched on to stay (TO(),
// TG(), a TT() toggle, a locked OSL()) is put under Layer Lock here, so hold
// keys and Layer Lock keys treat it like a QK_LLCK lock. layer_timeout_task()
// then turns each locked layer off after its own idle time (LAYER_TIMEOUT_* in
// config.h), counted from the last key press (last_press_time, set in
// pre_process_record_user()).
#define LETTER_LAYERS ((layer_state_t)1 << _DVORAK | (layer_state_t)1 << _SHIFT | \
                       (layer_state_t)1 << _LEFT_HAND | (layer_state_t)1 << _QWERTY | \
                       (layer_state_t)1 << _GAMING_QWERTY)

static bool is_letter_layer(uint8_t layer) {
  return ((layer_state_t)1 << layer) & LETTER_LAYERS;
}

// TO(layer), with locking. Old locks are dropped first: layer_move() turns
// their layers off but leaves the lock bits behind, and a stale bit makes the
// next MO()/TT() press on that layer only unlock it instead of turning it on.
static void move_to_layer(uint8_t layer) {
  layer_lock_all_off();
  layer_move(layer);
  if (!is_letter_layer(layer)) {
    layer_lock_on(layer);
  }
}

static const uint32_t layer_timeouts[] = {
  [_MEDIA]          = LAYER_TIMEOUT_MEDIA,
  [_NUMPAD]         = LAYER_TIMEOUT_NUMPAD,
  [_ARROWS]         = LAYER_TIMEOUT_ARROWS,
  [_SYMBOLS]        = LAYER_TIMEOUT_SYMBOLS,
  [_BRACKETS]       = LAYER_TIMEOUT_BRACKETS,
  [_FUNCTION_KEYS]  = LAYER_TIMEOUT_FUNCTION_KEYS,
  [_SHORTCUTS]      = LAYER_TIMEOUT_SHORTCUTS,
};

// LYR_TMO switches the timeouts of every layer but Media on and off. Saved in
// the user EEPROM word as "off", so a fresh EEPROM means on.
#define LAYER_TIMEOUTS_OFF_BIT 0x1

static void layer_timeout_task(void) {
  uint32_t idle = TIMER_DIFF_32(timer_read32(), last_press_time);
  for (uint8_t layer = 0; layer < ARRAY_SIZE(layer_timeouts); layer++) {
    uint32_t timeout = layer_timeouts[layer];
    if (timeout == 0 || !is_layer_locked(layer)) continue;
    if (layer != _MEDIA && !layer_timeouts_on) continue;
    if (idle >= timeout) {
      layer_lock_off(layer);
    }
  }
}

static void toggle_layer_timeouts(void) {
  layer_timeouts_on = !layer_timeouts_on;
  uint32_t ee = eeconfig_read_user();
  ee = layer_timeouts_on ? (ee & ~LAYER_TIMEOUTS_OFF_BIT) : (ee | LAYER_TIMEOUTS_OFF_BIT);
  eeconfig_update_user(ee);
}

// The USB half sends the on/off state to the other half (which never sees
// key events) so the LYR_TMO LED is right on both. Resent every 500 ms in case
// the other half restarted.
static void layer_timeout_sync_handler(uint8_t in_len, const void *in_data, uint8_t out_len, void *out_data) {
  if (in_len == 1) {
    uint8_t flags     = *(const uint8_t *)in_data;
    layer_timeouts_on = flags & 0x1;
    sticky_shift_on   = flags & 0x2;
  }
}

static void layer_timeout_init(void) {
  layer_timeouts_on = !(eeconfig_read_user() & LAYER_TIMEOUTS_OFF_BIT);
  transaction_register_rpc(LAYER_TIMEOUT_SYNC, layer_timeout_sync_handler);
}

static void layer_timeout_sync_task(void) {
  static uint16_t last_sync = 0;
  static uint8_t  last_sent = 0x1;
  if (!is_keyboard_master()) return;
  uint8_t flags = (layer_timeouts_on ? 0x1 : 0) | (sticky_shift_on ? 0x2 : 0);
  if (flags == last_sent && timer_elapsed(last_sync) < 500) return;
  if (transaction_rpc_send(LAYER_TIMEOUT_SYNC, sizeof(flags), &flags)) {
    last_sent = flags;
    last_sync = timer_read();
  }
}

void housekeeping_task_user(void) {
  if (is_keyboard_master()) {
    layer_timeout_task();
    sticky_shift_task();
  }
  layer_timeout_sync_task();
}

// Tap dances: every dance is one row of tap_dance_actions[] below, giving
// what it does on tap, hold, double tap and double hold. Each action is a
// keycode, and three kinds are understood:
//   KC_X, LGUI(KC_C), ...  send that key (held while the dance key is held)
//   MO(layer)              layer on while held (unless Layer Lock locked it)
//   TO(layer)              move to that layer (locked, see move_to_layer())
//   OSL(layer)             one-shot layer, as core OSL() does: the next key
//                          press uses that layer (stays on while held).
//                          Tapping it 3 times sends double tap and then the
//                          one-shot; OSL_DANCE_LOCK_TAPS times locks the
//                          layer (Layer Lock); a single tap unlocks it. See
//                          dance_osl_taps().
//   KC_NO                  do nothing
// When tap is a key: double tap then pause with double tap == tap sends it
// twice, tapping it 3+ times quickly repeats it, and two taps interrupted by
// another key send it twice.
// When tap is OSL(): two taps interrupted by another key count as a double
// tap, so a quick double-tap Space followed by a letter types a space, not a
// shifted letter.
enum {
  SINGLE_TAP = 1,
  SINGLE_HOLD,
  DOUBLE_TAP,
  DOUBLE_HOLD,
  DOUBLE_SINGLE_TAP,
  MORE_TAPS
};

typedef struct {
  uint16_t tap;
  uint16_t hold;
  uint16_t double_tap;
  uint16_t double_hold;
  uint8_t  step; // which of the above fired, so reset can undo it
} dance_t;

static uint8_t dance_step(tap_dance_state_t *state) {
  if (state->count == 1) {
    if (state->interrupted || !state->pressed) return SINGLE_TAP;
    else return SINGLE_HOLD;
  } else if (state->count == 2) {
    if (state->interrupted) return DOUBLE_SINGLE_TAP;
    else if (state->pressed) return DOUBLE_HOLD;
    else return DOUBLE_TAP;
  }
  return MORE_TAPS;
}

static bool is_plain_key(uint16_t action) {
  return action != KC_NO && !IS_QK_MOMENTARY(action) && !IS_QK_TO(action) &&
         !IS_QK_ONE_SHOT_LAYER(action);
}

static void dance_press(uint16_t action) {
  if (action == KC_NO) {
    return;
  } else if (IS_QK_MOMENTARY(action)) {
    layer_on(QK_MOMENTARY_GET_LAYER(action));
  } else if (IS_QK_TO(action)) {
    move_to_layer(QK_TO_GET_LAYER(action));
  } else if (IS_QK_ONE_SHOT_LAYER(action)) {
    // Same calls core makes for an OSL() press: layer on until the next key,
    // and kept on while the dance key is held (cleared in dance_release()).
    set_oneshot_layer(QK_ONE_SHOT_LAYER_GET_LAYER(action), ONESHOT_START);
  } else {
    register_code16(action);
  }
}

static void dance_release(uint16_t action) {
  if (action == KC_NO || IS_QK_TO(action)) {
    return;
  } else if (IS_QK_ONE_SHOT_LAYER(action)) {
    // Dance key released: the one-shot layer now waits for the next key.
    clear_oneshot_layer_state(ONESHOT_PRESSED);
  } else if (IS_QK_MOMENTARY(action)) {
    if (!is_layer_locked(QK_MOMENTARY_GET_LAYER(action))) {
      layer_off(QK_MOMENTARY_GET_LAYER(action));
    }
  } else {
    unregister_code16(action);
  }
}

static void dance_on_each_tap(tap_dance_state_t *state, void *user_data) {
  dance_t *dance = (dance_t *)user_data;
  if (!is_plain_key(dance->tap)) {
    return;
  }
  if (state->count == 3) {
    tap_code16(dance->tap);
    tap_code16(dance->tap);
    tap_code16(dance->tap);
  } else if (state->count > 3) {
    tap_code16(dance->tap);
  }
}

static uint16_t dance_action(dance_t *dance) {
  switch (dance->step) {
    case SINGLE_TAP:        return dance->tap;
    case SINGLE_HOLD:       return dance->hold;
    case DOUBLE_TAP:        return dance->double_tap;
    case DOUBLE_HOLD:       return dance->double_hold;
    case DOUBLE_SINGLE_TAP: // see "When tap is OSL()" above
      return IS_QK_ONE_SHOT_LAYER(dance->tap) ? dance->double_tap : dance->tap;
    default:                return KC_NO;
  }
}

// Extra tap counts for dances whose tap is OSL(layer), e.g. TD_OSSFT_SPC:
//   3 taps: the double tap, then the one-shot. Typing a fast double-tap Space
//           and then tapping again for a capital (". The") gives exactly that.
//   OSL_DANCE_LOCK_TAPS taps (config.h): lock the layer, standing in for core
//           OSL()'s ONESHOT_TAP_TOGGLE lock (a Caps Lock-like Shift layer).
//           Uses Layer Lock, so a layer with a LAYER_TIMEOUT_* still times out
//           (Shift has none).
//   1 tap while locked: unlock only. Holds and double taps (Space) work as
//           normal while locked.
// Returns true if it handled this dance.
static bool dance_osl_taps(dance_t *dance, tap_dance_state_t *state) {
  uint8_t layer = QK_ONE_SHOT_LAYER_GET_LAYER(dance->tap);
  if (dance->step == SINGLE_TAP && is_layer_locked(layer)) {
    layer_lock_off(layer);
  } else if (state->count == OSL_DANCE_LOCK_TAPS) {
    layer_lock_on(layer);
  } else if (state->count == 3) {
    if (is_plain_key(dance->double_tap)) {
      tap_code16(dance->double_tap);
    }
    dance->step = SINGLE_TAP; // one-shot now; dance_reset() releases it
    dance_press(dance->tap);
    return true;
  } else {
    return false;
  }
  dance->step = 0; // so dance_reset() has nothing to release
  return true;
}

static void dance_finished(tap_dance_state_t *state, void *user_data) {
  dance_t *dance = (dance_t *)user_data;
  dance->step = dance_step(state);
  if (IS_QK_ONE_SHOT_LAYER(dance->tap) && dance_osl_taps(dance, state)) {
    return;
  }
  bool tap_twice = (dance->step == DOUBLE_SINGLE_TAP) ||
                   (dance->step == DOUBLE_TAP && dance->double_tap == dance->tap);
  if (tap_twice && is_plain_key(dance->tap)) {
    tap_code16(dance->tap);
  }
  dance_press(dance_action(dance));
}

static void dance_reset(tap_dance_state_t *state, void *user_data) {
  dance_t *dance = (dance_t *)user_data;
  wait_ms(10); // let the host see the press before the release
  dance_release(dance_action(dance));
  dance->step = 0;
}

#define DANCE(tap, hold, double_tap, double_hold) \
  { .fn = {dance_on_each_tap, dance_finished, dance_reset, NULL}, \
    .user_data = (void *)&((dance_t){tap, hold, double_tap, double_hold, 0}) }

tap_dance_action_t tap_dance_actions[] = {
  //                            tap          hold            double tap      double hold
  [DANCE_NUM_FN]        = DANCE(KC_NO,       MO(_NUMPAD),    KC_NO,          MO(_FUNCTION_KEYS)),
  [DANCE_SLSH_ARROWS]   = DANCE(KC_SLASH,    MO(_ARROWS),    KC_SLASH,       MO(_ARROWS)),
  [DANCE_CLIPBOARD]     = DANCE(LGUI(KC_C),  LGUI(KC_X),     LGUI(KC_V),     LGUI(KC_Z)),
  [DANCE_SAVE_UNDO]     = DANCE(LGUI(KC_S),  LGUI(KC_H),     LGUI(KC_Z),     LGUI(LSFT(KC_Z))),
  [DANCE_SPC_SHIFT]     = DANCE(KC_SPACE,    MO(_SHIFT),     KC_SPACE,       MO(_SHORTCUTS)),
  [DANCE_OSSFT_SPC]     = DANCE(OSL(_SHIFT), MO(_SHIFT),     KC_SPACE,       KC_SPACE),
  [DANCE_ENT_SHORTCUTS] = DANCE(KC_ENTER,    KC_ENTER,       TO(_MEDIA),     MO(_SHORTCUTS)),
  [DANCE_ARROWS]        = DANCE(KC_NO,       MO(_ARROWS),    KC_NO,          MO(_ARROWS)),
  [DANCE_NUM_ARROWS]    = DANCE(KC_NO,       MO(_NUMPAD),    TO(_ARROWS),    MO(_FUNCTION_KEYS)),
  [DANCE_A_S]           = DANCE(KC_A,        KC_S,           KC_A,           KC_LEFT_SHIFT),
  [DANCE_O_N]           = DANCE(KC_O,        KC_N,           KC_O,           KC_RIGHT_CTRL),
  [DANCE_E_T]           = DANCE(KC_E,        KC_T,           KC_E,           KC_RIGHT_ALT),
  [DANCE_U_H]           = DANCE(KC_U,        KC_H,           KC_U,           KC_LEFT_GUI),
  [DANCE_SCLN_Z]        = DANCE(KC_SCLN,     KC_Z,           KC_COLN,        KC_NO),
  [DANCE_K_M]           = DANCE(KC_K,        KC_M,           KC_K,           KC_TAB),
  [DANCE_X_B]           = DANCE(KC_X,        KC_B,           KC_X,           KC_ESCAPE),
  [DANCE_QW_A]          = DANCE(KC_A,        KC_NO,          KC_A,           KC_LEFT_SHIFT),
  [DANCE_QW_S]          = DANCE(KC_S,        KC_NO,          KC_S,           KC_LEFT_CTRL),
  [DANCE_QW_D]          = DANCE(KC_D,        KC_NO,          KC_D,           KC_LEFT_ALT),
  [DANCE_QW_F]          = DANCE(KC_F,        KC_NO,          KC_F,           KC_LEFT_GUI),
  [DANCE_QW_ARROWS]     = DANCE(KC_NO,       MO(_ARROWS),    KC_NO,          MO(_ARROWS)),
  [DANCE_ENT_NUM]       = DANCE(KC_ENTER,    KC_NO,          KC_ENTER,       MO(_NUMPAD)),
  [DANCE_7_LPRN]        = DANCE(KC_7,        KC_LPRN,        KC_7,           KC_LBRC),
  [DANCE_9_RPRN]        = DANCE(KC_9,        KC_RPRN,        KC_9,           KC_RBRC),
  [DANCE_0_DOT_L]       = DANCE(KC_0,        KC_DOT,         KC_UNDS,        KC_LEFT_SHIFT),
  [DANCE_4_SLSH]        = DANCE(KC_4,        KC_SLASH,       KC_4,           KC_LEFT_CTRL),
  [DANCE_5_MINS_L]      = DANCE(KC_5,        KC_MINUS,       KC_5,           KC_LEFT_ALT),
  [DANCE_6_ASTR]        = DANCE(KC_6,        KC_ASTR,        KC_6,           KC_LEFT_GUI),
  [DANCE_HASH_ESC_L]    = DANCE(KC_HASH,     KC_ESCAPE,      KC_HASH,        TO(_DVORAK)),
  [DANCE_4_ASTR]        = DANCE(KC_4,        KC_ASTR,        KC_4,           KC_RIGHT_GUI),
  [DANCE_5_MINS_R]      = DANCE(KC_5,        KC_MINUS,       KC_5,           KC_RIGHT_ALT),
  [DANCE_6_SLSH]        = DANCE(KC_6,        KC_SLASH,       KC_6,           KC_RIGHT_CTRL),
  [DANCE_0_DOT_R]       = DANCE(KC_0,        KC_DOT,         KC_UNDS,        KC_RIGHT_SHIFT),
  [DANCE_HASH_ESC_R]    = DANCE(KC_HASH,     KC_ESCAPE,      KC_HASH,        TO(_DVORAK)),
  [DANCE_SLSH_ESC]      = DANCE(KC_SLASH,    KC_ESCAPE,      KC_BSLS,        KC_NO),
  [DANCE_ENT_L]         = DANCE(KC_ENTER,    LSFT(KC_ENTER), LGUI(KC_ENTER), KC_NO),
  [DANCE_ENT_R]         = DANCE(KC_ENTER,    RSFT(KC_ENTER), RGUI(KC_ENTER), KC_NO),
  [DANCE_SFT_ALT]       = DANCE(KC_NO,       KC_LEFT_SHIFT,  KC_NO,          KC_LEFT_ALT),
  [DANCE_F6_GUI]        = DANCE(KC_F6,       KC_LEFT_GUI,    KC_F6,          LGUI(KC_F6)),
  [DANCE_SFT_CTL]       = DANCE(KC_NO,       KC_LEFT_SHIFT,  KC_NO,          KC_LEFT_CTRL),
  // Home/End: hold = word jump (repeats), double tap = line start/end (macOS)
  [DANCE_HOME]          = DANCE(KC_HOME,     LALT(KC_LEFT),  LGUI(KC_LEFT),  KC_NO),
  [DANCE_END]           = DANCE(KC_END,      LALT(KC_RIGHT), LGUI(KC_RIGHT), KC_NO),
  [DANCE_SHOME]         = DANCE(KC_HOME,     LSFT(LALT(KC_LEFT)),  LSFT(LGUI(KC_LEFT)),  KC_NO),
  [DANCE_SEND]          = DANCE(KC_END,      LSFT(LALT(KC_RIGHT)), LSFT(LGUI(KC_RIGHT)), KC_NO),
};

// Tap/hold table: what each TH_* key sends on tap and on hold. A TO(layer)
// entry moves to that layer instead of sending a key.
typedef struct {
  uint16_t key;
  uint16_t tap;
  uint16_t hold;
} tap_hold_t;

static const tap_hold_t tap_holds[] = {
  {TH_Q_ESC,         KC_Q,                KC_ESCAPE},
  {TH_K_TAB,         KC_K,                KC_TAB},
  {TH_ESC_TAB,       KC_ESCAPE,           KC_TAB},
  {TH_SLSH_BSLS,     KC_SLASH,            KC_BSLS},
  {TH_MINS_UNDS,     KC_MINUS,            KC_UNDS},
  {TH_M_TAB,         KC_M,                KC_TAB},
  {TH_V_ESC,         KC_V,                KC_ESCAPE},
  {TH_CAP_A_LSFT,    LSFT(KC_A),          KC_LEFT_SHIFT},
  {TH_CAP_O_LCTL,    LSFT(KC_O),          KC_LEFT_CTRL},
  {TH_CAP_E_LALT,    LSFT(KC_E),          KC_LEFT_ALT},
  {TH_CAP_U_LGUI,    LSFT(KC_U),          KC_LEFT_GUI},
  {TH_CAP_H_RGUI,    LSFT(KC_H),          KC_RIGHT_GUI},
  {TH_CAP_T_LALT,    LSFT(KC_T),          KC_LEFT_ALT},
  {TH_CAP_N_RCTL,    LSFT(KC_N),          KC_RIGHT_CTRL},
  {TH_CAP_S_RSFT,    LSFT(KC_S),          KC_RIGHT_SHIFT},
  {TH_QUOT_L,        KC_QUOTE,            KC_L},
  {TH_COMM_R,        KC_COMMA,            KC_R},
  {TH_DOT_C,         KC_DOT,              KC_C},
  {TH_P_G,           KC_P,                KC_G},
  {TH_Y_F,           KC_Y,                KC_F},
  {TH_I_D,           KC_I,                KC_D},
  {TH_Q_V,           KC_Q,                KC_V},
  {TH_J_W,           KC_J,                KC_W},
  {TH_BASE_MEDIA,    TO(_DVORAK),         TO(_MEDIA)},
  {TH_ENT_TAB,       KC_ENTER,            KC_TAB},
  {TH_8_DOT,         KC_8,                KC_DOT},
  {TH_COMM_COLN,     KC_COMMA,            KC_COLN},
  {TH_1_DOT,         KC_1,                KC_DOT},
  {TH_2_PLUS,        KC_2,                KC_PLUS},
  {TH_3_TAB,         KC_3,                KC_TAB},
  {TH_COMM_SPC,      KC_COMMA,            KC_SPACE},
  {TH_0_DOT,         KC_0,                KC_DOT},
  {TH_7_LBRC,        KC_7,                KC_LBRC},
  {TH_9_RBRC,        KC_9,                KC_RBRC},
  {TH_1_TAB,         KC_1,                KC_TAB},
  {TH_BASE_LGUI,     TO(_DVORAK),         KC_LEFT_GUI},
  {TH_BASE_RGUI,     TO(_DVORAK),         KC_RIGHT_GUI},
  {TH_QUES_TAB,      KC_QUES,             KC_TAB},
  {TH_BSLS_ESC,      KC_BSLS,             KC_ESCAPE},
  {TH_HASH_TAB,      KC_HASH,             KC_TAB},
  {TH_GRV_BASE,      KC_GRAVE,            TO(_DVORAK)},
  {TH_SPC_TAB,       KC_SPACE,            KC_TAB},
  {TH_LCBR_LABK,     KC_LCBR,             KC_LABK},
  {TH_RCBR_RABK,     KC_RCBR,             KC_RABK},
  {TH_HASH_ESC,      KC_HASH,             KC_ESCAPE},
  {TH_LPRN_LCBR,     KC_LPRN,             KC_LCBR},
  {TH_RPRN_RCBR,     KC_RPRN,             KC_RCBR},
  {TH_RABK_LABK,     KC_RABK,             KC_LABK},
  {TH_F12_ESC,       KC_F12,              KC_ESCAPE},
  {TH_NEWTAB_REOPEN, LGUI(KC_T),          LGUI(LSFT(KC_T))},
  {TH_UNDO_REDO,     LGUI(KC_Z),          LGUI(LSFT(KC_Z))},
};

static const tap_hold_t *find_tap_hold(uint16_t keycode) {
  for (uint8_t i = 0; i < ARRAY_SIZE(tap_holds); i++) {
    if (tap_holds[i].key == keycode) {
      return &tap_holds[i];
    }
  }
  return NULL;
}

static void send_tap_hold_action(uint16_t action, bool pressed) {
  if (IS_QK_TO(action)) {
    if (pressed) {
      move_to_layer(QK_TO_GET_LAYER(action));
    }
  } else if (pressed) {
    register_code16(action);
  } else {
    unregister_code16(action);
  }
}

// Caps Word for TH_* keys. QMK runs process_record_user() before Caps Word,
// and the TH_* branch there returns false, so Caps Word never sees these keys:
// Q, K and M typed lowercase mid-word, and Esc/Tab holds didn't end it. This
// does what Caps Word would do, using the key's real action (not its LT() tag).
// https://docs.qmk.fm/features/caps_word#customizing-word-breaking
static void caps_word_tap_hold(uint16_t action) {
  if (!is_caps_word_on() || IS_QK_TO(action)) {
    return; // layer switches don't affect Caps Word, like QMK's own TO()
  }
#if CAPS_WORD_IDLE_TIMEOUT > 0
  caps_word_reset_idle_timer();
#endif
  // Shift-only chords (the Shift layer's TH_CAP_* taps, e.g. LSFT(KC_Q)) count
  // as their letter, so they don't end Caps Word. Low 4 bits: Ctrl/Shift/Alt/Gui.
  if (IS_QK_MODS(action) && (QK_MODS_GET_MODS(action) & 0x0F) == MOD_LSFT) {
    action = QK_MODS_GET_BASIC_KEYCODE(action);
  }
  const uint8_t mods = get_mods() | get_oneshot_mods();
  clear_weak_mods();
  if (!(mods & ~(MOD_MASK_SHIFT | MOD_BIT(KC_RALT))) && caps_word_press_user(action)) {
    send_keyboard_report(); // applies the weak Shift caps_word_press_user() added
  } else {
    caps_word_off();
  }
}

// Flow Tap: which keys count as "typing". Same as QMK's default, except TH_*
// keys are judged by what they really tap (their LT() keycode is only a tag).
// https://docs.qmk.fm/tap_hold#is-flow-tap-key
bool is_flow_tap_key(uint16_t keycode) {
  if ((get_mods() & (MOD_MASK_CG | MOD_MASK_ALT)) != 0) {
    return false; // Disable Flow Tap on hotkeys.
  }
  const tap_hold_t *tap_hold = find_tap_hold(keycode);
  keycode = tap_hold ? tap_hold->tap : get_tap_keycode(keycode);
  if (IS_QK_MODS(keycode)) {
    keycode = QK_MODS_GET_BASIC_KEYCODE(keycode); // e.g. LSFT(KC_A) on the shift layer
  }
  switch (keycode) {
    case KC_SPC:
    case KC_A ... KC_Z:
    case KC_DOT:
    case KC_COMM:
    case KC_SCLN:
    case KC_SLSH:
      return true;
  }
  return false;
}

// Shorter tapping term for the Enter/Space tap dances (and the one-shot
// Shift/Space one), so a lone tap is sent sooner (a tap dance waits the full
// term before sending a lone tap). This also
// means holds and double taps on these keys have to be quicker.
// https://docs.qmk.fm/tap_hold#tapping-term
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case TD_SPC_SHIFT:
    case TD_OSSFT_SPC:
    case TD_ENT_SHORTCUTS:
    case TD_ENT_NUM:
    case TD_ENT_L:
    case TD_ENT_R:
      return TAPPING_TERM_ENTER_SPACE;
    default:
      return TAPPING_TERM;
  }
}

// ---- Sticky home row mods (not a QMK feature; custom code) ----
//
// Hold a home row mod on its own past the tapping term, release it without
// pressing anything else, and the mod becomes a one-shot mod for the next key.
// Example: hold U (Cmd) for ~300 ms, let go, then tap H -> Cmd+H.
//
// How it works:
//   1. When a mod-tap key settles as a HOLD (tap.count == 0 on press), remember
//      it as the "candidate" and start a timer.
//   2. If ANY other key is pressed while it's held, drop the candidate -- the
//      mod was used normally (e.g. Cmd+C), so there's nothing to make sticky.
//   3. When the candidate is released, and it's been held less than
//      HRM_STICKY_MAX_MS, arm its mod(s) with add_oneshot_mods().
//
// Notes:
//   - A quick tap (under TAPPING_TERM) still types the letter; only a settled
//     hold can arm. The one-shot is armed in post_process_record_user(), after
//     QMK has unregistered the held mod, so the OS just sees a lone Cmd
//     press/release (harmless). See arm_sticky_hrm() for why that order matters.
//   - Holds longer than HRM_STICKY_MAX_MS (config.h) don't arm. The keyboard
//     can't see mouse clicks, so without this cap a Cmd+click would leave a
//     stray one-shot Cmd waiting for the next key.
//   - The armed mod times out after ONESHOT_TIMEOUT like other one-shots.
//   - Only mod-taps whose tap key is a letter count (the Dvorak home row, incl.
//     Hyper/Meh on I/D, and the QWERTY right-hand mods). Not covered: thumb
//     mod-taps like LSFT_T(KC_SPACE), the QWERTY left-hand tap dances, and the
//     TH_CAP_* layer-tap keys on the Shift layer.
static uint16_t sticky_hrm_keycode = KC_NO; // candidate mod-tap, or KC_NO
static uint16_t sticky_hrm_timer   = 0;     // when the candidate settled as a hold

// True for mod-tap keys that tap a letter, i.e. the home row mods.
static bool is_sticky_hrm(uint16_t keycode) {
  return IS_QK_MOD_TAP(keycode) && QK_MOD_TAP_GET_TAP_KEYCODE(keycode) >= KC_A &&
         QK_MOD_TAP_GET_TAP_KEYCODE(keycode) <= KC_Z;
}

// Called for every key event from process_record_user(), before anything that
// might return early, so step 2 sees every other key press.
static void update_sticky_hrm(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed) {
    if (is_sticky_hrm(keycode) && record->tap.count == 0) {
      // Step 1: a home row mod just settled as a hold.
      sticky_hrm_keycode = keycode;
      sticky_hrm_timer   = timer_read();
    } else {
      // Step 2: another key was pressed (or a home row mod was tapped).
      sticky_hrm_keycode = KC_NO;
    }
  }
}

// Step 3 runs from post_process_record_user(), i.e. AFTER core has handled
// the mod-tap release. Core's release sends a keyboard report, and any
// one-shot mods armed by then go into it, so the host would see the mod as
// still held. QMK's one-shot timeout only clears the mod internally and sends
// no report, so the host would keep that mod held until the next key press.
// Arming after the release keeps the one-shot internal until the next key
// uses it, the same way QMK's own OSM() does.
static void arm_sticky_hrm(uint16_t keycode, keyrecord_t *record) {
  if (!record->event.pressed && keycode == sticky_hrm_keycode) {
    // Step 3: the candidate was released with nothing else pressed.
    sticky_hrm_keycode = KC_NO;
    if (record->tap.count == 0 && timer_elapsed(sticky_hrm_timer) < HRM_STICKY_MAX_MS) {
      // Mod-tap keycodes store mods in 5 bits (bit 4 = right-hand mods), but
      // add_oneshot_mods() wants the 8-bit HID mask (right mods in the top 4
      // bits), so shift the right-hand ones up.
      uint8_t mods = QK_MOD_TAP_GET_MODS(keycode);
      add_oneshot_mods((mods & 0x10) ? (mods & 0x0F) << 4 : mods);
    }
  }
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
  arm_sticky_hrm(keycode, record);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  update_sticky_hrm(keycode, record); // must run first: sees every key event
  const tap_hold_t *tap_hold = find_tap_hold(keycode);
  if (tap_hold) {
    const uint16_t action = record->tap.count > 0 ? tap_hold->tap : tap_hold->hold;
    if (record->event.pressed) {
      caps_word_tap_hold(action);
    }
    send_tap_hold_action(action, record->event.pressed);
    return false;
  }
  // Layer keys that leave a layer on, rerouted through Layer Lock so they
  // time out (see move_to_layer()).
  switch (keycode) {
    case LYR_TMO:
      if (record->event.pressed) {
        toggle_layer_timeouts();
      }
      return false;
    case LED_TOG:
      if (record->event.pressed) {
        toggle_leds();
      }
      return false;
    case STKY_SFT:
      if (record->event.pressed) {
        sticky_shift_set(!sticky_shift_on);
      }
      return false;
    case DEL_WBAK:
    case DEL_WFWD: {
      // Registered (not tapped) so holding the combo repeats. The chord is
      // remembered so release matches press even if the OS guess changes.
      static uint16_t del_word_chord = KC_NO;
      if (record->event.pressed) {
        os_variant_t os  = detected_host_os();
        uint16_t     key = keycode == DEL_WBAK ? KC_BSPC : KC_DELETE;
        del_word_chord   = (os == OS_MACOS || os == OS_IOS) ? LALT(key) : LCTL(key);
        register_code16(del_word_chord);
      } else {
        unregister_code16(del_word_chord);
      }
      return false;
    }
    case QK_TO ... QK_TO_MAX:
      if (record->event.pressed) {
        move_to_layer(QK_TO_GET_LAYER(keycode));
      }
      return false;
    case QK_TOGGLE_LAYER ... QK_TOGGLE_LAYER_MAX: { // TG(), e.g. the arrows combos
      uint8_t layer = QK_TOGGLE_LAYER_GET_LAYER(keycode);
      if (is_letter_layer(layer)) {
        return true;
      }
      if (record->event.pressed) {
        layer_lock_invert(layer);
      }
      return false;
    }
    case QK_LAYER_TAP_TOGGLE ... QK_LAYER_TAP_TOGGLE_MAX: // TT(), e.g. TT(_MEDIA)
      // Core toggles the layer on at the release of the TAPPING_TOGGLE-th
      // tap. Lock it there instead; Layer Lock then unlocks it on the next
      // press of the same key.
      if (!record->event.pressed && record->tap.count == TAPPING_TOGGLE) {
        layer_lock_on(QK_LAYER_TAP_TOGGLE_GET_LAYER(keycode));
        return false;
      }
      return true;
    case QK_ONE_SHOT_LAYER ... QK_ONE_SHOT_LAYER_MAX: { // OSL(), e.g. OSL(_SYMBOLS)
      // Core locks a one-shot layer at the release of the
      // ONESHOT_TAP_TOGGLE-th tap. Use Layer Lock instead (it also cancels the
      // one-shot), and unlock on the next press. Letter layers such as
      // OSL(_SHIFT) keep core behaviour.
      static bool unlocking = false; // swallow the release of an unlocking press
      uint8_t layer = QK_ONE_SHOT_LAYER_GET_LAYER(keycode);
      if (is_letter_layer(layer)) {
        return true;
      }
      if (record->event.pressed) {
        if (is_layer_locked(layer)) {
          layer_lock_off(layer);
          unlocking = true;
          return false;
        }
      } else {
        if (unlocking) {
          unlocking = false;
          return false;
        }
        if (record->tap.count >= ONESHOT_TAP_TOGGLE) {
          layer_lock_on(layer);
          return false;
        }
      }
      return true;
    }
  }
  return true;
}

