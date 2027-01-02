// clang-format off
/*
 * LAYER DEFINITIONS
 */
#define NOTED 0
#define QWERT 1
#define NUMS 2
#define NAVI 3
#define PNTR 4
#define SYMB 5
#define CONF 6

// ==================================================================================
// BOARD-LAYOUT-WRAPPER (Entkopplung von physischer Tastenanzahl & logischen
// Layern)
// ==================================================================================
#define LAYOUT_42( \
    EXT_TL, TOP_L, TOP_R, EXT_TR, \
    EXT_ML, MID_L, MID_R, EXT_MR, \
    EXT_BL, BOT_L, BOT_R, EXT_BR, \
    THUMBS \
) \
    EXT_TL  TOP_L  TOP_R  EXT_TR \
    EXT_ML  MID_L  MID_R  EXT_MR \
    EXT_BL  BOT_L  BOT_R  EXT_BR \
    THUMBS

#define LAYOUT_36( \
    EXT_TL, TOP_L, TOP_R, EXT_TR, \
    EXT_ML, MID_L, MID_R, EXT_MR, \
    EXT_BL, BOT_L, BOT_R, EXT_BR, \
    THUMBS \
) \
    TOP_L  TOP_R \
    MID_L  MID_R \
    BOT_L  BOT_R \
    THUMBS

#ifndef BOARD_LAYOUT
  #define BOARD_LAYOUT LAYOUT_42
#endif

// ==================================================================================
// VORDEFINIERTE POSITIONS-SETS FÜR TIMELESS HRMs & LAYER-TAPS
// ==================================================================================
// Standard-Split 3x6+3 (42 Tasten, z.B. Corne, Toucan)
#define KEYS_L_3x6_3 0 1 2 3 4 5  12 13 14 15 16 17  24 25 26 27 28 29  36 37 38 39 40 41
#define KEYS_R_3x6_3 6 7 8 9 10 11  18 19 20 21 22 23  30 31 32 33 34 35  36 37 38 39 40 41

// Standard-Split 3x5+3 / 3x5+2 (36 bzw. 34 Tasten, z.B. Corne 5-Col, Sweep)
#define KEYS_L_3x5 0 1 2 3 4  10 11 12 13 14  20 21 22 23 24
#define KEYS_R_3x5 5 6 7 8 9  15 16 17 18 19  25 26 27 28 29

// Standard-Split 4x6+3 / 4x6+4 (54 bzw. 56 Tasten mit Zahlenreihe, z.B. Sofle, Lily58)
#define KEYS_L_4x6 0 1 2 3 4 5  12 13 14 15 16 17  24 25 26 27 28 29  36 37 38 39 40 41
#define KEYS_R_4x6 6 7 8 9 10 11  18 19 20 21 22 23  30 31 32 33 34 35  42 43 44 45 46 47

// Fallbacks, falls das Board nichts eigenes definiert
#ifndef KEYS_L
  #define KEYS_L KEYS_L_3x6_3
#endif

#ifndef KEYS_R
  #define KEYS_R KEYS_R_3x6_3
#endif

// ==================================================================================
// LOGISCHE ANPASSUNGEN FÜR BOARDS OHNE AUSSENSPALTEN
// ==================================================================================
// Bei Bedarf in der <board>.keymap VOR dem #include "common.keymap" aktivieren:
// #define HAS_NO_OUTER_COLS

#ifdef HAS_NO_OUTER_COLS
#  define KEY_NOTED_O &ltl SYMB DE_O
#  define KEY_NOTED_D &ltr SYMB DE_D
#  define KEY_QWERT_G &ltl SYMB DE_G
#  define KEY_QWERT_H &ltr SYMB DE_H
#  ifndef POS_RT3
#    define POS_RT3 8  // NOTED: L | QWERT: O | SYMB: =
#    define POS_RT4 9  // NOTED: F | QWERT: P | SYMB: &
#    define POS_RM3 18 // NOTED: R | QWERT: L | SYMB: -
#    define POS_RM4 19 // NOTED: H | QWERT: Ö | SYMB: :
#  endif
#else
#  define KEY_NOTED_O &kp DE_O
#  define KEY_NOTED_D &kp DE_D
#  define KEY_QWERT_G &kp DE_G
#  define KEY_QWERT_H &kp DE_H
#endif

