#include "ba/data.h"

extern void _bswalk_entrypoint_22(PlayerState *, f32);
extern void _bsfirstp_entrypoint_25(PlayerState *, f32);

BaData_1 D_80801060_badata[4] = {{SFX_578_BANJO_OW_1, 22000, 1.0f}, {SFX_579_BANJO_OW_2, 22000, 1.0f}, {SFX_57A_BANJO_OW_3, 22000, 1.0f}, {SFX_57B_BANJO_OW_4, 22000, 1.0f}};
BaData_1 D_80801080_badata[4] = {{0x4000 + SFX_593_KAZOOIE_OW_1, 22000, 1.0f}, {0x4000 + SFX_594_KAZOOIE_OW_2, 22000, 1.0f}, {0x4000 + SFX_595_KAZOOIE_OW_3, 22000, 1.0f}, {0x4000 + SFX_596_KAZOOIE_OW_4, 22000, 1.0f}};
BaData_1 D_808010A0_badata[2] = {{SFX_50F_MUMBO_OW_1, 22000, 1.0f}, {SFX_510_MUMBO_OW_2, 22000, 1.0f}};
BaData_1 D_808010B0_badata[3] = {{SFX_567_GRUNTLING_NOISE_1, 22000, 1.2f}, {SFX_567_GRUNTLING_NOISE_1, 22000, 1.25f}, {SFX_567_GRUNTLING_NOISE_1, 22000, 1.3f}};
BaData_5 D_808010C8_badata[36] = {{D_80801060_badata, 4, 0.81f}, {D_80801080_badata, 4, 0.0f}, {D_80801060_badata,
    4, 0.81f}, {D_80801080_badata, 4, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata,
    4, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata,
    4, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata,
    4, 0.81f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata,
    4, 0.81f}, {D_80801060_badata, 4, 0.0f}, {D_80801080_badata, 4, 0.0f}, {D_808010A0_badata,
    2, 0.0f}, {D_808010A0_badata, 2, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata,
    4, 0.81f}, {D_80801060_badata, 4, 0.81f}, {D_80801060_badata, 4, 0.81f}, {D_80801080_badata,
    4, 0.4f}, {D_808010B0_badata, 3, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801080_badata,
    4, 0.0f}, {D_80801080_badata, 4, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata,
    4, 0.0f}, {D_80801060_badata, 4, 0.8f}, {D_80801060_badata, 4, 0.0f}, {D_80801060_badata,
    4, 0.0f}, {D_80801060_badata, 4, 0.0f}, {D_80801080_badata, 4, 0.0f}, {D_80801060_badata,
    4, 0.0f}};
BaData_1 D_80801278_badata[1] = {{SFX_43D_BANJO_HUI, 22000, 1.0f}};
BaData_1 D_80801280_badata[1] = {{0x4000 + SFX_43E_KAZOOIE_HEGH, 28000, 1.0f}};
BaData_1 D_80801288_badata[2] = {{SFX_511_MUMBO_JUMP, 22000, 1.0f}, {SFX_4D8_T_REX_JUMP_1, 22000, 1.35f}};
BaData_5 D_80801298_badata[36] = {{D_80801278_badata, 1, 0.81f}, {D_80801280_badata, 1, 0.0f}, {D_80801278_badata,
    1, 0.81f}, {D_80801280_badata, 1, 0.0f}, {D_80801278_badata, 1, 0.0f}, {D_80801278_badata,
    1, 0.0f}, {D_80801278_badata, 1, 0.0f}, {D_80801278_badata, 1, 0.0f}, {D_80801278_badata,
    1, 0.0f}, {D_80801278_badata, 1, 0.0f}, {D_80801278_badata, 1, 0.0f}, {D_80801278_badata,
    1, 0.81f}, {D_80801278_badata, 1, 0.0f}, {D_80801278_badata, 1, 0.0f}, {D_80801278_badata,
    1, 0.81f}, {D_80801278_badata, 1, 0.0f}, {D_80801280_badata, 1, 0.0f}, {D_80801288_badata,
    1, 0.0f}, {D_80801288_badata, 1, 0.0f}, {D_80801278_badata, 1, 0.81f}, {D_80801278_badata,
    1, 0.81f}, {D_80801278_badata, 1, 0.81f}, {D_80801278_badata, 1, 0.81f}, {D_80801280_badata,
    1, 0.4f}, {D_808010B0_badata, 3, 0.0f}, {D_80801278_badata, 1, 0.0f}, {D_80801280_badata,
    1, 0.0f}, {D_80801280_badata, 1, 0.0f}, {D_80801278_badata, 1, 0.0f}, {D_80801278_badata,
    1, 0.0f}, {D_80801278_badata, 1, 0.81f}, {D_80801278_badata, 1, 0.0f}, {D_80801278_badata,
    1, 0.0f}, {D_80801278_badata, 1, 0.0f}, {D_80801280_badata, 1, 0.0f}, {D_80801278_badata,
    1, 0.0f}};
s16 D_80801448_badata[36] = {142, 86, 388, 371, 86, 191, 86, 24, 86, 86, 126, 163, 86, 86, 176, 86, 314, 236,
    236, -1, 266, 280, 131, -1, 321, 333, 360, 314, 86, -1, 192, 86, 86, 191, 314,
    86};
s16 D_80801490_badata[36] = {50, 72, 381, 354, 45, 43, 1, 36, 21, 38, 357, 133, 79, 27, 179, 1, 187, 229, 240,
    249, 268, 282, 305, 310, 325, 337, 340, 349, 58, 204, 140, 364, 367, 43, 190,
    1};
s16 D_808014D8_badata[36] = {54, 72, 384, 223, 47, 47, 47, 47, 113, 47, 358, 136, 47, 47, 173, 47, 223, 233,
    233, 249, 262, 276, 305, 307, 318, 330, 340, 223, 58, 204, 136, 47, 47, 47, 223,
    47};
s16 D_80801520_badata[36] = {53, 74, 383, 189, 5, 5, 5, 5, 8, 5, 361, 135, 5, 5, 174, 5, 189, 232, 232, 249,
    263, 277, 305, 308, 319, 331, 340, 189, 58, 204, 135, 5, 5, 5, 189, 5};
BaData_2 D_80801568_badata[36] = {{62, 67, 67}, {256, 257, 257}, {385, 386, 386}, {377, 257, 257}, {14, 258, 65},
    {127, 258, 65}, {14, 258, 65}, {145, 258, 65}, {123, 258, 65}, {14, 258, 65},
    {125, 258, 258}, {137, 138, 138}, {14, 258, 65}, {14, 258, 65}, {175, 171, 171},
    {14, 259, 259}, {256, 257, 257}, {234, 235, 235}, {234, 235, 235}, {14, 258,
    65}, {265, 260, 260}, {279, 274, 274}, {301, 302, 302}, {301, 302, 302}, {320,
    316, 316}, {332, 328, 328}, {346, 302, 302}, {256, 257, 257}, {14, 258, 65},
    {204, 204, 204}, {396, 138, 138}, {14, 258, 65}, {14, 258, 65}, {127, 258, 65},
    {347, 257, 257}, {14, 258, 65}};
