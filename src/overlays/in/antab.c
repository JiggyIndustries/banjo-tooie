#include "common.h"
#include "an/seq.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "core2/map/mapModel.h"
#include "core2/nc/camera_motor2.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"


typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 *unk10;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 pad16[2];
} AntabEffectPreset;
// The cue set of an animation; ended by a cue set of 0.
typedef struct {
    /* 0x0 */ s16 anim_id;
    /* 0x2 */ s16 cue_set;
} AntabCue;
extern void _chanim_entrypoint_4(s16 *, f32, ActorMarker *, s32, s32);
extern void _anseq_entrypoint_4(s16 *, f32, void (*)(), s32, s32, s32, s32);
extern void _chanim_entrypoint_5(s16 *, f32, ActorMarker *, s32, s32);

AntabCue D_80806A90_inantab[6] = {{ASSET_4DD_ANIM_CS_KING_JINGALING_UNKNOWN, 0x4C}, {ASSET_4EC_ANIM_CS_KING_JINGALING_UNKNOWN, 0x4D}, {ASSET_4ED_ANIM_CS_KING_JINGALING_UNKNOWN, 0x50}, {ASSET_4EE_ANIM_CS_KING_JINGALING_UNKNOWN, 0x4E}, {ASSET_4EF_ANIM_CS_KING_JINGALING_UNKNOWN, 0x4F}, {0x0, 0x0}};
AntabCue D_80806AA8_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x4}, {0x0, 0x0}};
AntabCue D_80806AB0_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x2}, {0x0, 0x0}};
AntabCue D_80806AB8_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x2}, {0x0, 0x0}};
AntabCue D_80806AC0_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x3}, {0x0, 0x0}};
AntabCue D_80806AC8_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x1}, {0x0, 0x0}};
AntabCue D_80806AD0_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x5}, {0x0, 0x0}};
AntabCue D_80806AD8_inantab[18] = {
    {ASSET_388_ANIM_UNKNOWN, 0x6}, {ASSET_419_ANIM_UNKNOWN, 0x2B}, {ASSET_B4_ANIM_BSMUMMOVE_RUN, 0x2C}, {ASSET_44B_ANIM_CS_MUMBO_UNKNOWN, 0x2D}, {ASSET_461_ANIM_CS_MUMBO_UNKNOWN, 0x2E}, {ASSET_462_ANIM_CS_MUMBO_RUN, 0x2F},
    {ASSET_467_ANIM_CS_MUMBO_UNKNOWN, 0x30}, {ASSET_465_ANIM_CS_MUMBO_UNKNOWN, 0x31}, {ASSET_468_ANIM_CS_MUMBO_UNKNOWN, 0x32}, {ASSET_46A_ANIM_CS_MUMBO_UNKNOWN, 0x33}, {ASSET_51F_ANIM_CS_MUMBO_KICK_GRUNTY_HEAD, 0x5A}, {ASSET_4F5_ANIM_CS_MUMBO_UNKNOWN, 0x5B},
    {ASSET_4F6_ANIM_CS_MUMBO_UNKNOWN, 0x5B}, {ASSET_50F_ANIM_CS_MUMBO_UNKNOWN, 0x5B}, {ASSET_514_ANIM_CS_MUMBO_UNKNOWN, 0x5B}, {ASSET_473_ANIM_CS_MUMBO_UNKNOWN, 0x5B}, {ASSET_B5_ANIM_BSMUMSTILL_IDLE, 0x5B}, {0x0, 0x0},
};
AntabCue D_80806B20_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x7}, {0x0, 0x0}};
AntabCue D_80806B28_inantab[2] = {{ASSET_3A5_ANIM_UNKNOWN, 0x8}, {0x0, 0x0}};
AntabCue D_80806B30_inantab[4] = {{ASSET_388_ANIM_UNKNOWN, 0x9}, {ASSET_38F_ANIM_UNKNOWN, 0xF}, {ASSET_408_ANIM_UNKNOWN, 0x17}, {0x0, 0x0}};
AntabCue D_80806B40_inantab[2] = {{ASSET_408_ANIM_UNKNOWN, 0xA}, {0x0, 0x0}};
AntabCue D_80806B48_inantab[18] = {
    {ASSET_C_ANIM_BSWALK_RUN, 0x36}, {ASSET_409_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0xB}, {ASSET_472_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x34}, {ASSET_471_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x35}, {ASSET_490_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x36}, {ASSET_48E_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x38},
    {ASSET_6F_ANIM_BSSTAND_IDLE, 0x36}, {ASSET_AE_ANIM_BSSTAND_IDLE_2, 0x36}, {ASSET_A4_ANIM_BSKAZSTILL_IDLE, 0x6A}, {ASSET_52D_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x36}, {ASSET_52E_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x36}, {ASSET_52F_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x36},
    {ASSET_530_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x36}, {ASSET_520_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x36}, {ASSET_521_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x36}, {ASSET_522_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x36}, {ASSET_536_ANIM_CS_BANJO_KAZOOIE_KICK_GRUNTY_HEAD, 0x62}, {0x0, 0x0},
};
AntabCue D_80806B90_inantab[31] = {
    {ASSET_40B_ANIM_CS_BOTTLES_UNKNOWN, 0xC}, {ASSET_46B_ANIM_CS_BOTTLES_UNKNOWN, 0xC}, {ASSET_46C_ANIM_CS_BOTTLES_UNKNOWN, 0xC}, {ASSET_46D_ANIM_CS_BOTTLES_UNKNOWN, 0xC}, {ASSET_46E_ANIM_CS_BOTTLES_UNKNOWN, 0xC}, {ASSET_46F_ANIM_CS_BOTTLES_UNKNOWN, 0xC},
    {ASSET_45F_ANIM_CS_CHARRED_BOTTLES_WALK, 0x1D}, {ASSET_460_ANIM_CS_CHARRED_BOTTLES_IDLE, 0x1E}, {ASSET_510_ANIM_CS_BOTTLES_UNKNOWN, 0x56}, {ASSET_517_ANIM_CS_CHARRED_BOTTLES_UNKNOWN, 0x5C}, {ASSET_518_ANIM_CS_CHARRED_BOTTLES_UNKNOWN, 0x5C}, {ASSET_519_ANIM_CS_CHARRED_BOTTLES_UNKNOWN, 0x5D},
    {ASSET_51A_ANIM_CS_CHARRED_BOTTLES_UNKNOWN, 0x59}, {ASSET_51D_ANIM_CS_CHARRED_BOTTLES_UNKNOWN, 0x5C}, {ASSET_511_ANIM_CS_BOTTLES_UNKNOWN, 0x56}, {ASSET_512_ANIM_CS_BOTTLES_UNKNOWN, 0x56}, {ASSET_513_ANIM_CS_BOTTLES_SLEEP, 0x64}, {ASSET_515_ANIM_CS_BOTTLES_UNKNOWN, 0x57},
    {ASSET_516_ANIM_CS_BOTTLES_UNKNOWN, 0x57}, {ASSET_2C8_ANIM_JAMJARS_IDLE, 0x4A}, {ASSET_51E_ANIM_CS_JAMJARS_UNKNOWN, 0x4A}, {ASSET_524_ANIM_CS_JAMJARS_UNKNOWN, 0x4A}, {ASSET_525_ANIM_CS_JAMJARS_UNKNOWN, 0x4A}, {ASSET_526_ANIM_CS_JAMJARS_UNKNOWN, 0x4A},
    {ASSET_527_ANIM_CS_JAMJARS_UNKNOWN, 0x4A}, {ASSET_537_ANIM_CS_JAMJARS_UNKNOWN, 0x4A}, {ASSET_538_ANIM_CS_JAMJARS_KICK_GRUNTY_HEAD, 0x4B}, {ASSET_50A_ANIM_CS_MRS_BOTTLES_UNKNOWN, 0x53}, {ASSET_50B_ANIM_CS_MRS_BOTTLES_UNKNOWN, 0x53}, {ASSET_50C_ANIM_CS_MRS_BOTTLES_UNKNOWN, 0x53},
    {0x0, 0x0},
};
AntabCue D_80806C0C_inantab[2] = {{ASSET_3AB_ANIM_CS_BREAKABLE_DIRT_BREAK, 0xD}, {0x0, 0x0}};
AntabCue D_80806C14_inantab[4] = {{ASSET_388_ANIM_UNKNOWN, 0xE}, {ASSET_4F_ANIM_BSTWIRL, 0x60}, {ASSET_475_ANIM_CS_BANJO_KAZOOIE_UNKNOWN, 0x63}, {0x0, 0x0}};
AntabCue D_80806C24_inantab[5] = {{ASSET_40F_ANIM_CS_DIGGER_UNKNOWN, 0x10}, {ASSET_411_ANIM_CS_DIGGER_UNKNOWN, 0x11}, {ASSET_412_ANIM_CS_DIGGER_UNKNOWN, 0x12}, {ASSET_448_ANIM_CS_DIGGER_UNKNOWN, 0x1A}, {0x0, 0x0}};
AntabCue D_80806C38_inantab[9] = {
    {ASSET_415_ANIM_CS_MINGELLA_WALK_2, 0x13}, {ASSET_414_ANIM_CS_MINGELLA_WALK, 0x14}, {ASSET_417_ANIM_UNKNOWN, 0x15}, {ASSET_4F0_ANIM_CS_MINGELLA_UNKNOWN, 0x51}, {ASSET_4F1_ANIM_CS_MINGELLA_UNKNOWN, 0x52}, {ASSET_45A_ANIM_CS_MINGELLA_UNKNOWN, 0x13},
    {ASSET_45E_ANIM_CS_MINGELLA_UNKNOWN, 0x13}, {ASSET_50E_ANIM_CS_MINGELLA_UNKNOWN, 0x51}, {0x0, 0x0},
};
AntabCue D_80806C5C_inantab[3] = {{ASSET_422_ANIM_UNKNOWN, 0x16}, {ASSET_474_ANIM_UNKNOWN, 0x39}, {0x0, 0x0}};
AntabCue D_80806C68_inantab[2] = {{ASSET_413_ANIM_UNKNOWN, 0x18}, {0x0, 0x0}};
AntabCue D_80806C70_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x19}, {0x0, 0x0}};
AntabCue D_80806C78_inantab[16] = {
    {ASSET_388_ANIM_UNKNOWN, 0x1B}, {ASSET_38F_ANIM_UNKNOWN, 0x28}, {ASSET_390_ANIM_UNKNOWN, 0x29}, {ASSET_40C_ANIM_UNKNOWN, 0x2A}, {ASSET_8F_ANIM_UNKNOWN, 0x3A}, {ASSET_39B_ANIM_UNKNOWN, 0x3B},
    {ASSET_39C_ANIM_UNKNOWN, 0x3C}, {ASSET_3A2_ANIM_UNKNOWN, 0x3D}, {ASSET_3A5_ANIM_UNKNOWN, 0x3E}, {ASSET_53_ANIM_UNKNOWN, 0x44}, {ASSET_417_ANIM_UNKNOWN, 0x45}, {ASSET_418_ANIM_UNKNOWN, 0x46},
    {ASSET_419_ANIM_UNKNOWN, 0x58}, {ASSET_3AA_ANIM_JINGALING_COUCH_IDLE, 0x5F}, {ASSET_452_ANIM_UNKNOWN, 0x5E}, {0x0, 0x0},
};
AntabCue D_80806CB8_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x1C}, {0x0, 0x0}};
AntabCue D_80806CC0_inantab[9] = {
    {ASSET_446_ANIM_CS_GRUNTY_UNKNOWN, 0x1F}, {ASSET_449_ANIM_CS_GRUNTY_UNKNOWN, 0x20}, {ASSET_44A_ANIM_CS_GRUNTY_UNKNOWN, 0x21}, {ASSET_451_ANIM_CS_GRUNTY_UNKNOWN, 0x22}, {ASSET_44F_ANIM_CS_GRUNTY_WALK, 0x23}, {ASSET_450_ANIM_CS_GRUNTY_UNKNOWN, 0x24},
    {ASSET_492_ANIM_CS_GRUNTY_UNKNOWN, 0x37}, {ASSET_454_ANIM_CS_GRUNTY_UNKNOWN, 0x26}, {0x0, 0x0},
};
AntabCue D_80806CE4_inantab[3] = {{ASSET_452_ANIM_UNKNOWN, 0x25}, {ASSET_541_ANIM_CS_GRUNTYS_EYE_UNKNOWN, 0x67}, {0x0, 0x0}};
AntabCue D_80806CF0_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x27}, {0x0, 0x0}};
AntabCue D_80806CF8_inantab[6] = {{ASSET_388_ANIM_UNKNOWN, 0x3F}, {ASSET_38F_ANIM_UNKNOWN, 0x40}, {ASSET_390_ANIM_UNKNOWN, 0x41}, {ASSET_25C_ANIM_KLUNGO_IDLE, 0x42}, {ASSET_264_ANIM_KLUNGO_WALK, 0x43}, {0x0, 0x0}};
AntabCue D_80806D10_inantab[4] = {{ASSET_388_ANIM_UNKNOWN, 0x47}, {ASSET_38F_ANIM_UNKNOWN, 0x48}, {ASSET_390_ANIM_UNKNOWN, 0x49}, {0x0, 0x0}};
AntabCue D_80806D20_inantab[6] = {{ASSET_4FD_ANIM_CS_WUMBA_UNKNOWN, 0x54}, {ASSET_502_ANIM_CS_WUMBA_UNKNOWN, 0x55}, {ASSET_509_ANIM_CS_WUMBA_UNKNOWN, 0x54}, {ASSET_535_ANIM_CS_WUMBA_KICK_GRUNTY_HEAD_2, 0x61}, {ASSET_533_ANIM_CS_WUMBA_KICK_GRUNTY_HEAD, 0x61}, {0x0, 0x0}};
AntabCue D_80806D38_inantab[2] = {{ASSET_4F4_ANIM_CS_ENDING_KLUNGO_UNKNOWN, 0x65}, {0x0, 0x0}};
AntabCue D_80806D40_inantab[2] = {{ASSET_540_ANIM_CS_ENERGY_GAINED_BOB_UNKNOWN, 0x66}, {0x0, 0x0}};
AntabCue D_80806D48_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x68}, {0x0, 0x0}};
AntabCue D_80806D50_inantab[2] = {{ASSET_388_ANIM_UNKNOWN, 0x69}, {0x0, 0x0}};
AntabCue D_80806D58_inantab[1] = {{ASSET_6F_ANIM_BSSTAND_IDLE, 0x6B}};
// The cues of each character.
AntabCue *D_80806D5C_inantab[35] = {
    NULL, D_80806AB8_inantab, D_80806AC0_inantab, D_80806AC8_inantab,
    D_80806AB0_inantab, D_80806AA8_inantab, D_80806AD0_inantab, D_80806AD8_inantab,
    D_80806B20_inantab, D_80806B28_inantab, D_80806B30_inantab, D_80806B40_inantab,
    D_80806B48_inantab, D_80806B90_inantab, D_80806C0C_inantab, D_80806C14_inantab,
    D_80806C24_inantab, D_80806C38_inantab, D_80806C5C_inantab, D_80806C68_inantab,
    D_80806C70_inantab, D_80806C78_inantab, D_80806CB8_inantab, D_80806CC0_inantab,
    D_80806CE4_inantab, D_80806CF0_inantab, D_80806CF8_inantab, D_80806D10_inantab,
    D_80806A90_inantab, D_80806D20_inantab, D_80806D38_inantab, D_80806D40_inantab,
    D_80806D48_inantab, D_80806D50_inantab, D_80806D58_inantab,
};
f32 D_80806DE8_inantab[6] = {0.0f, 0.0f, 0.7f, 1.0f, 1.0f, 1.0f};
f32 D_80806E00_inantab[6] = {0.0f, 0.0f, 0.7f, 1.0f, 1.0f, 1.0f};
f32 D_80806E18_inantab[6] = {0.0f, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f};
AntabEffectPreset D_80806E30_inantab[14] = {3.5f,
                                            0.02f,
                                            2e+01f,
                                            0.001f,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0.9f,
                                            0.001f,
                                            4e+01f,
                                            0.001f,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            2.2f,
                                            0.001f,
                                            17.7f,
                                            0.9f,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            1.8f,
                                            0.001f,
                                            0.28f,
                                            0.8f,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            4.8f,
                                            0.001f,
                                            0.28f,
                                            0.8f,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0x0,
                                            24.8f,
                                            0.001f,
                                            0.75f,
                                            0.7f,
                                            0x0,
                                            0x0,
                                            0x2,
                                            0x0,
                                            0x0,
                                            0.8f,
                                            0.0f,
                                            2e+01f,
                                            0.0f,
                                            D_80806E00_inantab,
                                            0x3,
                                            0x0,
                                            0x0,
                                            0x0,
                                            0.2f,
                                            0.0f,
                                            4.0f,
                                            0.0f,
                                            D_80806E00_inantab,
                                            0x3,
                                            0x0,
                                            0x0,
                                            0x0,
                                            2.2f,
                                            0.0f,
                                            16.0f,
                                            0.0f,
                                            D_80806DE8_inantab,
                                            0x3,
                                            0x0,
                                            0x0,
                                            0x0,
                                            70.8f,
                                            0.001f,
                                            0.35f,
                                            0.5f,
                                            0x0,
                                            0x0,
                                            0x2,
                                            0x0,
                                            0x0,
                                            5.5f,
                                            0.0f,
                                            9.0f,
                                            0.0f,
                                            D_80806E18_inantab,
                                            0x3,
                                            0x0,
                                            0x0,
                                            0x0,
                                            8.6f,
                                            0.0f,
                                            9.0f,
                                            0.0f,
                                            D_80806E18_inantab,
                                            0x3,
                                            0x0,
                                            0x0,
                                            0x0,
                                            5.5f,
                                            0.0f,
                                            3e+01f,
                                            0.0f,
                                            D_80806E18_inantab,
                                            0x3,
                                            0x0,
                                            0x0,
                                            0x0,
                                            1.5f,
                                            0.0f,
                                            8.0f,
                                            0.0f,
                                            D_80806E18_inantab,
                                            0x3,
                                            0x0,
                                            0x0,
                                            0x0};