// ==================================================================================
// FUNKTIONSBLÖCKE & HILFSMAKROS
// ==================================================================================
#define _SYSTEM_STUFF_L_____ &studio_unlock &sys_reset &bootloader
#define _SYSTEM_STUFF_R_____ &bootloader &sys_reset &ext_power EP_TOG
#define _LAYER_SELECTORS_______            &none &none &to QWERT &to NOTED
#define _BLUETOOTH_CONTROLS__________      &bt BT_CLR &bt BT_PRV &bt BT_SEL 0 &bt BT_NXT &out OUT_TOG
#define _MOUSE_CONTROLS_UPPER_____________ &msc SCRL_DOWN &mkp MB4 &mmv MOVE_UP &mkp MB5 &msc SCRL_UP
#define _MOUSE_CONTROLS_LOWER_____________ &msc SCRL_LEFT &mmv MOVE_LEFT &mmv MOVE_DOWN &mmv MOVE_RIGHT &msc SCRL_RIGHT
#define _MEDIA_CONTROLS______________      &kp C_RW &kp C_PREV &kp C_PP &kp C_NEXT &kp C_FF
#define _SOUND_CONTROLS______________      &kp C_EJECT &kp C_VOL_DN &kp C_MUTE &kp C_VOL_UP &kp C_AL_CONTROL_PANEL
#define _VIDEO_CONTROLS__                  &kp C_BRI_DN &kp C_BRI_AUTO &kp C_BRI_UP

#define DBL_NONE &none &none
#define DBL_TRANS &trans &trans
#define TRI_TRANS &trans DBL_TRANS
#define FIVE_TRANS DBL_TRANS TRI_TRANS

#define BASE_TOP_ADD &kp BSPC
#define BASE_MID_ADD &lt SYMB ESC
#define BASE_BOT_ADD &kp LSHFT

// ==================================================================================
// DAUMEN-BAUSTEINE
// ==================================================================================
#define BASE_THUMBS_L &lt NAVI ESC  &bpm RET  &lt NUMS TAB
#define BASE_THUMBS_R &nav_lt NAVI BSPC &kp SPACE &lt NUMS DEL
#define BASE_THUMBS   BASE_THUMBS_L BASE_THUMBS_R
#define ADD_THUMBS_L  &mo CONF      &trans    &mo CONF

// ==================================================================================
// LAYER: NOTED
// ==================================================================================
#define NOTED_TOP_L &kp DE_Z &kp DE_Y &kp DE_U &kp DE_A &kp DE_Q
#define NOTED_MID_L &hml LGUI C &hml LALT S &hml_s LSHFT I &hml LCTRL E KEY_NOTED_O
#define NOTED_BOT_L &lt PNTR DE_V &kp DE_X &kp DE_UE &kp DE_AE &kp DE_OE

#define NOTED_TOP_R &kp DE_P &kp DE_B &kp DE_M &kp DE_L &kp DE_F
#define NOTED_MID_R KEY_NOTED_D &hmr RCTRL T &hmr_s RSHFT N &hmr LALT R &hmr RGUI H
#define NOTED_BOT_R &kp DE_W &kp DE_G &kp DE_COMMA &kp DE_DOT &lt PNTR DE_K

#define NOTED_EXT_TR &kp DE_J
#define NOTED_EXT_MR &sz_lt SYMB DE_SZ
#define NOTED_EXT_BR &mt RSHFT K_APP

// ==================================================================================
// LAYER: QWERT
// ==================================================================================
#define QWERT_TOP_L &kp DE_Q &kp DE_W &kp DE_E &kp DE_R &kp DE_T
#define QWERT_MID_L &hml LGUI A &hml LALT S &hml_s LSHFT D &hml LCTRL F KEY_QWERT_G
#define QWERT_BOT_L &lt PNTR DE_Y &kp DE_X &kp DE_C &kp DE_V &kp DE_B

#define QWERT_TOP_R &kp DE_Z &kp DE_U &kp DE_I &kp DE_O &kp DE_P
#define QWERT_MID_R KEY_QWERT_H &hmr RCTRL J &hmr_s RSHFT K &hmr LALT L &hmr LGUI DE_OE
#define QWERT_BOT_R &kp DE_N &kp DE_M &kp DE_COMMA &kp DE_DOT &sz_lt PNTR DE_SZ

#define QWERT_EXT_TR &kp DE_UE
#define QWERT_EXT_MR &lt SYMB DE_AE
#define QWERT_EXT_BR &mt RSHFT K_APP

// ==================================================================================
// LAYER: NUMS
// ==================================================================================
#define NUMS_TOP_L &kp F1 &kp F2 &kp F3 &kp F4 &kp F5
#define NUMS_MID_L &hml LGUI F6 &hml LALT F7 &hml LSHFT F8 &hml LCTRL F9 &kp F10
#define NUMS_BOT_L &kp F11 &kp F12 &kp F13 &kp F14 &kp F15

#define NUMS_TOP_R &kp DE_STAR &kp N7 &kp N8 &kp N9 &kp DE_FSLH
#define NUMS_MID_R &kp DE_PLUS &hmr RCTRL N4 &hmr RSHFT N5 &hmr LALT N6 &hmr RGUI DE_MINUS
#define NUMS_BOT_R &kp DE_COLON &kp N1 &kp N2 &kp N3 &kp DE_SCLN