u8 D_80801640_badata[36] = {1, 1, 1, 0, 0, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0,
    0, 1, 0, 1, 1, 1, 0, 0, 0};
u8 D_80801664_badata[36] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0};
void (*D_80801688_badata[36])(PlayerState *, f32) = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    _bswalk_entrypoint_22,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    _bswalk_entrypoint_22,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    _bsfirstp_entrypoint_25,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    _bswalk_entrypoint_22
};
BaData_3 D_80801718_badata[36] = {{93, ASSET_355_ANIM_BSWASHER_JUMP, 1.0f, 0.5f, 0.5f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f, 0.0f, 1.0f}, {387, ASSET_5F_ANIM_BSSNOWBALL_MOVE, 0.3f, 0.0f,
    1.0f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f, 0.0f, 1.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE,
    0.35f, 0.0f, 1.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f},
    {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}, {155, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f,
    0.0f, 1.0f}, {157, ASSET_1E2_ANIM_BEE_JUMP, 1.0f, 0.34f, 0.34f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}, {152,
    ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}, {172, ASSET_122_ANIM_BSSTONEHEAD_JUMP, 1.0f, 0.63f, 0.63f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f,
    1.0f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f, 0.0f, 1.0f}, {245, ASSET_BB_ANIM_BSMUM_FALL, 1.0f, 0.57f, 0.57f}, {243, ASSET_BB_ANIM_BSMUM_FALL,
    1.0f, 0.57f, 0.57f}, {254, ASSET_1EF_ANIM_BSSTATUE_JUMP, 1.0f, 0.5f, 0.5f}, {261, ASSET_E5_ANIM_BSTNT_IDLE, 1.0f, 0.5f, 0.5f},
    {275, ASSET_ED_ANIM_BSVAN_JUMP, 1.0f, 0.35f, 0.35f}, {304, ASSET_12F_ANIM_BSSUB_MOVE, 0.5f, 0.5f, 0.5f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f,
    0.0f, 1.0f}, {317, ASSET_1D1_ANIM_BSTREX_JUMP, 1.0f, 0.71f, 0.71f}, {329, ASSET_1D1_ANIM_BSTREX_JUMP, 1.0f, 0.71f, 0.71f},
    {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f, 0.0f, 1.0f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f, 0.0f, 1.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f,
    0.0f, 1.0f}, {206, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}, {157, ASSET_1E2_ANIM_BEE_JUMP, 1.0f, 0.34f, 0.34f}, {152,
    ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f,
    1.0f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f, 0.0f, 1.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f, 0.0f, 1.0f}};