f32 D_80806F80_inantab[3] = {0.2f, 0.24f, 0.26f};
f32 D_80806F8C_inantab[3] = {0.22f, 0.25f, 0.27f};
f32 D_80806F98_inantab[3] = {0.3f, 0.33f, 0.35f};
f32 D_80806FA4_inantab[3] = {0.31f, 0.34f, 0.36f};
f32 D_80806FB0_inantab[10] = {0.8f, 0.83f, 0.85f, 0.81f, 0.84f, 0.86f, 0.9f, 0.93f, 0.91f, 0.93f};
f32 D_80806FD8_inantab[2] = {0.265f, 0.865f};
f32 D_80806FE0_inantab[22] = {0.2f,  0.24f, 0.26f, 0.22f, 0.25f, 0.27f, 0.3f,  0.33f,
                              0.35f, 0.31f, 0.34f, 0.36f, 0.8f,  0.83f, 0.85f, 0.81f,
                              0.84f, 0.86f, 0.9f,  0.93f, 0.91f, 0.93f};
f32 D_80807038_inantab[2] = {0.265f, 0.865f};
f32 D_80807040_inantab[3] = {0.2f, 0.24f, 0.26f};
f32 D_8080704C_inantab[3] = {0.22f, 0.25f, 0.27f};
f32 D_80807058_inantab[3] = {0.3f, 0.33f, 0.35f};
f32 D_80807064_inantab[3] = {0.31f, 0.34f, 0.36f};
f32 D_80807070_inantab[3] = {0.2f, 0.24f, 0.26f};
f32 D_8080707C_inantab[3] = {0.22f, 0.25f, 0.27f};
f32 D_80807088_inantab[3] = {0.3f, 0.33f, 0.35f};
f32 D_80807094_inantab[3] = {0.31f, 0.34f, 0.36f};
f32 D_808070A0_inantab[10] = {0.8f, 0.83f, 0.85f, 0.81f, 0.84f, 0.86f, 0.9f, 0.93f, 0.91f, 0.93f};
f32 D_808070C8_inantab[2] = {0.265f, 0.865f};
f32 D_808070D0_inantab[1] = {0.33f};
f32 D_808070D4_inantab[9] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f};
f32 D_808070F8_inantab[10] = {0.05f, 0.15f, 0.25f, 0.35f, 0.45f, 0.55f, 0.65f, 0.75f, 0.85f, 0.95f};
f32 D_80807120_inantab[9] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f};
f32 D_80807144_inantab[10] = {0.05f, 0.15f, 0.25f, 0.35f, 0.45f, 0.55f, 0.65f, 0.75f, 0.85f, 0.95f};
f32 D_8080716C_inantab[9] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f};
f32 D_80807190_inantab[10] = {0.05f, 0.15f, 0.25f, 0.35f, 0.45f, 0.55f, 0.65f, 0.75f, 0.85f, 0.95f};
f32 D_808071B8_inantab[2] = {0.25f, 0.75f};
f32 D_808071C0_inantab[2] = {0.25f, 0.75f};
f32 D_808071C8_inantab[28] = {0.33f, 0.34f, 0.35f, 0.36f, 0.37f, 0.38f, 0.39f, 0.4f, 0.41f, 0.42f,
                              0.43f, 0.44f, 0.45f, 0.46f, 0.47f, 0.48f, 0.49f, 0.5f, 0.51f, 0.52f,
                              0.53f, 0.54f, 0.55f, 0.56f, 0.57f, 0.58f, 0.59f, 0.6f};