#define NUMS_EXT_TR &kp DE_PND
#define NUMS_EXT_MR &kp DE_EURO
#define NUMS_EXT_BR &kp DE_CENT

#define NUMS_THUMBS_R &kp DE_DOT &kp N0 &kp DE_COMMA
#define NUMS_THUMBS ADD_THUMBS_L NUMS_THUMBS_R

// ==================================================================================
// LAYER: NAVI
// ==================================================================================
#define NAVI_TOP_L &kp PG_UP &kp BSPC &kp UP &kp DEL &kp PG_DN
#define NAVI_MID_L &kp HOME &kp LEFT &kp DOWN &kp RIGHT &kp END
#define NAVI_BOT_L &kp CAPS &kp INS &caps_word &kp K_APP &kp PSCRN

#define NAVI_TOP_R &kp DE_LDAQ &kp DE_LSAQ &kp DE_RSAQ &kp DE_RDAQ &kp DE_ACUTE
#define NAVI_MID_R &kp DE_DEG &hmr LCTRL DE_MDOT &hmr LSHFT DE_SLQU &hmr LALT DE_LSQU &hmr LGUI DE_RSQU
#define NAVI_BOT_R &kp DE_NDSH &kp DE_MDSH &kp DE_DLQU &kp DE_LDQU &kp DE_RDQU

#define NAVI_THUMBS_R &kp DE_SECT &sk RALT &kp DE_SLNG
#define NAVI_THUMBS ADD_THUMBS_L NAVI_THUMBS_R

// ==================================================================================
// LAYER: MOUSE (PNTR)
// ==================================================================================
#define MOUSE_TOP_L _MOUSE_CONTROLS_UPPER_____________
#define MOUSE_MID_L _MOUSE_CONTROLS_LOWER_____________
#define MOUSE_BOT_L FIVE_TRANS

#define MOUSE_TOP_R FIVE_TRANS
#define MOUSE_MID_R FIVE_TRANS
#define MOUSE_BOT_R FIVE_TRANS

#define MOUSE_THUMBS_L &mkp MCLK &mkp LCLK &mkp RCLK
#define MOUSE_THUMBS_R &mkp LCLK &mkp MCLK &mkp RCLK
#define MOUSE_THUMBS MOUSE_THUMBS_L MOUSE_THUMBS_R

// ==================================================================================
// LAYER: SYMB
// ==================================================================================
#define SYMB_TOP_L &kp DE_ELLP &kp DE_UNDER &kp DE_LBKT &kp DE_RBKT &kp DE_CARET
#define SYMB_MID_L &kp DE_BSLH &kp DE_FSLH &kp DE_LBRC &kp DE_RBRC &kp DE_STAR
#define SYMB_BOT_L &kp DE_HASH &kp DE_DOLLAR &kp DE_PIPE &kp DE_TILDE &kp DE_GRAVE

#define SYMB_TOP_R &kp DE_EXCL &kp DE_LT &kp DE_GT &kp DE_EQUAL &kp DE_AMPS
#define SYMB_MID_R &kp DE_QUESTION &kp DE_LPAR &kp DE_RPAR &kp DE_MINUS &kp DE_COLON
#define SYMB_BOT_R &kp DE_PLUS &kp DE_PERCENT &kp DE_DQT &kp DE_SQT &kp DE_SCLN

#define SYMB_EXT_TR &kp DE_SECT
#define SYMB_EXT_MR &kp DE_AT
#define SYMB_EXT_BR &kp DE_SLNG

#define SYMB_THUMBS_L &kp ESC &kp RET &kp LG(DE_CARET)
#define SYMB_THUMBS_R &kp DE_AT &kp SPACE &kp DE_SECT
#define SYMB_THUMBS SYMB_THUMBS_L SYMB_THUMBS_R

// ==================================================================================
// LAYER: CONF
// ==================================================================================
#define CONF_TOP_L _BLUETOOTH_CONTROLS__________
#define CONF_MID_L _LAYER_SELECTORS_______ &none
#define CONF_BOT_L DBL_NONE _SYSTEM_STUFF_L_____

#define CONF_TOP_R _MEDIA_CONTROLS______________
#define CONF_MID_R _SOUND_CONTROLS______________
#define CONF_BOT_R _SYSTEM_STUFF_R_____ DBL_NONE

#define CONF_EXT_TR &bootloader
#define CONF_EXT_MR &sys_reset
#define CONF_EXT_BR &none

#define CONF_THUMBS_L &tog CONF &trans &tog CONF
#define CONF_THUMBS_R _VIDEO_CONTROLS__
#define CONF_THUMBS CONF_THUMBS_L CONF_THUMBS_R
