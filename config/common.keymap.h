/*
 * LAYER DEFINITIONS
 */
#define NOTED 0
#define QWERT 1
#define _MAC_ 2
#define SYMB 3
#define PNTR 4
#define NUMS 5
#define NAVI 6
#define CONF 7

// clang-format off
#define _SYSTEM_STUFF_L_____ &studio_unlock &sys_reset &bootloader
#define _SYSTEM_STUFF_R_____ &bootloader &sys_reset &ext_power EP_TOG
#define _LAYER_SELECTORS_______            &tog _MAC_ &none &to QWERT &to NOTED
#define _BLUETOOTH_CONTROLS__________      &bt BT_CLR &bt BT_PRV &bt BT_SEL 0 &bt BT_NXT &out OUT_TOG
#define _MOUSE_CONTROLS_UPPER_____________ &mkp MB4 &msc SCRL_DOWN &mmv MOVE_UP &msc SCRL_UP &mkp MB5
#define _MOUSE_CONTROLS_LOWER_____________ &msc SCRL_LEFT &mmv MOVE_LEFT &mmv MOVE_DOWN &mmv MOVE_RIGHT &msc SCRL_RIGHT
#define _MEDIA_CONTROLS______________      &kp C_RW &kp C_PREV &kp C_PP &kp C_NEXT &kp C_FF
#define _SOUND_CONTROLS______________      &kp C_EJECT &kp C_VOL_DN &kp C_MUTE &kp C_VOL_UP &kp C_AL_CONTROL_PANEL
#define _VIDEO_CONTROLS__                  &kp C_BRI_DN &kp C_BRI_AUTO &kp C_BRI_UP
// clang-format on

#define DBL_NONE &none &none
#define TRI_NONE &none DBL_NONE
#define DBL_TRANS &trans &trans
#define TRI_TRANS &trans DBL_TRANS
#define FIVE_TRANS DBL_TRANS TRI_TRANS
#define BASE_TOP_ADD &kp BSPC
#define BASE_MID_ADD &lt SYMB ESC
#define BASE_BOT_ADD &kp LSHFT

// ==================================================================================
// DIE GLOBALEN DAUMEN-BAUSTEINE
// ==================================================================================
// clang-format off
#define BASE_THUMBS_L &lt NAVI ESC  &mt LCTRL RET  &lt NUMS TAB
#define BASE_THUMBS_R &nav_lt NAVI  BSPC &kp SPACE &lt NUMS DEL
#define BASE_THUMBS   BASE_THUMBS_L BASE_THUMBS_R
#define ADD_THUMBS_L  &mo CONF      &trans         &mo CONF
// clang-format on

#define NOTED_TOP_L5 &kp DE_Z &kp DE_Y &kp DE_U &kp DE_A &kp DE_Q
#define NOTED_MID_L5 &mt LGUI C &mt LALT S &mt LSHFT I &mt LCTRL E &kp DE_O
#define NOTED_BOT_L5 &lt PNTR DE_V &kp DE_X &kp DE_UE &kp DE_AE &kp DE_OE
#define NOTED_TOP_R5 &kp DE_P &kp DE_B &kp DE_M &kp DE_L &kp DE_F
#define NOTED_MID_R5 &kp DE_D &mt RCTRL T &mt RSHFT N &mt LALT R &mt RGUI H
#define NOTED_BOT_R5 &kp DE_W &kp DE_G &kp DE_COMMA &kp DE_DOT &lt PNTR DE_K
#define NOTED_TOP_L BASE_TOP_ADD NOTED_TOP_L5
#define NOTED_MID_L BASE_MID_ADD NOTED_MID_L5
#define NOTED_BOT_L BASE_BOT_ADD NOTED_BOT_L5
#define NOTED_TOP_R NOTED_TOP_R5 &mt LALT DE_J
#define NOTED_MID_R NOTED_MID_R5 &sz_lt SYMB DE_SZ
#define NOTED_BOT_R NOTED_BOT_R5 &mt RSHFT K_APP