f32 D_80807238_inantab[4] = {0.2805f, 0.2937f, 0.3076f, 0.3336f};
f32 D_80807248_inantab[2] = {0.1247f, 0.1561f};
f32 D_80807250_inantab[4] = {0.2551f, 0.2702f, 0.2877f, 0.3055f};
f32 D_80807260_inantab[3] = {0.375f, 0.3806f, 0.4063f};
f32 D_8080726C_inantab[2] = {0.2145f, 0.2459f};
f32 D_80807274_inantab[3] = {0.3536f, 0.373f, 0.393f};
f32 D_80807280_inantab[3] = {0.2f, 0.24f, 0.26f};
f32 D_8080728C_inantab[3] = {0.22f, 0.25f, 0.27f};
f32 D_80807298_inantab[3] = {0.3f, 0.33f, 0.35f};
f32 D_808072A4_inantab[3] = {0.31f, 0.34f, 0.36f};
f32 D_808072B0_inantab[10] = {0.8f, 0.83f, 0.85f, 0.81f, 0.84f, 0.86f, 0.9f, 0.93f, 0.91f, 0.93f};
f32 D_808072D8_inantab[2] = {0.265f, 0.865f};
f32 D_808072E0_inantab[11] = {0.01f, 0.01f, 0.03f, 0.05f, 0.07f, 0.09f,
                              0.11f, 0.13f, 0.15f, 0.17f, 0.19f};
f32 D_8080730C_inantab[18] = {0.01f, 0.19f, 0.21f, 0.23f, 0.25f, 0.27f, 0.29f, 0.31f, 0.33f,
                              0.35f, 0.37f, 0.39f, 0.41f, 0.43f, 0.45f, 0.47f, 0.49f, 0.51f};
f32 D_80807354_inantab[21] = {0.35f, 0.37f, 0.39f, 0.41f, 0.43f, 0.45f, 0.47f,
                              0.49f, 0.51f, 0.53f, 0.55f, 0.57f, 0.59f, 0.61f,
                              0.63f, 0.65f, 0.67f, 0.69f, 0.71f, 0.73f, 0.75f};
f32 D_808073A8_inantab[44] = {0.01f, 0.01f, 0.03f, 0.05f, 0.07f, 0.09f, 0.11f, 0.13f, 0.15f,
                              0.17f, 0.19f, 0.21f, 0.23f, 0.25f, 0.27f, 0.29f, 0.31f, 0.33f,
                              0.35f, 0.37f, 0.39f, 0.41f, 0.43f, 0.45f, 0.47f, 0.49f, 0.51f,
                              0.53f, 0.55f, 0.57f, 0.59f, 0.61f, 0.63f, 0.65f, 0.67f, 0.69f,
                              0.71f, 0.73f, 0.75f, 0.77f, 0.79f, 0.81f, 0.83f, 0.85f};
f32 D_80807458_inantab[21] = {0.35f, 0.37f, 0.39f, 0.41f, 0.43f, 0.45f, 0.47f,
                              0.49f, 0.51f, 0.53f, 0.55f, 0.57f, 0.59f, 0.61f,
                              0.63f, 0.65f, 0.67f, 0.69f, 0.71f, 0.73f, 0.75f};
f32 D_808074AC_inantab[12] = {0.77f, 0.79f, 0.81f, 0.83f, 0.85f, 0.87f,
                              0.89f, 0.91f, 0.93f, 0.95f, 0.97f, 0.99f};
f32 D_808074DC_inantab[3] = {0.3f, 0.6f, 0.9f};
f32 D_808074E8_inantab[19] = {0.05f, 0.1f, 0.15f, 0.2f, 0.25f, 0.3f, 0.35f, 0.4f, 0.45f, 0.5f,
                              0.55f, 0.6f, 0.65f, 0.7f, 0.75f, 0.8f, 0.85f, 0.9f, 0.95f};