BaData_1 D_80801958_badata[36] = {{93, ASSET_356_ANIM_BSWASHER_IDLE, 0.38f}, {92, ASSET_280_ANIM_BSKAZSTILT_WALK, 0.38f}, {387, ASSET_5E_ANIM_BSSNOWBALL_IDLE, 0.38f}, {378, ASSET_AA_ANIM_BSKAZFLY, 0.38f}, {150, ASSET_57_ANIM_BSSWIM_IDLE,
    1.2f}, {151, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {152, ASSET_29_ANIM_BSDRONEFIRED, 0.38f}, {153, ASSET_38_ANIM_BSBFLY, 0.38f}, {154, ASSET_26_ANIM_BSBTROT_IDLE, 0.38f},
    {155, ASSET_41_ANIM_BSLONGLEG_IDLE, 0.38f}, {110, ASSET_289_ANIM_BSBANSACK_IDLE, 1.0f}, {157, ASSET_1DE_ANIM_BEE_IDLE, 3.0f}, {152, ASSET_B2_ANIM_BSCLIMB_IDLE_2, 0.38f}, {164,
    ASSET_23_ANIM_BSWONDERWING_IDLE, 0.38f}, {172, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 0.38f}, {152, ASSET_29_ANIM_BSDRONEFIRED, 0.38f}, {147, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 0.38f}, {245, ASSET_BC_ANIM_BSMUM_TUMBLE,
    0.38f}, {243, ASSET_B5_ANIM_BSMUMSTILL_IDLE, 0.38f}, {254, ASSET_1EE_ANIM_BSSTATUE_IDLE, 6.5f}, {261, ASSET_E5_ANIM_BSTNT_IDLE, 0.38f}, {275, ASSET_EC_ANIM_BSVAN_MOVE, 0.38f},
    {304, ASSET_12E_ANIM_BSSUB_IDLE, 0.38f}, {312, ASSET_EC_ANIM_BSVAN_MOVE, 0.38f}, {317, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {329, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {342,
    ASSET_132_ANIM_BSKAZTORPEDO, 0.38f}, {102, ASSET_139_ANIM_BSKAZPADDLE, 0.38f}, {64, ASSET_73_ANIM_BSCARRY_WALK, 0.38f}, {206, ASSET_30E_ANIM_BSFIRSTP_THIRDPERSON_WALK, 0.38f}, {157, ASSET_1DC_ANIM_BEE_FLY,
    0.38f}, {152, ASSET_29_ANIM_BSDRONEFIRED, 0.38f}, {152, ASSET_29_ANIM_BSDRONEFIRED, 0.38f}, {151, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {398, ASSET_13D_ANIM_BSKAZGLIDE, 0.8f},
    {152, ASSET_29_ANIM_BSDRONEFIRED, 0.38f}};
BaData_1 D_80801A78_badata[36] = {{93, ASSET_359_ANIM_BSWASHER_WALK, 0.4f}, {92, ASSET_280_ANIM_BSKAZSTILT_WALK, 0.8f}, {387, ASSET_5F_ANIM_BSSNOWBALL_MOVE, 0.6f}, {378, ASSET_AA_ANIM_BSKAZFLY, 0.62f}, {150, ASSET_39_ANIM_BSSWIM_MOVE,
    0.8f}, {151, ASSET_71_ANIM_BSSWIM_DIVE_SLOW, 0.75f}, {152, ASSET_3_ANIM_BSWALK, 0.43f}, {153, ASSET_38_ANIM_BSBFLY, 0.62f}, {154, ASSET_15_ANIM_BSBTROT_WALK, 0.53f},
    {155, ASSET_42_ANIM_BSLONGLEG_WALK, 0.8f}, {110, ASSET_144_ANIM_BSBANSACK_JUMP, 0.9f}, {157, ASSET_1DD_ANIM_BEE_WALK, 0.38f}, {152, ASSET_3_ANIM_BSWALK, 0.43f}, {164,
    ASSET_11_ANIM_BSWHIRL_WALK, 0.53f}, {172, ASSET_62_ANIM_BSSTONEHEAD_WALK, 0.4f}, {152, ASSET_3_ANIM_BSWALK, 0.43f}, {147, ASSET_A7_ANIM_BSKAZMOVE_WALK, 0.43f}, {245, ASSET_B3_ANIM_BSMUMMOVE_WALK, 0.43f},
    {243, ASSET_9C_ANIM_BSMUMSWIM_MOVE, 0.75f}, {254, ASSET_1E5_ANIM_BSSTATUE_WALK, 0.8f}, {261, ASSET_E2_ANIM_BSTNT_JUMP, 0.5f}, {275, ASSET_EC_ANIM_BSVAN_MOVE, 0.5f}, {304,
    ASSET_12F_ANIM_BSSUB_MOVE, 0.5f}, {312, ASSET_A6_ANIM_BSKAZMOVE_RUN, 0.5f}, {317, ASSET_1CE_ANIM_BSTREX_WALK, 0.6f}, {329, ASSET_1CE_ANIM_BSTREX_WALK, 0.6f}, {342, ASSET_132_ANIM_BSKAZTORPEDO,
    0.5f}, {102, ASSET_139_ANIM_BSKAZPADDLE, 0.7f}, {64, ASSET_73_ANIM_BSCARRY_WALK, 0.5f}, {206, ASSET_30E_ANIM_BSFIRSTP_THIRDPERSON_WALK, 0.5f}, {157, ASSET_1DC_ANIM_BEE_FLY, 0.38f},
    {94, ASSET_146_ANIM_BSBANSHACK_WALK, 0.7f}, {96, ASSET_278_ANIM_BSBANSNOOZE_WALK, 0.5f}, {151, ASSET_71_ANIM_BSSWIM_DIVE_SLOW, 0.75f}, {398, ASSET_13D_ANIM_BSKAZGLIDE, 0.8f}, {152,
    ASSET_3_ANIM_BSWALK, 0.43f}};
BaData_1 D_80801B98_badata[36] = {{93, ASSET_356_ANIM_BSWASHER_IDLE, 3.9f}, {92, ASSET_280_ANIM_BSKAZSTILT_WALK, 0.8f}, {387, ASSET_5E_ANIM_BSSNOWBALL_IDLE, 1.2f}, {378, ASSET_AA_ANIM_BSKAZFLY, 0.62f}, {150, ASSET_57_ANIM_BSSWIM_IDLE,
    1.2f}, {151, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {152, ASSET_4_ANIM_BSDRONEXFORM, 4.5f}, {153, ASSET_38_ANIM_BSBFLY, 0.62f}, {154, ASSET_26_ANIM_BSBTROT_IDLE, 1.2f}, {155,
    ASSET_41_ANIM_BSLONGLEG_IDLE, 1.0f}, {110, ASSET_289_ANIM_BSBANSACK_IDLE, 1.0f}, {157, ASSET_1DE_ANIM_BEE_IDLE, 3.0f}, {152, ASSET_B2_ANIM_BSCLIMB_IDLE_2, 2.64f}, {164, ASSET_23_ANIM_BSWONDERWING_IDLE, 1.0f},
    {172, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 1.0f}, {152, ASSET_4_ANIM_BSDRONEXFORM, 4.5f}, {147, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {245, ASSET_B5_ANIM_BSMUMSTILL_IDLE, 5.5f}, {243, ASSET_B5_ANIM_BSMUMSTILL_IDLE,
    5.5f}, {254, ASSET_1EE_ANIM_BSSTATUE_IDLE, 6.5f}, {261, ASSET_E5_ANIM_BSTNT_IDLE, 6.5f}, {275, ASSET_EC_ANIM_BSVAN_MOVE, 1.0f}, {304, ASSET_12E_ANIM_BSSUB_IDLE, 6.0f},
    {312, ASSET_A6_ANIM_BSKAZMOVE_RUN, 0.5f}, {317, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {329, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {342, ASSET_132_ANIM_BSKAZTORPEDO, 0.5f}, {102,
    ASSET_139_ANIM_BSKAZPADDLE, 0.7f}, {64, ASSET_73_ANIM_BSCARRY_WALK, 0.5f}, {206, ASSET_30E_ANIM_BSFIRSTP_THIRDPERSON_WALK, 0.5f}, {157, ASSET_1DC_ANIM_BEE_FLY, 0.38f}, {94, ASSET_293_ANIM_BSBANSHACK_IDLE, 2.7f},
    {96, ASSET_277_ANIM_BSBANSNOOZE_IDLE, 2.0f}, {151, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {398, ASSET_13D_ANIM_BSKAZGLIDE, 0.8f}, {152, ASSET_4_ANIM_BSDRONEXFORM, 4.5f}};
BaData_1 D_80801CB8_badata[36] = {{93, ASSET_356_ANIM_BSWASHER_IDLE, 3.9f}, {92, ASSET_280_ANIM_BSKAZSTILT_WALK, 0.8f}, {387, ASSET_5E_ANIM_BSSNOWBALL_IDLE, 1.2f}, {378, ASSET_AA_ANIM_BSKAZFLY, 0.62f}, {150, ASSET_57_ANIM_BSSWIM_IDLE,
    1.2f}, {151, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {152, ASSET_4_ANIM_BSDRONEXFORM, 4.5f}, {153, ASSET_38_ANIM_BSBFLY, 0.62f}, {154, ASSET_26_ANIM_BSBTROT_IDLE, 1.2f}, {155,
    ASSET_41_ANIM_BSLONGLEG_IDLE, 1.0f}, {110, ASSET_289_ANIM_BSBANSACK_IDLE, 1.0f}, {157, ASSET_1DE_ANIM_BEE_IDLE, 3.0f}, {152, ASSET_B2_ANIM_BSCLIMB_IDLE_2, 2.64f}, {164, ASSET_23_ANIM_BSWONDERWING_IDLE, 1.0f},
    {172, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 1.0f}, {152, ASSET_4_ANIM_BSDRONEXFORM, 4.5f}, {147, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {245, ASSET_B5_ANIM_BSMUMSTILL_IDLE, 5.5f}, {243, ASSET_B5_ANIM_BSMUMSTILL_IDLE,
    5.5f}, {254, ASSET_1EE_ANIM_BSSTATUE_IDLE, 4.5f}, {261, ASSET_E5_ANIM_BSTNT_IDLE, 6.5f}, {275, ASSET_EC_ANIM_BSVAN_MOVE, 1.0f}, {304, ASSET_12E_ANIM_BSSUB_IDLE, 6.0f},
    {312, ASSET_A6_ANIM_BSKAZMOVE_RUN, 0.5f}, {317, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {329, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {342, ASSET_132_ANIM_BSKAZTORPEDO, 0.5f}, {102,
    ASSET_139_ANIM_BSKAZPADDLE, 0.7f}, {64, ASSET_73_ANIM_BSCARRY_WALK, 0.5f}, {205, ASSET_30D_ANIM_BSFIRSTP_THIRDPERSON_IDLE, 0.5f}, {157, ASSET_1DC_ANIM_BEE_FLY, 0.38f}, {94, ASSET_293_ANIM_BSBANSHACK_IDLE, 2.7f},
    {96, ASSET_277_ANIM_BSBANSNOOZE_IDLE, 2.0f}, {151, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {398, ASSET_13D_ANIM_BSKAZGLIDE, 0.8f}, {152, ASSET_4_ANIM_BSDRONEXFORM, 4.5f}};
BaData_1 D_80801DD8_badata[36] = {{93, ASSET_356_ANIM_BSWASHER_IDLE, 3.9f}, {92, ASSET_280_ANIM_BSKAZSTILT_WALK, 0.8f}, {387, ASSET_5E_ANIM_BSSNOWBALL_IDLE, 1.2f}, {378, ASSET_AA_ANIM_BSKAZFLY, 0.62f}, {150, ASSET_57_ANIM_BSSWIM_IDLE,
    1.2f}, {151, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {152, ASSET_6F_ANIM_BSSTAND_IDLE, 5.5f}, {153, ASSET_38_ANIM_BSBFLY, 0.62f}, {154, ASSET_26_ANIM_BSBTROT_IDLE, 1.2f},
    {155, ASSET_41_ANIM_BSLONGLEG_IDLE, 1.0f}, {110, ASSET_289_ANIM_BSBANSACK_IDLE, 1.0f}, {157, ASSET_1DE_ANIM_BEE_IDLE, 3.0f}, {152, ASSET_B2_ANIM_BSCLIMB_IDLE_2, 2.64f}, {164,
    ASSET_23_ANIM_BSWONDERWING_IDLE, 1.0f}, {172, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 6.1f}, {152, ASSET_6F_ANIM_BSSTAND_IDLE, 5.5f}, {147, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {245, ASSET_B5_ANIM_BSMUMSTILL_IDLE, 6.03f},
    {243, ASSET_9D_ANIM_BSMUMSWIM_IDLE, 2.8f}, {254, ASSET_1EE_ANIM_BSSTATUE_IDLE, 6.5f}, {261, ASSET_E5_ANIM_BSTNT_IDLE, 6.5f}, {275, ASSET_EC_ANIM_BSVAN_MOVE, 1.0f}, {304,
    ASSET_12E_ANIM_BSSUB_IDLE, 6.0f}, {312, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {317, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {329, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {342, ASSET_132_ANIM_BSKAZTORPEDO,
    0.5f}, {102, ASSET_139_ANIM_BSKAZPADDLE, 0.7f}, {64, ASSET_73_ANIM_BSCARRY_WALK, 0.5f}, {205, ASSET_30D_ANIM_BSFIRSTP_THIRDPERSON_IDLE, 0.5f}, {157, ASSET_1DC_ANIM_BEE_FLY, 0.38f},
    {94, ASSET_293_ANIM_BSBANSHACK_IDLE, 2.7f}, {96, ASSET_277_ANIM_BSBANSNOOZE_IDLE, 2.0f}, {151, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {398, ASSET_13D_ANIM_BSKAZGLIDE, 0.8f}, {152, ASSET_6F_ANIM_BSSTAND_IDLE,
    5.5f}};
BaData_1 D_80801EF8_badata[36] = {{93, ASSET_356_ANIM_BSWASHER_IDLE, 3.9f}, {92, ASSET_280_ANIM_BSKAZSTILT_WALK, 0.8f}, {387, ASSET_5F_ANIM_BSSNOWBALL_MOVE, 0.6f}, {378, ASSET_AA_ANIM_BSKAZFLY, 0.62f}, {150, ASSET_B9_ANIM_BSSWIM_DIE,
    0.7f}, {151, ASSET_B9_ANIM_BSSWIM_DIE, 0.7f}, {152, ASSET_B9_ANIM_BSSWIM_DIE, 0.7f}, {153, ASSET_B9_ANIM_BSSWIM_DIE, 0.7f}, {154, ASSET_15_ANIM_BSBTROT_WALK, 0.53f},
    {155, ASSET_42_ANIM_BSLONGLEG_WALK, 0.8f}, {110, ASSET_B9_ANIM_BSSWIM_DIE, 0.7f}, {157, ASSET_1DE_ANIM_BEE_IDLE, 3.0f}, {152, ASSET_3_ANIM_BSWALK, 0.43f}, {164, ASSET_11_ANIM_BSWHIRL_WALK,
    0.53f}, {172, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 0.6f}, {152, ASSET_B9_ANIM_BSSWIM_DIE, 0.7f}, {147, ASSET_A7_ANIM_BSKAZMOVE_WALK, 0.43f}, {245, ASSET_B3_ANIM_BSMUMMOVE_WALK, 0.43f},
    {243, ASSET_9C_ANIM_BSMUMSWIM_MOVE, 0.75f}, {254, ASSET_1E5_ANIM_BSSTATUE_WALK, 0.43f}, {261, ASSET_E2_ANIM_BSTNT_JUMP, 0.5f}, {275, ASSET_EC_ANIM_BSVAN_MOVE, 0.5f}, {304,
    ASSET_12F_ANIM_BSSUB_MOVE, 0.5f}, {312, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {317, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {329, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {342, ASSET_132_ANIM_BSKAZTORPEDO,
    0.5f}, {102, ASSET_139_ANIM_BSKAZPADDLE, 0.7f}, {64, ASSET_73_ANIM_BSCARRY_WALK, 0.5f}, {206, ASSET_30E_ANIM_BSFIRSTP_THIRDPERSON_WALK, 0.5f}, {157, ASSET_1DC_ANIM_BEE_FLY, 0.38f},
    {94, ASSET_B9_ANIM_BSSWIM_DIE, 0.7f}, {96, ASSET_B9_ANIM_BSSWIM_DIE, 0.7f}, {151, ASSET_B9_ANIM_BSSWIM_DIE, 0.7f}, {398, ASSET_13D_ANIM_BSKAZGLIDE, 0.8f}, {152, ASSET_B9_ANIM_BSSWIM_DIE,
    0.7f}};
BaData_1 D_80802018_badata[36] = {{93, ASSET_356_ANIM_BSWASHER_IDLE, 3.9f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f}, {387, ASSET_5F_ANIM_BSSNOWBALL_MOVE, 0.6f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE,
    0.35f}, {151, ASSET_71_ANIM_BSSWIM_DIVE_SLOW, 0.75f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f},
    {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}, {157, ASSET_1DE_ANIM_BEE_IDLE, 3.0f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}, {152,
    ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}, {172, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 0.6f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f}, {245, ASSET_BC_ANIM_BSMUM_TUMBLE,
    0.25f}, {245, ASSET_BC_ANIM_BSMUM_TUMBLE, 0.25f}, {254, ASSET_1E5_ANIM_BSSTATUE_WALK, 0.43f}, {261, ASSET_E2_ANIM_BSTNT_JUMP, 0.5f}, {275, ASSET_EC_ANIM_BSVAN_MOVE, 0.5f},
    {304, ASSET_12F_ANIM_BSSUB_MOVE, 0.5f}, {312, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {317, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {329, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {342,
    ASSET_132_ANIM_BSKAZTORPEDO, 0.5f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f}, {64, ASSET_73_ANIM_BSCARRY_WALK, 0.5f}, {206, ASSET_30E_ANIM_BSFIRSTP_THIRDPERSON_WALK, 0.5f}, {157, ASSET_1DC_ANIM_BEE_FLY,
    0.38f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}, {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}, {151, ASSET_71_ANIM_BSSWIM_DIVE_SLOW, 0.75f}, {147, ASSET_13C_ANIM_BSKAZJUMP_TUMBLE, 0.43f},
    {152, ASSET_68_ANIM_BSJUMP_TUMBLE, 0.35f}};
BaData_1 D_80802138_badata[36] = {{146, ASSET_356_ANIM_BSWASHER_IDLE, 3.9f}, {78, ASSET_149_ANIM_BSKAZSTILT_IDLE, 1.0f}, {389, ASSET_5E_ANIM_BSSNOWBALL_IDLE, 1.2f}, {376, 0, 0.0f}, {119, ASSET_57_ANIM_BSSWIM_IDLE, 1.2f},
    {120, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {115, ASSET_50_ANIM_BSREST_LISTEN, 11.4f}, {118, 0, 0.0f}, {121, 0, 0.0f}, {98, ASSET_41_ANIM_BSLONGLEG_IDLE,
    1.0f}, {128, ASSET_289_ANIM_BSBANSACK_IDLE, 1.0f}, {107, ASSET_1DE_ANIM_BEE_IDLE, 3.0f}, {158, 0, 0.0f}, {115, ASSET_50_ANIM_BSREST_LISTEN, 11.4f},
    {177, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 6.1f}, {115, ASSET_6F_ANIM_BSSTAND_IDLE, 5.5f}, {143, ASSET_10_ANIM_BSKAZSTILL_LISTEN, 9.6f}, {246, ASSET_B5_ANIM_BSMUMSTILL_IDLE, 6.03f}, {242,
    ASSET_9D_ANIM_BSMUMSWIM_IDLE, 2.8f}, {112, ASSET_1EE_ANIM_BSSTATUE_IDLE, 6.5f}, {267, ASSET_E5_ANIM_BSTNT_IDLE, 6.5f}, {281, ASSET_EC_ANIM_BSVAN_MOVE, 1.0f}, {303, ASSET_12E_ANIM_BSSUB_IDLE,
    6.0f}, {311, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {322, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {334, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {341, ASSET_132_ANIM_BSKAZTORPEDO, 0.5f},
    {101, ASSET_139_ANIM_BSKAZPADDLE, 0.7f}, {160, ASSET_72_ANIM_BSCARRY_IDLE, 1.2f}, {208, 0, 1.0f}, {141, ASSET_1DC_ANIM_BEE_FLY, 0.38f}, {95, ASSET_293_ANIM_BSBANSHACK_IDLE,
    2.7f}, {97, ASSET_277_ANIM_BSBANSNOOZE_IDLE, 2.0f}, {120, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {397, 0, 0.0f}, {399, ASSET_55_ANIM_BSLEDGE_IDLE_2, 4.5f}};
BaData_1 D_80802258_badata[36] = {{146, ASSET_356_ANIM_BSWASHER_IDLE, 3.9f}, {78, ASSET_149_ANIM_BSKAZSTILT_IDLE, 1.0f}, {389, ASSET_5E_ANIM_BSSNOWBALL_IDLE, 1.2f}, {376, 0, 0.0f}, {119, ASSET_57_ANIM_BSSWIM_IDLE, 1.2f},
    {120, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {116, ASSET_6F_ANIM_BSSTAND_IDLE, 5.5f}, {118, 0, 0.0f}, {121, 0, 0.0f}, {98, ASSET_41_ANIM_BSLONGLEG_IDLE,
    1.0f}, {128, ASSET_289_ANIM_BSBANSACK_IDLE, 1.0f}, {107, ASSET_1DE_ANIM_BEE_IDLE, 3.0f}, {158, 0, 0.0f}, {116, ASSET_6F_ANIM_BSSTAND_IDLE, 5.5f},
    {177, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 6.1f}, {116, ASSET_6F_ANIM_BSSTAND_IDLE, 5.5f}, {143, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {246, ASSET_B5_ANIM_BSMUMSTILL_IDLE, 6.03f}, {242,
    ASSET_9D_ANIM_BSMUMSWIM_IDLE, 2.8f}, {112, ASSET_1EE_ANIM_BSSTATUE_IDLE, 6.5f}, {267, ASSET_E5_ANIM_BSTNT_IDLE, 6.5f}, {281, ASSET_EC_ANIM_BSVAN_MOVE, 1.0f}, {303, ASSET_12E_ANIM_BSSUB_IDLE,
    6.0f}, {311, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {322, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {334, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {341, ASSET_132_ANIM_BSKAZTORPEDO, 0.5f},
    {101, ASSET_139_ANIM_BSKAZPADDLE, 0.7f}, {160, ASSET_72_ANIM_BSCARRY_IDLE, 1.2f}, {207, 0, 1.0f}, {141, ASSET_1DC_ANIM_BEE_FLY, 0.38f}, {95, ASSET_293_ANIM_BSBANSHACK_IDLE,
    2.7f}, {97, ASSET_277_ANIM_BSBANSNOOZE_IDLE, 2.0f}, {120, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {397, 0, 0.0f}, {399, ASSET_55_ANIM_BSLEDGE_IDLE_2, 4.5f}};
BaData_1 D_80802378_badata[36] = {{146, ASSET_356_ANIM_BSWASHER_IDLE, 3.9f}, {78, ASSET_149_ANIM_BSKAZSTILT_IDLE, 1.0f}, {389, ASSET_5E_ANIM_BSSNOWBALL_IDLE, 1.2f}, {376, 0, 0.0f}, {119, ASSET_57_ANIM_BSSWIM_IDLE, 1.2f},
    {120, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {117, ASSET_50_ANIM_BSREST_LISTEN, 11.4f}, {118, 0, 0.0f}, {121, 0, 0.0f}, {98, ASSET_41_ANIM_BSLONGLEG_IDLE,
    1.0f}, {128, ASSET_289_ANIM_BSBANSACK_IDLE, 1.0f}, {107, ASSET_1DE_ANIM_BEE_IDLE, 3.0f}, {158, 0, 0.0f}, {116, ASSET_6F_ANIM_BSSTAND_IDLE, 5.5f},
    {177, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 6.1f}, {117, ASSET_6F_ANIM_BSSTAND_IDLE, 5.5f}, {143, ASSET_10_ANIM_BSKAZSTILL_LISTEN, 9.6f}, {246, ASSET_B5_ANIM_BSMUMSTILL_IDLE, 6.03f}, {242,
    ASSET_9D_ANIM_BSMUMSWIM_IDLE, 2.8f}, {112, ASSET_1EE_ANIM_BSSTATUE_IDLE, 6.5f}, {267, ASSET_E5_ANIM_BSTNT_IDLE, 6.5f}, {281, ASSET_EC_ANIM_BSVAN_MOVE, 1.0f}, {303, ASSET_12E_ANIM_BSSUB_IDLE,
    6.0f}, {311, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f}, {322, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {334, ASSET_1D2_ANIM_BSTREX_IDLE, 8.5f}, {341, ASSET_132_ANIM_BSKAZTORPEDO, 0.5f},
    {101, ASSET_139_ANIM_BSKAZPADDLE, 0.7f}, {160, ASSET_72_ANIM_BSCARRY_IDLE, 1.2f}, {208, 0, 1.0f}, {141, ASSET_1DC_ANIM_BEE_FLY, 0.38f}, {95, ASSET_293_ANIM_BSBANSHACK_IDLE,
    2.7f}, {97, ASSET_277_ANIM_BSBANSNOOZE_IDLE, 2.0f}, {120, ASSET_70_ANIM_BSSWIM_DIVE_IDLE, 2.0f}, {397, 0, 0.0f}, {399, ASSET_55_ANIM_BSLEDGE_IDLE_2, 4.5f}};
BaData_4 D_80802498_badata[36] = {{ASSET_359_ANIM_BSWASHER_WALK, ASSET_359_ANIM_BSWASHER_WALK, 1.0f, 1.0f}, {ASSET_290_ANIM_BSDRONESLIDE_KAZOOIE_FRONT, ASSET_291_ANIM_BSDRONESLIDE_KAZOOIE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f,
    0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT,
    ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f},
    {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_63_ANIM_BSSTONEHEAD_IDLE, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 6.1f,
    6.1f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_290_ANIM_BSDRONESLIDE_KAZOOIE_FRONT, ASSET_291_ANIM_BSDRONESLIDE_KAZOOIE_BACK, 0.2f, 0.2f}, {ASSET_BA_ANIM_BSMUM_SLIDE, ASSET_BA_ANIM_BSMUM_SLIDE, 0.5f, 0.5f},
    {ASSET_BA_ANIM_BSMUM_SLIDE, ASSET_BA_ANIM_BSMUM_SLIDE, 0.5f, 0.5f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_EE_ANIM_BSVAN_IDLE, ASSET_EE_ANIM_BSVAN_IDLE,
    1.0f, 1.0f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_290_ANIM_BSDRONESLIDE_KAZOOIE_FRONT, ASSET_291_ANIM_BSDRONESLIDE_KAZOOIE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f},
    {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_290_ANIM_BSDRONESLIDE_KAZOOIE_FRONT, ASSET_291_ANIM_BSDRONESLIDE_KAZOOIE_BACK, 0.2f, 0.2f}, {ASSET_290_ANIM_BSDRONESLIDE_KAZOOIE_FRONT, ASSET_291_ANIM_BSDRONESLIDE_KAZOOIE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK,
    0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f},
    {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f, 0.2f}, {ASSET_5A_ANIM_BSSLIDE_FRONT, ASSET_59_ANIM_BSSLIDE_BACK, 0.2f,
    0.2f}};
BaData_4 D_80802648_badata[36] = {{ASSET_359_ANIM_BSWASHER_WALK, 0, 0.0f, 1.0f}, {ASSET_280_ANIM_BSKAZSTILT_WALK, 0, 0.0f, 1.0f}, {ASSET_5E_ANIM_BSSNOWBALL_IDLE, 0, 0.0f, 0.99f}, {ASSET_AA_ANIM_BSKAZFLY, 0, 0.0f,
    1.0f}, {ASSET_39_ANIM_BSSWIM_MOVE, 0, 0.0f, 1.0f}, {ASSET_71_ANIM_BSSWIM_DIVE_SLOW, 0, 0.0f, 1.0f}, {ASSET_8_ANIM_BSJUMP, 0, 0.3f, 0.66f}, {ASSET_38_ANIM_BSBFLY, 0,
    0.0f, 1.0f}, {ASSET_15_ANIM_BSBTROT_WALK, 0, 0.2f, 0.82f}, {ASSET_42_ANIM_BSLONGLEG_WALK, 0, 0.0f, 1.0f}, {ASSET_289_ANIM_BSBANSACK_IDLE, 0, 0.0f, 1.0f},
    {ASSET_1DC_ANIM_BEE_FLY, 0, 0.0f, 1.0f}, {ASSET_3_ANIM_BSWALK, 0, 0.0f, 1.0f}, {ASSET_11_ANIM_BSWHIRL_WALK, 0, 0.0f, 1.0f}, {ASSET_63_ANIM_BSSTONEHEAD_IDLE, 0, 0.0f,
    1.0f}, {ASSET_8_ANIM_BSJUMP, 0, 0.3f, 0.66f}, {ASSET_A9_ANIM_BSKAZJUMP, 0, 0.3f, 0.7f}, {ASSET_B3_ANIM_BSMUMMOVE_WALK, 0, 0.0f, 1.0f}, {ASSET_9C_ANIM_BSMUMSWIM_MOVE,
    0, 0.0f, 1.0f}, {ASSET_1E5_ANIM_BSSTATUE_WALK, 0, 0.0f, 1.0f}, {ASSET_E2_ANIM_BSTNT_JUMP, 0, 0.0f, 1.0f}, {ASSET_EC_ANIM_BSVAN_MOVE, 0, 0.0f, 1.0f},
    {ASSET_12F_ANIM_BSSUB_MOVE, 0, 0.0f, 1.0f}, {ASSET_A6_ANIM_BSKAZMOVE_RUN, 0, 0.0f, 1.0f}, {ASSET_1CE_ANIM_BSTREX_WALK, 0, 0.0f, 1.0f}, {ASSET_1CE_ANIM_BSTREX_WALK, 0, 0.0f,
    1.0f}, {ASSET_132_ANIM_BSKAZTORPEDO, 0, 0.0f, 1.0f}, {ASSET_139_ANIM_BSKAZPADDLE, 0, 0.0f, 1.0f}, {ASSET_73_ANIM_BSCARRY_WALK, 0, 0.0f, 1.0f}, {ASSET_30E_ANIM_BSFIRSTP_THIRDPERSON_WALK,
    0, 0.0f, 1.0f}, {ASSET_1DC_ANIM_BEE_FLY, 0, 0.0f, 1.0f}, {ASSET_68_ANIM_BSJUMP_TUMBLE, 0, 0.0f, 1.0f}, {ASSET_68_ANIM_BSJUMP_TUMBLE, 0, 0.0f, 1.0f},
    {ASSET_71_ANIM_BSSWIM_DIVE_SLOW, 0, 0.0f, 1.0f}, {ASSET_AA_ANIM_BSKAZFLY, 0, 0.0f, 1.0f}, {ASSET_8_ANIM_BSJUMP, 0, 0.3f, 0.66f}};

s32 func_80800000_badata(PlayerState *self) {
    s32 sp1C  = bs_getCurrentState(self);
    switch(player_getTransformation(self)) {
        case TRANSFORM_2_SNOWBALL:
            return 2;

        case TRANSFORM_6_BEE:
            if(bs_stateHasFlag(self, sp1C, 0x4000)) {
                return 0x1E;
            }
            return 0xB;

        case TRANSFORM_7_WASHING_MACHINE:
            return 0;

        case TRANSFORM_8_STONY:
            return 0xE;

        case TRANSFORM_A_BANJO:
            if(bs_matchesCurrentStateType(self, BS_STATETYPE_12_BANSACK)) {
                return 0xA;
            } else if (bs_matchesCurrentStateType(self, BS_STATETYPE_13_BANSHACK)) {
                return 0x1F;
            } else if (bs_matchesCurrentStateType(self, BS_STATETYPE_14_BANSNOOZE)) {
                return 0x20;
            } else if (bs_stateHasFlag(self, sp1C, 0x400)) {
                return 0x1C;
            } else if (player_inWater(self)) {
                if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) {
                    return 0x21;
                } else {
                    switch (func_800F40EC(self)) {
                        case 2:
                            return 0x5;
                        default:
                        case 1:
                            return 0x4;
                    }
                }
            } else {
                return 0xF;
            }
        case TRANSFORM_B_KAZOOIE:
            if (bs_stateHasFlag(self, sp1C, 0x200)) {
                return 0x22;
            } else if (bs_getStateType(self, sp1C) == BS_STATETYPE_9_FLYING) {
                return 0x3;
            } else if (bastatetimer_get(self, BA_STATE_TIMER_ID_2_LONGLEG) != 0.0f) {
                return 0x1;
            } else if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) {
                return 0x1A;
            } else if (player_inWater(self)) {
                return 0x1B;
            } else {
                return 0x10;
            }
            break;

        case TRANSFORM_D_MUMBO:
            if (player_inWater(self)) {
                return 0x12;
            } else {
                return 0x11;
            }
            break;

        case TRANSFORM_E_GOLDEN_GOLIATH:
            return 0x13;

        case TRANSFORM_F_DETONATOR:
            return 0x14;
        
        case TRANSFORM_10_VAN:
            return 0x15;

        case TRANSFORM_C_SUB:
            return 0x16;

        case TRANSFORM_11_CLOCKWORK:
            return 0x17;

        case TRANSFORM_12_T_REX_SMALL:
            return 0x18;

        case TRANSFORM_13_T_REX_LARGE:
            return 0x19;

        case TRANSFORM_9_FIRST_PERSON:
            return 0x1D;
            
        case TRANSFORM_1_BK:
        default:
            if (bs_getStateType(self, sp1C) == BS_STATETYPE_2_LEDGE) {
                return 0x23;
            } else if (bs_getStateType(self, sp1C) == BS_STATETYPE_A_CLIMB) {
                return 0xC;
            } else if (bs_getStateType(self, sp1C) == BS_STATETYPE_9_FLYING) {
                return 0x7;
            } else if (bs_stateHasFlag(self, sp1C, 0x40)) {
                return 0x8;
            } else if (bs_stateHasFlag(self, sp1C, 0x400)) {
                return 0x1C;
            } else if (bastatetimer_get(self, BA_STATE_TIMER_ID_2_LONGLEG) != 0.0f) {
                return 0x9;
            } else if (func_8009EA4C() == 5) {
                return 0x5;
            } else if (player_movementGroup(self) == 3) {
                return 0xD;
            } else if (player_inWater(self)) {
                switch (func_800F40EC(self)) {
                    case 2:
                        return 0x5;
                    default:
                    case 1:
                        return 0x4;
                }
            } else {
                return 0x6;
            }
            break;
    }
}

s32 func_80800388_badata(PlayerState *self) {
    s32 sp1C;
    f32 sp18;

    sp1C = func_8009EA4C();
    switch (player_getTransformation(self)) {
        case TRANSFORM_2_SNOWBALL:
            return 2;
        
        case TRANSFORM_6_BEE:
            if (sp1C == 4) {
                return 0x1E;
            }         
            return 0xB;
        
        case TRANSFORM_7_WASHING_MACHINE:
            return 0;
        
        case TRANSFORM_8_STONY:
            return 0xE;

        case TRANSFORM_A_BANJO:
            if (player_inWater(self)) {
                if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) {
                    return 0x21;
                }

                sp18 = player_getCoordVertical(self);
                if(player_getWaterHeight(self) - 80.0f < sp18) {
                    return 0x4;
                }
                
                return 0x5;
            }
            
            switch(sp1C) {
                case 0x3:
                    return 0xA;
                case 0x6:
                    return 0x1F;
                case 0x7:
                    return 0x20;
            }
            return 0xF;

        case TRANSFORM_B_KAZOOIE:
            if (sp1C == 4) {
                return 0x3;
            }

            if (bastatetimer_get(self, BA_STATE_TIMER_ID_3_TURBO_TALON) != 0.0f) {
                return 0x10;
            }

            if (bastatetimer_get(self, BA_STATE_TIMER_ID_2_LONGLEG) != 0.0f) {
                return 0x1;
            }

            if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO) {
                return 0x1A;
            }

            if (player_inWater(self)) {
                return 0x1B;
            }

            return 0x10;

        case TRANSFORM_D_MUMBO:
            if (player_inWater(self)) {
                return 0x12;
            }
            return 0x11;
        
        case TRANSFORM_E_GOLDEN_GOLIATH:
            return 0x13;

        case TRANSFORM_F_DETONATOR:
            return 0x14;

        case TRANSFORM_10_VAN:
            return 0x15;

        case TRANSFORM_C_SUB:
            return 0x16;

        case TRANSFORM_11_CLOCKWORK:
            return 0x17;

        case TRANSFORM_12_T_REX_SMALL:
            return 0x18;
        
        case TRANSFORM_13_T_REX_LARGE:
            return 0x19;


        case TRANSFORM_9_FIRST_PERSON:
            return 0x1D;

        case TRANSFORM_1_BK:
        default:
            if (player_inWater(self)) {
                sp18 = player_getCoordVertical(self);
                if (player_getWaterHeight(self) - 95.0f < sp18) {
                    return 4;
                }
                return 5;
            }
            if (sp1C == 4) {
                return 0x7;
            }
            if (sp1C == 5) {
                return 0x5;
            }
            if (sp1C == 2) {
                return 0x8;
            }

            if(bastatetimer_get(self, BA_STATE_TIMER_ID_3_TURBO_TALON) != 0.0f) {
                return 0x8;
            }

            if(bastatetimer_get(self, BA_STATE_TIMER_ID_2_LONGLEG) != 0.0f) {
                return 0x9;
            }
            return 0x6;
    }
}

void func_808006AC_badata(PlayerState *self , BaData_1 *arg1, AssetId *arg2, f32 *arg3) {
    s32 tmp_v0 = func_80800000_badata(self);
    *arg2 = arg1[tmp_v0].unk2;
    *arg3 = arg1[tmp_v0].unk4;
}


void badata_entrypoint_0(PlayerState *self, AssetId *assetId, f32 *arg2) {
    func_808006AC_badata(self, D_80801EF8_badata, assetId, arg2);
}

void badata_entrypoint_1(PlayerState *self, AssetId *assetId, f32 *arg2) {
    func_808006AC_badata(self, D_80801A78_badata, assetId, arg2);
}

void badata_entrypoint_2(PlayerState *self, AssetId *assetId, f32 *arg2) {
    func_808006AC_badata(self, D_80801B98_badata, assetId, arg2);
}

void badata_entrypoint_3(PlayerState *self, AssetId *assetId, f32 *arg2) {
    func_808006AC_badata(self, D_80801DD8_badata, assetId, arg2);
}

void badata_entrypoint_4(PlayerState *self, AssetId *assetId, f32 *arg2) {
    func_808006AC_badata(self, D_80802018_badata, assetId, arg2);
}

void badata_entrypoint_5(PlayerState *self, AssetId *assetId, f32 *arg2) {
    func_808006AC_badata(self, D_80801CB8_badata, assetId, arg2);
}


void badata_entrypoint_6(PlayerState *self, s32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    s32 tmp_v0 = func_80800000_badata(self);
    BaData_3 *tmp_v1 = &D_80801718_badata[tmp_v0];
    *arg1  = tmp_v1->unk2;
    *arg2  = tmp_v1->unk4;
    *arg3  = tmp_v1->unk8;
    *arg4  = tmp_v1->unkC;
}

void badata_entrypoint_7(PlayerState * self, AssetId *assetId, f32 *arg2) {
    func_808006AC_badata(self, D_80801958_badata, assetId, arg2);
}

void badata_entrypoint_8(PlayerState *self, s32 *arg1, f32 *arg2, f32 *arg3) {
    s32 tmp_v0 = func_80800000_badata(self);
    BaData_4 *tmp_v1 = &D_80802648_badata[tmp_v0];
    *arg1  = tmp_v1->unk0;
    *arg2  = tmp_v1->unk4;
    *arg3  = tmp_v1->unk8;
}

void badata_entrypoint_9(PlayerState *self, AssetId *assetId, f32 *arg2){
    func_808006AC_badata(self, D_80802138_badata, assetId, arg2);
}

void badata_entrypoint_10(PlayerState *self, AssetId *assetId, f32 *arg2){
    func_808006AC_badata(self, D_80802378_badata, assetId, arg2);
}

void badata_entrypoint_11(PlayerState *self, AssetId *assetId, f32 *arg2){
    func_808006AC_badata(self, D_80802258_badata, assetId, arg2);
}

void badata_entrypoint_12(PlayerState *self, s32 *arg1, f32 *arg2) {
    s32 tmp_v0 = func_80800000_badata(self);
    BaData_4 *tmp_v1 = &D_80802498_badata[tmp_v0];
    *arg1  = tmp_v1->unk2;
    *arg2  = tmp_v1->unk8;
}

void badata_entrypoint_13(PlayerState *self, s32 *arg1, f32 *arg2) {
    s32 tmp_v0 = func_80800000_badata(self);
    BaData_4 *tmp_v1 = &D_80802498_badata[tmp_v0];
    *arg1  = tmp_v1->unk0;
    *arg2  = tmp_v1->unk4;
}

s32 badata_entrypoint_14(PlayerState *self) {
    return D_80801640_badata[func_80800000_badata(self)];
}

s32 badata_entrypoint_15(PlayerState *self) {
    return D_80801664_badata[func_80800000_badata(self)];
}

s32 badata_entrypoint_16(void) {
    return 11;
}

s32 func_80800AA4_badata(PlayerState *self, BaData_5 *arg1, s32 index, s32 *arg3, f32 *arg4, s32 *arg5) {
    s32 max;
    s32 valid;
    s32 tmp_v0;

    valid = 1;
    tmp_v0 = func_80800000_badata(self);
    max = arg1[tmp_v0].count;
    if(index >= max) {
        index = 0;
        valid = 0;
    }
    *arg3 = arg1[tmp_v0].unk0[index].unk0;
    *arg4 = arg1[tmp_v0].unk0[index].unk4 + arg1[tmp_v0].unk8;
    *arg5 = arg1[tmp_v0].unk0[index].unk2;
    return valid;
}


s32 badata_entrypoint_17(PlayerState *self, s32 index, s32 *arg2, f32 *arg3, s32 *arg4) {
    return func_80800AA4_badata(self, D_808010C8_badata, index, arg2, arg3, arg4);
}

f32 badata_entrypoint_18(PlayerState *self) {
    return D_808010C8_badata[func_80800000_badata(self)].unk8;
}

s32 badata_entrypoint_19(PlayerState *self, s32 index, s32 *arg2, f32 *arg3, s32 *arg4) {
    return func_80800AA4_badata(self, D_80801298_badata, index, arg2, arg3, arg4);
}

s32 badata_entrypoint_20(PlayerState *self) {
    if (0.5f < rand_f()) {
        return D_80801568_badata[func_80800000_badata(self)].unk2;
    } else {
        return D_80801568_badata[func_80800000_badata(self)].unk4;
    }
}

BanjoStateId badata_entrypoint_21(PlayerState *self) {
    return D_80801A78_badata[func_80800000_badata(self)].unk0;
}

s32 badata_entrypoint_22(PlayerState *self) {
    return D_80801718_badata[func_80800000_badata(self)].unk0;
}

s32 badata_entrypoint_23(PlayerState *self) {
    return D_80802018_badata[func_80800000_badata(self)].unk0;
}

s32 badata_entrypoint_24(PlayerState *self) {
    return D_808014D8_badata[func_80800000_badata(self)];
}

s32 badata_entrypoint_25(PlayerState *self) {
    return D_80801520_badata[func_80800000_badata(self)];
}

s32 badata_entrypoint_26(PlayerState *self) {
    return D_80801568_badata[func_80800000_badata(self)].unk0;
}

s32 badata_entrypoint_27(PlayerState *self) {
    func_80800000_badata(self);
    return D_80801448_badata[func_80800000_badata(self)];
}

void (*badata_entrypoint_28(PlayerState *self))(PlayerState *, f32) {
    return D_80801688_badata[func_80800000_badata(self)];
}

s32 badata_entrypoint_29(PlayerState *self) {
    return D_80802138_badata[func_80800000_badata(self)].unk0;
}


s32 badata_entrypoint_30(PlayerState *self, s32 arg1) {
    switch (arg1) {
        case 1:
            return 0x73;

        case 2:
            return 0x74;

        case 3:
            return 0x75;

        case 4:
            return 0x74;
    }
    return 0;
}

s32 badata_entrypoint_31(PlayerState *self) {
    return D_80802378_badata[func_80800000_badata(self)].unk0;
}

s32 badata_entrypoint_32(PlayerState *self) {
    return D_80802258_badata[func_80800000_badata(self)].unk0;
}

s32 badata_entrypoint_33(PlayerState *self) {
    switch (func_8009EA64()) {
        case PROP_305_DODGEM_CAR:
            return 0x12A;

        case PROP_171_CLOCKWORK_MOUSE:
            return 0x7C;
        
        case PROP_2A2_SAUCER_OF_PERIL:
            return 0x12B;
        
        case PROP_38A_HANDCART:
            return 0xB7;
    }
    return 0xB7;
}

// The idle state of the player's current form.
s32 badata_entrypoint_34(PlayerState *self) {
    return D_80801490_badata[func_80800000_badata(self)];
}

s32 badata_entrypoint_35(PlayerState *self) {
    return D_80801490_badata[func_80800388_badata(self)];
}