#define QWERT_TOP_L5 &kp DE_Q &kp DE_W &kp DE_E &kp DE_R &kp DE_T
#define QWERT_MID_L5 &mt LGUI A &mt LALT S &mt LSHFT D &mt LCTRL F &kp DE_G
#define QWERT_BOT_L5 &lt PNTR DE_Y &kp DE_X &kp DE_C &kp DE_V &kp DE_B
#define QWERT_TOP_R5 &kp DE_Z &kp DE_U &kp DE_I &kp DE_O &kp DE_P
#define QWERT_MID_R5 &kp DE_H &mt RCTRL J &mt RSHFT K &mt LALT L &mt LGUI DE_OE
#define QWERT_BOT_R5 &kp DE_N &kp DE_M &kp DE_COMMA &kp DE_DOT &sz_lt PNTR DE_SZ
#define QWERT_TOP_L BASE_TOP_ADD QWERT_TOP_L5
#define QWERT_MID_L BASE_MID_ADD QWERT_MID_L5
#define QWERT_BOT_L BASE_BOT_ADD QWERT_BOT_L5
#define QWERT_TOP_R QWERT_TOP_R5 &mt LALT DE_UE
#define QWERT_MID_R QWERT_MID_R5 &lt SYMB DE_AE
#define QWERT_BOT_R QWERT_BOT_R5 &mt RSHFT K_APP

// completely transparent layer, except the left middle thumb
#define MAC_TOP_L5 FIVE_TRANS
#define MAC_MID_L5 FIVE_TRANS
#define MAC_BOT_L5 FIVE_TRANS
#define MAC_TOP_R5 FIVE_TRANS
#define MAC_MID_R5 FIVE_TRANS
#define MAC_BOT_R5 FIVE_TRANS
#define MAC_TOP_L &trans MAC_TOP_L5
#define MAC_MID_L &trans MAC_MID_L5
#define MAC_BOT_L &trans MAC_BOT_L5
#define MAC_TOP_R MAC_TOP_R5 &trans
#define MAC_MID_R MAC_MID_R5 &trans
#define MAC_BOT_R MAC_BOT_R5 &trans
#define MAC_THUMBS_L &trans &mt LGUI RET &trans
#define MAC_THUMBS_R TRI_TRANS
#define MAC_THUMBS MAC_THUMBS_L MAC_THUMBS_R

// clang-format off
#define NUMS_TOP_L5 &kp F1 &kp F2 &kp F3 &kp F4 &kp F5
#define NUMS_MID_L5 &mt LGUI F6 &mt LALT F7 &mt LSHFT F8 &mt LCTRL F9 &kp F10
#define NUMS_BOT_L5 &kp F11 &kp F12 &kp F13 &kp F14 &kp F15
#define NUMS_TOP_R5 &kp DE_STAR &kp N7 &kp N8 &kp N9 &kp DE_FSLH
#define NUMS_MID_R5 &kp DE_PLUS &mt RCTRL N4 &mt RSHFT N5 &mt LALT N6 &mt RGUI DE_MINUS
#define NUMS_BOT_R5 &kp DE_COLON &kp N1 &kp N2 &kp N3 &kp DE_SCLN
// clang-format on
#define NUMS_TOP_L BASE_TOP_ADD NUMS_TOP_L5
#define NUMS_MID_L BASE_MID_ADD NUMS_MID_L5
#define NUMS_BOT_L BASE_BOT_ADD NUMS_BOT_L5
#define NUMS_TOP_R NUMS_TOP_R5 &kp DE_PND
#define NUMS_MID_R NUMS_MID_R5 &kp DE_EURO
#define NUMS_BOT_R NUMS_BOT_R5 &kp DE_CENT
#define NUMS_THUMBS_R &kp DE_DOT &kp N0 &kp DE_COMMA
#define NUMS_THUMBS ADD_THUMBS_L NUMS_THUMBS_R

// clang-format off
#define NAVI_TOP_L5 &kp PG_UP &kp BSPC &kp UP &kp DEL &kp PG_DN
#define NAVI_MID_L5 &kp HOME &kp LEFT &kp DOWN &kp RIGHT &kp END
#define NAVI_BOT_L5 &kp CAPS &kp INS &caps_word &kp K_APP &kp PSCRN
#define NAVI_TOP_R5 &kp DE_LDAQ &kp DE_LSAQ &kp DE_RSAQ &kp DE_RDAQ &kp DE_ACUTE
#define NAVI_MID_R5 &kp DE_DEG &mt LCTRL DE_MDOT &mt LSHFT DE_SLQU &mt LALT DE_LSQU &mt LGUI DE_RSQU
#define NAVI_BOT_R5 &kp DE_NDSH &kp DE_MDSH &kp DE_DLQU &kp DE_LDQU &kp DE_RDQU
// clang-format on
#define NAVI_TOP_L BASE_TOP_ADD NAVI_TOP_L5
#define NAVI_MID_L BASE_MID_ADD NAVI_MID_L5
#define NAVI_BOT_L BASE_BOT_ADD NAVI_BOT_L5
#define NAVI_TOP_R NAVI_TOP_R5 &none
#define NAVI_MID_R NAVI_MID_R5 &none
#define NAVI_BOT_R NAVI_BOT_R5 &none
#define NAVI_THUMBS_R &kp DE_SECT &sk RALT &kp DE_SLNG
#define NAVI_THUMBS ADD_THUMBS_L NAVI_THUMBS_R