f32 D_80807534_inantab[10] = {0.3f, 0.35f, 0.4f, 0.45f, 0.5f, 0.55f, 0.6f, 0.65f, 0.7f, 0.75f};
f32 D_8080755C_inantab[1] = {0.8f};
f32 D_80807560_inantab[3] = {0.2f, 0.24f, 0.26f};
f32 D_8080756C_inantab[3] = {0.22f, 0.25f, 0.27f};
f32 D_80807578_inantab[3] = {0.3f, 0.33f, 0.35f};
f32 D_80807584_inantab[3] = {0.31f, 0.34f, 0.36f};
f32 D_80807590_inantab[10] = {0.8f, 0.83f, 0.85f, 0.81f, 0.84f, 0.86f, 0.9f, 0.93f, 0.91f, 0.93f};
f32 D_808075B8_inantab[2] = {0.265f, 0.865f};
f32 D_808075C0_inantab[3] = {0.3f, 0.6f, 0.9f};
f32 D_808075CC_inantab[9] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f};
f32 D_808075F0_inantab[9] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f};
f32 D_80807614_inantab[1] = {0.01f};
f32 D_80807618_inantab[1] = {0.01f};
f32 D_8080761C_inantab[9] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f};
f32 D_80807640_inantab[9] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f};
f32 D_80807664_inantab[8] = {0.68f, 0.69f, 0.7f, 0.71f, 0.72f, 0.73f, 0.74f, 0.75f};
f32 D_80807684_inantab[21] = {0.24f, 0.26f, 0.28f, 0.3f,  0.32f, 0.34f, 0.36f,
                              0.38f, 0.4f,  0.42f, 0.44f, 0.46f, 0.48f, 0.5f,
                              0.52f, 0.54f, 0.56f, 0.58f, 0.6f,  0.62f, 0.64f};
f32 D_808076D8_inantab[17] = {0.66f, 0.68f, 0.7f,  0.72f, 0.74f, 0.76f, 0.78f, 0.8f, 0.82f,
                              0.84f, 0.86f, 0.88f, 0.9f,  0.92f, 0.94f, 0.96f, 0.98f};
f32 D_8080771C_inantab[9] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f};
f32 D_80807740_inantab[9] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f};
f32 D_80807764_inantab[1] = {0.1f};
f32 D_80807768_inantab[1] = {0.1f};
f32 D_8080776C_inantab[1] = {0.15f};
f32 D_80807770_inantab[3] = {0.7f, 0.7025f, 0.705f};
f32 D_8080777C_inantab[1] = {0.1f};

void inantab_entrypoint_0(s32 arg0, s32 arg1)
{
    func_800BF744(arg0, arg1);
}