#define MOUSE_TOP_L5 _MOUSE_CONTROLS_UPPER_____________
#define MOUSE_MID_L5 _MOUSE_CONTROLS_LOWER_____________
#define MOUSE_BOT_L5 FIVE_TRANS
#define MOUSE_TOP_R5 FIVE_TRANS
#define MOUSE_MID_R5 FIVE_TRANS
#define MOUSE_BOT_R5 FIVE_TRANS
#define MOUSE_TOP_L BASE_TOP_ADD MOUSE_TOP_L5
#define MOUSE_MID_L BASE_MID_ADD MOUSE_MID_L5
#define MOUSE_BOT_L BASE_BOT_ADD MOUSE_BOT_L5
#define MOUSE_TOP_R MOUSE_TOP_R5 &none
#define MOUSE_MID_R MOUSE_MID_R5 &none
#define MOUSE_BOT_R MOUSE_BOT_R5 &none
#define MOUSE_THUMBS_L &mkp MCLK &mkp LCLK &mkp RCLK
#define MOUSE_THUMBS_R &mkp LCLK &mkp RCLK &mkp MCLK
#define MOUSE_THUMBS MOUSE_THUMBS_L MOUSE_THUMBS_R

// clang-format off
#define SYMB_TOP_L5 &kp DE_ELLP &kp DE_UNDER &kp DE_LBKT &kp DE_RBKT &kp DE_CARET
#define SYMB_MID_L5 &kp DE_BSLH &kp DE_FSLH &kp DE_LBRC &kp DE_RBRC &kp DE_STAR
#define SYMB_BOT_L5 &kp DE_HASH &kp DE_DOLLAR &kp DE_PIPE &kp DE_TILDE &kp DE_GRAVE
#define SYMB_TOP_R5 &kp DE_EXCL &kp DE_LT &kp DE_GT &kp DE_EQUAL &kp DE_AMPS
#define SYMB_MID_R5 &kp DE_QUESTION &kp DE_LPAR &kp DE_RPAR &kp DE_MINUS &kp DE_COLON
#define SYMB_BOT_R5 &kp DE_PLUS &kp DE_PERCENT &kp DE_DQT &kp DE_SQT &kp DE_SCLN
// clang-format on
#define SYMB_TOP_L BASE_TOP_ADD SYMB_TOP_L5
#define SYMB_MID_L &kp ESC SYMB_MID_L5
#define SYMB_BOT_L BASE_BOT_ADD SYMB_BOT_L5
#define SYMB_TOP_R SYMB_TOP_R5 &kp DE_SLNG
#define SYMB_MID_R SYMB_MID_R5 &kp DE_AT
#define SYMB_BOT_R SYMB_BOT_R5 &kp DE_SECT
#define SYMB_THUMBS_L &kp ESC &kp RET &kp LG(DE_CARET)
#define SYMB_THUMBS_R &kp DE_AT &kp SPACE &kp DE_SECT
#define SYMB_THUMBS SYMB_THUMBS_L SYMB_THUMBS_R

#define CONF_TOP_L5 _BLUETOOTH_CONTROLS__________
#define CONF_MID_L5 _LAYER_SELECTORS_______ &none
#define CONF_BOT_L5 DBL_NONE _SYSTEM_STUFF_L_____
#define CONF_TOP_R5 _MEDIA_CONTROLS______________
#define CONF_MID_R5 _SOUND_CONTROLS______________
#define CONF_BOT_R5 _SYSTEM_STUFF_R_____ DBL_NONE
#define CONF_TOP_L &bootloader CONF_TOP_L5
#define CONF_MID_L &sys_reset CONF_MID_L5
#define CONF_BOT_L &none CONF_BOT_L5
#define CONF_TOP_R CONF_TOP_R5 &bootloader
#define CONF_MID_R CONF_MID_R5 &sys_reset
#define CONF_BOT_R CONF_BOT_R5 &none
// clang-format off
#define CONF_THUMBS_L &tog CONF &trans &tog CONF
// clang-format on
#define CONF_THUMBS_R _VIDEO_CONTROLS__
#define CONF_THUMBS CONF_THUMBS_L CONF_THUMBS_R