// Registers animation-timed events (lights, fx, sound, sky/map layers) for a cutscene cue set.
s32 func_80800020_inantab(s32 param_0, s16 *param_1, ActorMarker *param_2)
{
    extern f32 D_80806F80_inantab[];
    extern f32 D_80806F8C_inantab[];
    extern f32 D_80806F98_inantab[];
    extern f32 D_80806FA4_inantab[];
    extern f32 D_80806FD8_inantab[];
    extern f32 D_80807038_inantab[];
    extern f32 D_80807040_inantab[];
    extern f32 D_8080704C_inantab[];
    extern f32 D_80807058_inantab[];
    extern f32 D_80807064_inantab[];
    extern f32 D_80807070_inantab[];
    extern f32 D_8080707C_inantab[];
    extern f32 D_80807088_inantab[];
    extern f32 D_80807094_inantab[];
    extern f32 D_808070C8_inantab[];
    extern f32 D_808070D0_inantab[];
    extern f32 D_808070D4_inantab[];
    extern f32 D_808070F8_inantab[];
    extern f32 D_80807120_inantab[];
    extern f32 D_80807144_inantab[];
    extern f32 D_8080716C_inantab[];
    extern f32 D_80807190_inantab[];
    extern f32 D_808071B8_inantab[];
    extern f32 D_808071C0_inantab[];
    extern f32 D_808071C8_inantab[];
    extern f32 D_80807238_inantab[];
    extern f32 D_80807248_inantab[];
    extern f32 D_80807250_inantab[];
    extern f32 D_80807260_inantab[];
    extern f32 D_8080726C_inantab[];
    extern f32 D_80807274_inantab[];
    extern f32 D_80807280_inantab[];
    extern f32 D_8080728C_inantab[];
    extern f32 D_80807298_inantab[];
    extern f32 D_808072A4_inantab[];
    extern f32 D_808072D8_inantab[];
    extern f32 D_808072E0_inantab[];
    extern f32 D_8080730C_inantab[];
    extern f32 D_80807354_inantab[];
    extern f32 D_808073A8_inantab[];
    extern f32 D_80807458_inantab[];
    extern f32 D_808074AC_inantab[];
    extern f32 D_808074DC_inantab[];
    extern f32 D_808074E8_inantab[];
    extern f32 D_80807534_inantab[];
    extern f32 D_8080755C_inantab[];
    extern f32 D_80807560_inantab[];
    extern f32 D_8080756C_inantab[];
    extern f32 D_80807578_inantab[];
    extern f32 D_80807584_inantab[];
    extern f32 D_808075B8_inantab[];
    extern f32 D_808075C0_inantab[];
    extern f32 D_808075CC_inantab[];
    extern f32 D_808075F0_inantab[];
    extern f32 D_80807614_inantab[];
    extern f32 D_80807618_inantab[];
    extern f32 D_8080761C_inantab[];
    extern f32 D_80807640_inantab[];
    extern f32 D_80807664_inantab[];

    extern void _indrv_audio_entrypoint_0(ActorMarker *, s32, s32);
    extern void _indrv_fx_entrypoint_0(ActorMarker *, s32, s32);
    extern void _indrv_lights_entrypoint_0(s32, s32, s32);
    extern void _inantab_entrypoint_0(s32, s32);
    extern void _inantab_entrypoint_3(s32, s32, s32);

#define AN2(t, cb, a, b) _anseq_entrypoint_2(param_1, t, cb, a, b)

#define AN3(t, cb, a, b, c) _anseq_entrypoint_3(param_1, t, cb, a, b, c)

#define CH(t, a, b) _chanim_entrypoint_4(param_1, t, param_2, a, b)

#define FOR_AN2(first, count, cb, a, b)                                                            \
    {                                                                                              \
        s32 local_0;                                                                               \
        for (local_0 = 0; local_0 < count; local_0++) {                                            \
            AN2(first[local_0], cb, a, b);                                                         \
        }                                                                                          \
    }

#define FOR_AN3(first, count, cb, a, b, c)                                                         \
    {                                                                                              \
        s32 local_0;                                                                               \
        for (local_0 = 0; local_0 < count; local_0++) {                                            \
            AN3(first[local_0], cb, a, b, c);                                                      \
        }                                                                                          \
    }

#define FOR_CH(first, count, a, b)                                                                 \
    {                                                                                              \
        s32 local_0;                                                                               \
        for (local_0 = 0; local_0 < count; local_0++) {                                            \
            CH(first[local_0], a, b);                                                              \
        }                                                                                          \
    }

    switch (param_0) {
        case 1:
            FOR_AN2(D_80806F80_inantab, 3, func_800BFCD0, 1, 1);
            FOR_AN2(D_80806F8C_inantab, 3, func_800BFCD0, 1, 0);
            FOR_AN2(D_80806F80_inantab, 3, func_800BFCD0, 2, 1);
            FOR_AN2(D_80806F8C_inantab, 3, func_800BFCD0, 2, 0);
            FOR_AN2(D_80806F80_inantab, 3, func_800BFCD0, 3, 1);
            FOR_AN2(D_80806F8C_inantab, 3, func_800BFCD0, 3, 0);

            FOR_AN2(D_80806F98_inantab, 3, func_800BFCD0, 4, 1);
            FOR_AN2(D_80806FA4_inantab, 3, func_800BFCD0, 4, 0);
            FOR_AN2(D_80806F98_inantab, 3, func_800BFCD0, 5, 1);
            FOR_AN2(D_80806FA4_inantab, 3, func_800BFCD0, 5, 0);
            FOR_AN2(D_80806F98_inantab, 3, func_800BFCD0, 6, 1);
            FOR_AN2(D_80806FA4_inantab, 3, func_800BFCD0, 6, 0);

            FOR_AN3(D_80806F80_inantab, 3, _indrv_lights_entrypoint_0, 0x10000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806F8C_inantab, 3, _indrv_lights_entrypoint_0, 0x10000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80806F98_inantab, 3, _indrv_lights_entrypoint_0, 0x10000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806FA4_inantab, 3, _indrv_lights_entrypoint_0, 0x10000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80806F80_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806F8C_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0, 0x19);
            FOR_AN3(D_80806F98_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806FA4_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0, 0x19);

            FOR_AN3(D_80806F80_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806F8C_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0, 0x19);
            FOR_AN3(D_80806F98_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806FA4_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0, 0x19);

            FOR_AN3(D_80806F80_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806F8C_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0, 0x19);
            FOR_AN3(D_80806F98_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806FA4_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0, 0x19);

            FOR_AN3(D_80806F80_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806F8C_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0, 0x19);
            FOR_AN3(D_80806F98_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x7CCBFF00, 0);
            FOR_AN3(D_80806FA4_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0, 0x19);

            FOR_AN3(D_80806FD8_inantab, 2, _indrv_audio_entrypoint_0, *(s32 *) &param_2, 1, -2);
            return 1;

        case 43:
            CH(0.0f, 5, 0);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 0);
            return 1;

        case 44:
            CH(0.0f, 5, 0);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 0);
            return 1;

        case 45:
            CH(0.0f, 5, 0);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 0);
            return 1;

        case 46:
            CH(0.0f, 5, 0);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 0);
            return 1;

        case 47:
            CH(0.0f, 5, 0);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 0);
            return 1;

        case 48:
            CH(0.0f, 5, 1);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 1);
            return 1;

        case 49:
            CH(0.0f, 5, 1);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 1);
            return 1;

        case 50:
            CH(0.0f, 5, 1);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 1);
            return 1;

        case 51:
            CH(0.0f, 5, 1);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 1);
            return 1;

        case 90:
            CH(0.0f, 5, 0);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 0);
            CH(0.0f, 9, 1);
            CH(0.980000019f, 9, 0);
            return 1;

        case 91:
            CH(0.0f, 5, 0);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 0);
            CH(0.0f, 9, 0);
            return 1;

        case 7:
            FOR_AN3(D_80807038_inantab, 2, _indrv_audio_entrypoint_0, *(s32 *) &param_2, 2, -2);
            return 1;

        case 8:
            FOR_CH(D_80807040_inantab, 3, 1, 1);
            FOR_CH(D_8080704C_inantab, 3, 1, 0);
            FOR_CH(D_80807058_inantab, 3, 1, 1);
            FOR_CH(D_80807064_inantab, 3, 1, 0);
            return 1;

        case 9:
            FOR_AN2(D_80807070_inantab, 3, func_800BFCD0, 1, 1);
            FOR_AN2(D_8080707C_inantab, 3, func_800BFCD0, 1, 0);
            FOR_AN2(D_80807070_inantab, 3, func_800BFCD0, 2, 1);
            FOR_AN2(D_8080707C_inantab, 3, func_800BFCD0, 2, 0);
            FOR_AN2(D_80807070_inantab, 3, func_800BFCD0, 3, 1);
            FOR_AN2(D_8080707C_inantab, 3, func_800BFCD0, 3, 0);
            FOR_AN2(D_80807070_inantab, 3, func_800BFCD0, 4, 1);
            FOR_AN2(D_8080707C_inantab, 3, func_800BFCD0, 4, 0);
            FOR_AN2(D_80807070_inantab, 3, func_800BFCD0, 5, 1);
            FOR_AN2(D_8080707C_inantab, 3, func_800BFCD0, 5, 0);
            FOR_AN2(D_80807070_inantab, 3, func_800BFCD0, 6, 1);
            FOR_AN2(D_8080707C_inantab, 3, func_800BFCD0, 6, 0);

            FOR_AN2(D_80807088_inantab, 3, func_800BFCD0, 1, 1);
            FOR_AN2(D_80807094_inantab, 3, func_800BFCD0, 1, 0);
            FOR_AN2(D_80807088_inantab, 3, func_800BFCD0, 2, 1);
            FOR_AN2(D_80807094_inantab, 3, func_800BFCD0, 2, 0);
            FOR_AN2(D_80807088_inantab, 3, func_800BFCD0, 3, 1);
            FOR_AN2(D_80807094_inantab, 3, func_800BFCD0, 3, 0);
            FOR_AN2(D_80807088_inantab, 3, func_800BFCD0, 4, 1);
            FOR_AN2(D_80807094_inantab, 3, func_800BFCD0, 4, 0);
            FOR_AN2(D_80807088_inantab, 3, func_800BFCD0, 5, 1);
            FOR_AN2(D_80807094_inantab, 3, func_800BFCD0, 5, 0);
            FOR_AN2(D_80807088_inantab, 3, func_800BFCD0, 6, 1);
            FOR_AN2(D_80807094_inantab, 3, func_800BFCD0, 6, 0);

            FOR_AN3(D_80807070_inantab, 3, _indrv_lights_entrypoint_0, 0x10000, 0x95AFFF00, 0);
            FOR_AN3(D_8080707C_inantab, 3, _indrv_lights_entrypoint_0, 0x10000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807088_inantab, 3, _indrv_lights_entrypoint_0, 0x10000, 0x95AFFF00, 0);
            FOR_AN3(D_80807094_inantab, 3, _indrv_lights_entrypoint_0, 0x10000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807070_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x95AFFF00, 0);
            FOR_AN3(D_8080707C_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807088_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x95AFFF00, 0);
            FOR_AN3(D_80807094_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807070_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0x95AFFF00, 0);
            FOR_AN3(D_8080707C_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807088_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0xAECBFF00, 0);
            FOR_AN3(D_80807094_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807070_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x95AFFF00, 0);
            FOR_AN3(D_8080707C_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807088_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x7CCBFF00, 0);
            FOR_AN3(D_80807094_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807070_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x95AFFF00, 0);
            FOR_AN3(D_8080707C_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807088_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x7CCBFF00, 0);
            FOR_AN3(D_80807094_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807070_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x95AFFF00, 0);
            FOR_AN3(D_8080707C_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807088_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x95AFFF00, 0);
            FOR_AN3(D_80807094_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807070_inantab, 3, _indrv_lights_entrypoint_0, 0x80000, 0x95AFFF00, 0);
            FOR_AN3(D_8080707C_inantab, 3, _indrv_lights_entrypoint_0, 0x80000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807088_inantab, 3, _indrv_lights_entrypoint_0, 0x80000, 0x95AFFF00, 0);
            FOR_AN3(D_80807094_inantab, 3, _indrv_lights_entrypoint_0, 0x80000, 0x6D87FF00, 0x19);

            FOR_AN3(D_808070C8_inantab, 2, _indrv_audio_entrypoint_0, *(s32 *) &param_2, 1, -2);
            return 1;

        case 10:
            FOR_AN3(D_808070D0_inantab, 1, _indrv_lights_entrypoint_0, 0x60000, 0x00FF0000, 0x100);
            return 1;

        case 25:
            AN3(0.01f, _inantab_entrypoint_3, *(s32 *) &param_2, 6, -1);
            return 1;

        case 11:
            CH(0.01f, 3, 1);
            CH(0.01f, 4, 1);
            CH(0.01f, 9, 1);
            CH(0.01f, 10, 0);
            CH(0.01f, 11, 0);
            CH(0.01f, 5, 1);
            CH(0.01f, 6, 1);
            CH(0.01f, 7, 0);
            return 1;

        case 52:
            CH(0.01f, 3, 1);
            CH(0.01f, 4, 1);
            CH(0.01f, 9, 1);
            CH(0.01f, 10, 0);
            CH(0.01f, 11, 0);
            CH(0.01f, 5, 1);
            CH(0.01f, 6, 1);
            CH(0.01f, 7, 0);
            return 1;

        case 53:
            CH(0.01f, 3, 1);
            CH(0.01f, 4, 1);
            CH(0.01f, 9, 1);
            CH(0.01f, 10, 0);
            CH(0.01f, 11, 0);
            CH(0.01f, 5, 1);
            CH(0.01f, 6, 1);
            CH(0.01f, 7, 0);
            return 1;

        case 56:
            CH(0.01f, 3, 1);
            CH(0.01f, 4, 1);
            CH(0.01f, 9, 1);
            CH(0.01f, 10, 0);
            CH(0.01f, 11, 0);
            CH(0.01f, 5, 1);
            CH(0.01f, 6, 1);
            CH(0.01f, 7, 0);
            return 1;

        case 54:
            CH(0.01f, 3, 1);
            CH(0.01f, 4, 1);
            CH(0.01f, 9, 1);
            CH(0.01f, 10, 0);
            CH(0.01f, 11, 0);
            CH(0.01f, 5, 0);
            CH(0.01f, 6, 0);
            CH(0.01f, 7, 0);
            return 1;

        case 98:
            CH(0.0f, 3, 1);
            CH(0.0f, 4, 1);
            CH(0.0f, 9, 1);
            CH(0.0f, 10, 0);
            CH(0.0f, 11, 0);
            CH(0.0f, 5, 0);
            CH(0.0f, 6, 0);
            CH(0.0f, 7, 1);
            return 1;

        case 106:
            CH(0.01f, 3, 1);
            CH(0.01f, 4, 1);
            CH(0.01f, 5, 1);
            CH(0.01f, 6, 1);
            CH(0.01f, 7, 1);
            CH(0.01f, 0x32, 1);
            CH(0.01f, 0x33, 1);
            return 1;

        case 107:
            CH(0.01f, 3, 1);
            CH(0.01f, 4, 0);
            CH(0.01f, 9, 0);
            CH(0.01f, 10, 0);
            CH(0.01f, 11, 0);
            CH(0.01f, 5, 0);
            CH(0.01f, 6, 0);
            CH(0.01f, 7, 0);
            return 1;
        case 12:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 1);
            CH(0.01f, 4, 0);
            CH(0.01f, 5, 1);
            CH(0.01f, 6, 0);
            return 1;

        case 92:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 0);
            CH(0.01f, 4, 0);
            CH(0.01f, 5, 0);
            CH(0.01f, 6, 0);
            return 1;

        case 93:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 0);
            CH(0.01f, 4, 0);
            CH(0.01f, 5, 0);
            CH(0.01f, 6, 0);
            FOR_AN3(D_808070D4_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 23, 6);
            FOR_AN3(D_808070F8_inantab, 10, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 23, 6);
            AN3(0.915199995f, _inantab_entrypoint_3, *(s32 *) &param_2, 3, -1);
            return 1;

        case 29:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 0);
            CH(0.01f, 4, 0);
            CH(0.01f, 5, 0);
            CH(0.01f, 6, 0);
            FOR_AN3(D_80807120_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 13, 5);
            FOR_AN3(D_80807120_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 13, 6);
            FOR_AN3(D_80807144_inantab, 10, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 13, 5);
            FOR_AN3(D_80807144_inantab, 10, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 13, 6);
            return 1;

        case 30:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 0);
            CH(0.01f, 4, 0);
            CH(0.01f, 5, 0);
            CH(0.01f, 6, 0);
            FOR_AN3(D_8080716C_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 13, 5);
            FOR_AN3(D_8080716C_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 13, 6);
            FOR_AN3(D_80807190_inantab, 10, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 13, 5);
            FOR_AN3(D_80807190_inantab, 10, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 13, 6);
            return 1;

        case 86:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 2);
            CH(0.01f, 4, 1);
            CH(0.01f, 5, 0);
            CH(0.01f, 6, 0);
            return 1;

        case 89:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 0);
            CH(0.01f, 4, 0);
            CH(0.01f, 5, 0);
            CH(0.01f, 6, 0);
            CH(0.08f, 3, 1);
            CH(0.970000029f, 3, 0);
            return 1;

        case 87:
            CH(0.0f, 4, 0);
            CH(0.0f, 3, 0);
            CH(0.0f, 4, 0);
            CH(0.0f, 5, 0);
            CH(0.0f, 6, 1);
            return 1;

        case 100:
            CH(0.0f, 4, 0);
            CH(0.0f, 3, 0);
            CH(0.0f, 4, 0);
            CH(0.0f, 5, 0);
            CH(0.0f, 6, 1);
            FOR_AN3(D_808071B8_inantab, 2, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 25, 4);
            return 1;

        case 74:
            CH(0.01f, 1, 0);
            CH(0.01f, 2, 0);
            CH(0.01f, 3, 0);
            CH(0.01f, 4, 0);
            CH(0.01f, 5, 1);
            CH(0.01f, 6, 1);
            CH(0.01f, 7, 0);
            CH(0.01f, 8, 0);
            return 1;

        case 75:
            CH(0.0f, 1, 0);
            CH(0.0f, 2, 0);
            CH(0.0f, 3, 0);
            CH(0.0f, 4, 0);
            CH(0.0f, 5, 1);
            CH(0.0f, 6, 1);
            CH(0.0f, 7, 0);
            CH(0.0f, 8, 1);
            return 1;

        case 83:
            CH(0.01f, 3, 2);
            return 1;

        case 101:
            FOR_AN3(D_808071C0_inantab, 2, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 25, 4);
            return 1;

        case 102:
            AN2(0.660000026f, _inantab_entrypoint_0, 4, 1);
            AN2(0.660000026f, _inantab_entrypoint_0, 3, 0);
            return 1;

        case 13:
            FOR_AN3(D_808071C8_inantab, 28, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 1, 4);
            FOR_AN3(D_808071C8_inantab, 28, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 1, 13);
            FOR_AN3(D_808071C8_inantab, 28, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 3, 5);
            FOR_AN3(D_80807238_inantab, 4, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 2, 7);
            FOR_AN3(D_80807248_inantab, 2, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 2, 8);
            FOR_AN3(D_80807250_inantab, 4, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 2, 9);
            FOR_AN3(D_80807260_inantab, 3, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 2, 10);
            FOR_AN3(D_8080726C_inantab, 2, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 2, 11);
            FOR_AN3(D_80807274_inantab, 3, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 2, 12);
            return 1;

        case 14:
            CH(0.0f, 3, 1);
            return 1;

        case 96:
            CH(0.0f, 3, 0);
            return 1;

        case 99:
            CH(0.0f, 3, 0);
            AN3(0.001f, _inantab_entrypoint_3, *(s32 *) &param_2, 1, -1);
            return 1;

        case 15:
            FOR_AN2(D_80807280_inantab, 3, func_800BFCD0, 1, 1);
            FOR_AN2(D_8080728C_inantab, 3, func_800BFCD0, 1, 0);
            FOR_AN2(D_80807280_inantab, 3, func_800BFCD0, 2, 1);
            FOR_AN2(D_8080728C_inantab, 3, func_800BFCD0, 2, 0);
            FOR_AN2(D_80807280_inantab, 3, func_800BFCD0, 3, 1);
            FOR_AN2(D_8080728C_inantab, 3, func_800BFCD0, 3, 0);
            FOR_AN2(D_80807280_inantab, 3, func_800BFCD0, 4, 1);
            FOR_AN2(D_8080728C_inantab, 3, func_800BFCD0, 4, 0);
            FOR_AN2(D_80807280_inantab, 3, func_800BFCD0, 5, 1);
            FOR_AN2(D_8080728C_inantab, 3, func_800BFCD0, 5, 0);
            FOR_AN2(D_80807280_inantab, 3, func_800BFCD0, 6, 1);
            FOR_AN2(D_8080728C_inantab, 3, func_800BFCD0, 6, 0);

            FOR_AN2(D_80807298_inantab, 3, func_800BFCD0, 1, 1);
            FOR_AN2(D_808072A4_inantab, 3, func_800BFCD0, 1, 0);
            FOR_AN2(D_80807298_inantab, 3, func_800BFCD0, 2, 1);
            FOR_AN2(D_808072A4_inantab, 3, func_800BFCD0, 2, 0);
            FOR_AN2(D_80807298_inantab, 3, func_800BFCD0, 3, 1);
            FOR_AN2(D_808072A4_inantab, 3, func_800BFCD0, 3, 0);
            FOR_AN2(D_80807298_inantab, 3, func_800BFCD0, 4, 1);
            FOR_AN2(D_808072A4_inantab, 3, func_800BFCD0, 4, 0);
            FOR_AN2(D_80807298_inantab, 3, func_800BFCD0, 5, 1);
            FOR_AN2(D_808072A4_inantab, 3, func_800BFCD0, 5, 0);
            FOR_AN2(D_80807298_inantab, 3, func_800BFCD0, 6, 1);
            FOR_AN2(D_808072A4_inantab, 3, func_800BFCD0, 6, 0);

            FOR_AN3(D_80807280_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x95AFFF00, 0);
            FOR_AN3(D_8080728C_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807298_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x95AFFF00, 0);
            FOR_AN3(D_808072A4_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807280_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x95AFFF00, 0);
            FOR_AN3(D_8080728C_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807298_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x7CCBFF00, 0);
            FOR_AN3(D_808072A4_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807280_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x95AFFF00, 0);
            FOR_AN3(D_8080728C_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807298_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x7CCBFF00, 0);
            FOR_AN3(D_808072A4_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807280_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x95AFFF00, 0);
            FOR_AN3(D_8080728C_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807298_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x95AFFF00, 0);
            FOR_AN3(D_808072A4_inantab, 3, _indrv_lights_entrypoint_0, 0x70000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807280_inantab, 3, _indrv_lights_entrypoint_0, 0x80000, 0x95AFFF00, 0);
            FOR_AN3(D_8080728C_inantab, 3, _indrv_lights_entrypoint_0, 0x80000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807298_inantab, 3, _indrv_lights_entrypoint_0, 0x80000, 0x95AFFF00, 0);
            FOR_AN3(D_808072A4_inantab, 3, _indrv_lights_entrypoint_0, 0x80000, 0x6D87FF00, 0x19);

            FOR_AN3(D_808072D8_inantab, 2, _indrv_audio_entrypoint_0, *(s32 *) &param_2, 1, -2);
            return 1;

        case 16:
            CH(0.0f, 5, 1);
            AN3(0.001f, _inantab_entrypoint_3, *(s32 *) &param_2, 2, -1);
            FOR_AN3(D_808072E0_inantab, 11, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 4, 4);
            FOR_AN3(D_8080730C_inantab, 18, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 4, 5);
            FOR_AN3(D_80807354_inantab, 21, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 4, 6);
            FOR_AN3(D_808073A8_inantab, 44, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 5, 7);
            return 1;

        case 17:
            AN3(0.697000027f, _inantab_entrypoint_3, *(s32 *) &param_2, 3, -1);
            AN3(0.99000001f, _inantab_entrypoint_3, *(s32 *) &param_2, 3, -1);
            FOR_AN3(D_80807458_inantab, 21, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 5, 8);
            FOR_AN3(D_808074AC_inantab, 12, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 5, 8);
            CH(0.0f, 5, 1);
            return 1;

        case 18:
            FOR_AN3(D_808074DC_inantab, 3, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 5, 8);
            CH(0.0f, 5, 1);
            return 1;

        case 26:
            FOR_AN3(D_808074E8_inantab, 19, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 10, 10);
            FOR_AN3(D_808074E8_inantab, 19, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 10, 11);
            CH(0.0f, 5, 1);
            return 1;

        case 19:
            CH(0.0f, 3, 1);
            return 1;

        case 20:
            CH(0.0f, 3, 1);
            return 1;

        case 21:
            CH(0.0f, 3, 1);
            AN3(0.44f, _inantab_entrypoint_3, *(s32 *) &param_2, 4, -1);
            return 1;

        case 81:
            CH(0.0f, 3, 0);
            return 1;

        case 82:
            CH(0.0f, 3, 0);
            return 1;

        case 22:
            FOR_AN3(D_80807534_inantab, 10, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 0x15, 4);
            AN3(0.8f, _inantab_entrypoint_3, *(s32 *) &param_2, 5, -1);
            FOR_AN3(D_8080755C_inantab, 1, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 8, 4);
            FOR_AN3(D_8080755C_inantab, 1, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 8, 4);
            return 1;

        case 23:
            FOR_AN2(D_80807560_inantab, 3, func_800BFCD0, 1, 1);
            FOR_AN2(D_8080756C_inantab, 3, func_800BFCD0, 1, 0);
            FOR_AN2(D_80807560_inantab, 3, func_800BFCD0, 2, 1);
            FOR_AN2(D_8080756C_inantab, 3, func_800BFCD0, 2, 0);
            FOR_AN2(D_80807560_inantab, 3, func_800BFCD0, 3, 1);
            FOR_AN2(D_8080756C_inantab, 3, func_800BFCD0, 3, 0);
            FOR_AN2(D_80807560_inantab, 3, func_800BFCD0, 4, 1);
            FOR_AN2(D_8080756C_inantab, 3, func_800BFCD0, 4, 0);
            FOR_AN2(D_80807560_inantab, 3, func_800BFCD0, 5, 1);
            FOR_AN2(D_8080756C_inantab, 3, func_800BFCD0, 5, 0);
            FOR_AN2(D_80807560_inantab, 3, func_800BFCD0, 6, 1);
            FOR_AN2(D_8080756C_inantab, 3, func_800BFCD0, 6, 0);

            FOR_AN2(D_80807578_inantab, 3, func_800BFCD0, 1, 1);
            FOR_AN2(D_80807584_inantab, 3, func_800BFCD0, 1, 0);
            FOR_AN2(D_80807578_inantab, 3, func_800BFCD0, 2, 1);
            FOR_AN2(D_80807584_inantab, 3, func_800BFCD0, 2, 0);
            FOR_AN2(D_80807578_inantab, 3, func_800BFCD0, 3, 1);
            FOR_AN2(D_80807584_inantab, 3, func_800BFCD0, 3, 0);
            FOR_AN2(D_80807578_inantab, 3, func_800BFCD0, 4, 1);
            FOR_AN2(D_80807584_inantab, 3, func_800BFCD0, 4, 0);
            FOR_AN2(D_80807578_inantab, 3, func_800BFCD0, 5, 1);
            FOR_AN2(D_80807584_inantab, 3, func_800BFCD0, 5, 0);
            FOR_AN2(D_80807578_inantab, 3, func_800BFCD0, 6, 1);
            FOR_AN2(D_80807584_inantab, 3, func_800BFCD0, 6, 0);

            FOR_AN3(D_80807560_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x95AFFF00, 0);
            FOR_AN3(D_8080756C_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807578_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x7CCBFF00, 0);
            FOR_AN3(D_80807584_inantab, 3, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807560_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0x95AFFF00, 0);
            FOR_AN3(D_8080756C_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807578_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0x95AFFF00, 0);
            FOR_AN3(D_80807584_inantab, 3, _indrv_lights_entrypoint_0, 0x30000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807560_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x95AFFF00, 0);
            FOR_AN3(D_8080756C_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807578_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x95AFFF00, 0);
            FOR_AN3(D_80807584_inantab, 3, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807560_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x95AFFF00, 0);
            FOR_AN3(D_8080756C_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807578_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x95AFFF00, 0);
            FOR_AN3(D_80807584_inantab, 3, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19);

            FOR_AN3(D_80807560_inantab, 3, _indrv_lights_entrypoint_0, 0x60000, 0x95AFFF00, 0);
            FOR_AN3(D_8080756C_inantab, 3, _indrv_lights_entrypoint_0, 0x60000, 0x6D87FF00, 0x19);
            FOR_AN3(D_80807578_inantab, 3, _indrv_lights_entrypoint_0, 0x60000, 0x95AFFF00, 0);
            FOR_AN3(D_80807584_inantab, 3, _indrv_lights_entrypoint_0, 0x60000, 0x6D87FF00, 0x19);

            FOR_AN3(D_808075B8_inantab, 2, _indrv_audio_entrypoint_0, *(s32 *) &param_2, 1, -2);
            return 1;

        case 24:
            FOR_AN3(D_808075C0_inantab, 3, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 9, 4);
            return 1;

        case 27:
            FOR_AN3(D_808075CC_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 11, 4);
            return 1;

        case 40:
            AN3(0.01f, _inantab_entrypoint_3, *(s32 *) &param_2, 7, -1);
            return 1;

        case 41:
            FOR_AN3(D_808075F0_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 16, 4);
            return 1;

        case 42:
            AN3(0.01f, _inantab_entrypoint_3, *(s32 *) &param_2, 3, -1);
            return 1;

        case 58:
            AN3(0.01f, _inantab_entrypoint_3, *(s32 *) &param_2, 8, -1);
            return 1;

        case 59:
            AN3(0.01f, _inantab_entrypoint_3, *(s32 *) &param_2, 9, -1);
            return 1;

        case 60:
            AN3(0.01f, _inantab_entrypoint_3, *(s32 *) &param_2, 10, -1);
            return 1;

        case 61:
            AN3(0.01f, _inantab_entrypoint_3, *(s32 *) &param_2, 11, -1);
            return 1;

        case 62:
            AN3(0.01f, _inantab_entrypoint_3, *(s32 *) &param_2, 12, -1);
            return 1;

        case 68:
            AN3(0.01f, _inantab_entrypoint_3, *(s32 *) &param_2, 13, -1);
            return 1;

        case 69:
            FOR_AN3(D_80807614_inantab, 1, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 17, 4);
            return 1;

        case 70:
            FOR_AN3(D_80807618_inantab, 1, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 18, 4);
            return 1;

        case 28:
            FOR_AN3(D_8080761C_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 12, 4);
            return 1;

        case 88:
            FOR_AN3(D_80807640_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 22, 4);
            return 1;

        case 94:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 2);
            return 1;

        case 95:
            CH(0.0f, 4, 1);
            CH(0.0f, 3, 1);
            return 1;

        case 31:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 1);
            AN3(0.330000013f, _inantab_entrypoint_3, *(s32 *) &param_2, 3, -1);
            AN3(0.66900003f, _inantab_entrypoint_3, *(s32 *) &param_2, 3, -1);
            return 1;

        case 32:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 1);
            return 1;

        case 33:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 1);
            return 1;

        case 34:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 1);
            CH(0.03f, 3, 0);
            CH(0.426f, 4, 1);
            CH(0.934000015f, 3, 1);
            CH(0.934000015f, 4, 0);
            return 1;

        case 35:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 1);
            return 1;

        case 36:
            CH(0.01f, 4, 0);
            CH(0.01f, 3, 1);
            FOR_AN3(D_80807664_inantab, 8, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 14, 4);
            FOR_AN3(D_80807664_inantab, 8, _indrv_fx_entrypoint_0, *(s32 *) &param_2, 14, 5);
            return 1;

        default:
            return 0;

        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 57:
            return 1;
    }

#undef FOR_AN3
}

// Registers animation-timed events (lights, fx, audio, chanim) for a cue set.
s32 func_808057BC_inantab(s32 cue_set, s16 *param_1, ActorMarker *character)
{
    extern void _indrv_fx_entrypoint_0(ActorMarker *, s32, s32);
    extern void _indrv_lights_entrypoint_0(s32, s32, s32);
    extern void _indrv_audio_entrypoint_0(ActorMarker *, s32, s32);
    extern void _inantab_entrypoint_1(ActorMarker *, s32, s32, s32);
    extern f32 D_80807684_inantab[];
    extern f32 D_808076D8_inantab[];
    extern f32 D_8080771C_inantab[];
    extern f32 D_80807740_inantab[];
    extern f32 D_80807764_inantab[];
    extern f32 D_80807768_inantab[];
    extern f32 D_8080776C_inantab[];
    extern f32 D_80807770_inantab[];
    extern f32 D_8080777C_inantab[];

#define FOR_AN3(first, count, cb, a, b, c)                                                         \
    {                                                                                              \
        s32 local_0;                                                                               \
        for (local_0 = 0; local_0 < count; local_0++) {                                            \
            _anseq_entrypoint_3(param_1, first[local_0], cb, a, b, c);                             \
        }                                                                                          \
    }

    switch (cue_set) {
        case 0x26:
            _chanim_entrypoint_4(param_1, 0.01f, character, 4, 0);
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 1);

            FOR_AN3(D_80807684_inantab, 21, _indrv_fx_entrypoint_0, *(s32 *) &character, 0xE, 4);

            FOR_AN3(D_80807684_inantab, 21, _indrv_fx_entrypoint_0, *(s32 *) &character, 0xE, 5);

            FOR_AN3(D_808076D8_inantab, 17, _indrv_fx_entrypoint_0, *(s32 *) &character, 0xE, 4);

            FOR_AN3(D_808076D8_inantab, 17, _indrv_fx_entrypoint_0, *(s32 *) &character, 0xE, 5);
            break;

        case 0x37:
            _chanim_entrypoint_4(param_1, 0.01f, character, 4, 0);
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 1);
            _chanim_entrypoint_4(param_1, 0.03f, character, 3, 0);
            _chanim_entrypoint_4(param_1, 0.426f, character, 4, 1);
            _chanim_entrypoint_4(param_1, 0.934f, character, 3, 1);
            _chanim_entrypoint_4(param_1, 0.934f, character, 4, 0);
            break;

        case 0x25:
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 0);
            _chanim_entrypoint_4(param_1, 0.0348f, character, 3, 1);
            _chanim_entrypoint_4(param_1, 0.418f, character, 3, 0);
            break;

        case 0x67:
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 0);
            _chanim_entrypoint_4(param_1, 0.0312f, character, 3, 1);
            break;

        case 0x27:
            FOR_AN3(D_8080771C_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &character, 0xF, 4);

            _anseq_entrypoint_3(param_1, 0.1f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.15f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.2f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.25f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.3f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.35f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.4f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.45f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.5f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.55f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.6f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.65f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.7f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.75f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.8f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.85f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.9f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.95f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            _anseq_entrypoint_3(param_1, 0.99f, _indrv_lights_entrypoint_0, 0x70006,
                                *(s32 *) &character, 4);
            break;

        case 0x3F:
            _chanim_entrypoint_4(param_1, 0.01f, character, 2, 3);
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 1);
            _chanim_entrypoint_4(param_1, 0.01f, character, 4, 1);
            break;

        case 0x40:
            _chanim_entrypoint_4(param_1, 0.01f, character, 2, 1);
            break;

        case 0x41:
            _chanim_entrypoint_4(param_1, 0.01f, character, 4, 2);
            break;

        case 0x42:
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 2);
            break;

        case 0x43:
            _chanim_entrypoint_4(param_1, 0.01f, character, 2, 2);
            break;

        case 0x47:
            _anseq_entrypoint_4(param_1, 0.0f, _inantab_entrypoint_1, *(s32 *) &character, 0, 0x100,
                                0x200);
            _anseq_entrypoint_4(param_1, 0.5f, _inantab_entrypoint_1, *(s32 *) &character, 0, 0x100,
                                0x200);
            _chanim_entrypoint_4(param_1, 0.0f, character, 1, 0);
            _chanim_entrypoint_4(param_1, 0.5f, character, 1, 1);
            _chanim_entrypoint_5(param_1, -1.0f, character, 2, 4);
            break;

        case 0x48:
            FOR_AN3(D_80807740_inantab, 9, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x13, -1);
            break;

        case 0x49:
            FOR_AN3(D_80807764_inantab, 1, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x14, -1);

            FOR_AN3(D_80807768_inantab, 1, _indrv_lights_entrypoint_0, 0x30000, -0x100, 0);

            FOR_AN3(D_8080776C_inantab, 1, _indrv_lights_entrypoint_0, 0x30000, 0, 0x4C);
            break;

        case 0x4C:
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 0);
            break;

        case 0x4D:
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 0);
            break;

        case 0x4E:
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 0);
            break;

        case 0x4F:
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 0);
            break;

        case 0x50:
            _chanim_entrypoint_4(param_1, 0.01f, character, 3, 1);

            FOR_AN3(D_80807770_inantab, 3, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x18, 4);
            break;

        case 0x54:
            _chanim_entrypoint_4(param_1, 0.0f, character, 3, 0);
            _chanim_entrypoint_4(param_1, 0.0f, character, 5, 0);
            break;

        case 0x55:
            _chanim_entrypoint_4(param_1, 0.0f, character, 3, 1);
            _chanim_entrypoint_4(param_1, 0.0f, character, 5, 0);
            break;

        case 0x61:
            _chanim_entrypoint_4(param_1, 0.0f, character, 3, 0);
            _chanim_entrypoint_4(param_1, 0.0f, character, 5, 1);
            break;

        case 0x68:
            _anseq_entrypoint_3(param_1, 0.1f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1A, 4);
            _anseq_entrypoint_3(param_1, 0.2f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1B, 5);
            _anseq_entrypoint_3(param_1, 0.3f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1C, 6);
            _anseq_entrypoint_3(param_1, 0.4f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1D, 7);
            _anseq_entrypoint_3(param_1, 0.5f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1E, 8);
            _anseq_entrypoint_3(param_1, 0.15f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1A, 6);
            _anseq_entrypoint_3(param_1, 0.25f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1B, 9);
            _anseq_entrypoint_3(param_1, 0.35f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1C,
                                0xA);
            _anseq_entrypoint_3(param_1, 0.6f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1D,
                                0xB);
            _anseq_entrypoint_3(param_1, 0.7f, _indrv_fx_entrypoint_0, *(s32 *) &character, 0x1E,
                                0xC);

            FOR_AN3(D_8080777C_inantab, 1, _indrv_audio_entrypoint_0, *(s32 *) &character, 0xB5, -2);
            break;
        default:
            return 0;
    }

    return 1;
}

// Tries the other cue table first, then falls back to this one.
void func_808064DC_inantab(s32 item_id, s16 *anim_seq, ActorMarker *character)
{
    if (!func_80800020_inantab(item_id, anim_seq, character)) {
        func_808057BC_inantab(item_id, anim_seq, character);
    }
}

void inantab_entrypoint_1(ActorMarker *actor_ref, s32 unk_0, s32 min_value, s32 max_value)
{
    Actor *actor;
    actor = actorList_getFromMarker(actor_ref);
    if (unk_0 == 0) {
        func_80101CDC(actor, rand_fBounded(min_value * (1.0f / 256.0f), max_value * (1.0f / 256.0f)));
    }
}

void inantab_entrypoint_2(ActorMarker *arg0,s32 arg1)
{
    event_sendToActorByMarker(arg0,EVENT_5A_FOOTSTEP,arg1);
}

void inantab_entrypoint_3(s32 param_0, s32 preset, s32 param_2)
{
    s32 camera_id;
    s32 shake;

    camera_id = D_80806E30_inantab[preset].unk15;
    if (D_80806E30_inantab[preset].unk10 != 0) {
        func_800E1664(D_80806E30_inantab[preset].unk15, D_80806E30_inantab[preset].unk0,
                      D_80806E30_inantab[preset].unk8, 0, D_80806E30_inantab[preset].unk10,
                      D_80806E30_inantab[preset].unk14);
        return;
    }
    shake = func_800E1540(camera_id);
    if (D_80806E30_inantab[preset].unk0 != -1.0f) {
        func_800E13F0(shake, D_80806E30_inantab[preset].unk0);
    }
    if (D_80806E30_inantab[preset].unk4 != -1.0f) {
        func_800E1410(shake, D_80806E30_inantab[preset].unk4,
                      D_80806E30_inantab[preset].unk8);
    }
    if (D_80806E30_inantab[preset].unkC != -1.0f) {
        func_800E144C(shake, D_80806E30_inantab[preset].unkC);
    }
}

void inantab_entrypoint_4(s32 char_id, ActorMarker *character, s16 *anim_seq, s16 anim_id)
{
    s16 cue_set;
    AntabCue *entry;

    entry = D_80806D5C_inantab[char_id];
    cue_set = entry->cue_set;

    if (cue_set != 0) {
    loop_1:
        if (anim_id == entry->anim_id) {
            func_808064DC_inantab(cue_set, anim_seq, character);
            return;
        }
        cue_set = entry[1].cue_set;
        entry++;
        if (cue_set == 0) {
        } else {
            goto loop_1;
        }
    }
}
