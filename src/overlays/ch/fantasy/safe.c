#include "ch/fantasy/safe.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8 pad14[0x8];
    /* 0x1C */ f32 unk1C;
} SafeData;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 unk8;
} SafeKeyframe;

#define SAFE_DATA(a) ((SafeData*)(a)->actorData)

#define SAFE_SWITCHES_HIT() \
    ((flag_getValue(FLAG_389_CCL_SUPERSTASH_SWITCH_1_PRESSED) ? 1 : 0) \
    + (flag_getValue(FLAG_38A_CCL_SUPERSTASH_SWITCH_9_PRESSED) ? 1 : 0) \
    + (flag_getValue(FLAG_38B_CCL_SUPERSTASH_SWITCH_8_PRESSED) ? 1 : 0) \
    + (flag_getValue(FLAG_38C_CCL_SUPERSTASH_SWITCH_4_PRESSED) ? 1 : 0))

void chfantasysafe_update(Actor* arg0);
void func_80800000_chfantasysafe(Actor* arg0);
s32 chfantasysafe_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800960_chfantasysafe[7] = {
    {0.0f, 0, 0},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 68},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 68},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 68},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 68},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 68},
    {1.0f, ASSET_4A_ANIM_UNKNOWN, 68},
};
f32 D_80800998_chfantasysafe[5] = {135.0f, 7.2e+02f, 3.2e+02f, 6.4e+02f, 1.2e+02f};
subaddiedialog_UnkStruct1 D_808009AC_chfantasysafe[5] = {
    {1, ASSET_13DB_DIALOG_SUPERSTASH_FIRST_MEET, 1, 0},
    {0x601, ASSET_13DC_DIALOG_SUPERSTASH_REPEAT, 2, 0},
    {512, ASSET_1457_DIALOG_SUPERSTASH_MEET_AS_BANJO, 1, 0},
    {0x400, ASSET_1458_DIALOG_SUPERSTASH_MEET_AS_KAZOOIE, 1, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
s16 D_808009D4_chfantasysafe[4] = {19, SFX_4C7_HEAVYDOOR_SLAM, 0, 0};
subaddiedialog_UnkStruct2 D_808009DC_chfantasysafe = {FLAG_388_DIALOG_CCL_SUPERSTASH, 0, 1000, ZOOMBOX_SPRITE_69_SUPERSTASH, 0, 15, 0, 0, 1};
s16 D_808009EC_chfantasysafe[4] = {19, SFX_521_PAWNOS_REGISTER_SELL, 0, 0};
s16 D_808009F4_chfantasysafe[4] = {19, SFX_507_UNKNOWN, 0, 0};
s16 D_808009FC_chfantasysafe[6] = {19, SFX_4A1_GRIMLET_SQUEAK, 10, 153, 0, 0};
SafeKeyframe D_80800A08_chfantasysafe[12] = {{0.0f, 0.0f, 0}, {2.0f, 1.0f, 1}, {2.5f, 0.0f, 0}, {3.0f, 0.25f, 2}, {3.5f, 0.0f,
    0}, {4.0f, 0.5f, 4}, {4.5f, 0.0f, 0}, {5.0f, 0.75f, 8}, {5.5f, 0.0f, 0}, {6.25f,
    1.0f, 0}, {7.0f, 0.0f, 0xF}, {1e+02f, 0.0f, 0xF}};
s16 D_80800A98_chfantasysafe[4] = {19, SFX_507_UNKNOWN, 0, 0};
ActorData D_80800AA0_chfantasysafe = {MARKER_0AC_DOOR, PROP_417_SUPERSTASH, ASSET_8DA_MODEL_SUPERSTASH, 1, D_80800960_chfantasysafe, chfantasysafe_update, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{128, 3104}}, NULL, func_80108ED0, 0, 0, func_80800000_chfantasysafe,
    actor_new, {{-32768, 9218}}, chfantasysafe_eventHandler, NULL};
ActorData D_80800AE8_chfantasysafe = {MARKER_158_GENERIC, PROP_50D_SUPERSTASH_UNKNOWN, ASSET_930_MODEL_SUPERSTASH_UNKNOWN, 1, NULL, func_8010C964, func_80105834, actor_draw, 0x12C, 0,
    0.0f, 0, 0, {{0, 256}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32768,
    9218}}, NULL, NULL};

void func_80800000_chfantasysafe(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->position, 4539.4f, -748.6f, 2277.6f);
    if (_glcutDll_entrypoint_20()) {
        SAFE_DATA(arg0)->unk10 = 0;
        arg0->unk79_4 = 0;
        SAFE_DATA(arg0)->unk1C = 0.0f;
        SAFE_DATA(arg0)->unkC = 0.0f;
        arg0->unk50 = 0.0f;
        arg0->unk54 = 0.0f;
        arg0->unk58 = 0.0f;
        arg0->rotation[1] = 228.0f;
        func_80101FDC(arg0, 6);
    } else if (flag_getValue(FLAG_38D_CCL_SUPERSTASH_OPEN)) {
        arg0->rotation[1] = 360.0f;
        arg0->unk50 = 0.0f;
        arg0->unk54 = 110.0f;
        func_80101FDC(arg0, 5);
    } else {
        arg0->unk50 = SAFE_DATA(arg0)->unkC = SAFE_DATA(arg0)->unk1C = D_80800998_chfantasysafe[SAFE_SWITCHES_HIT()];
        arg0->unk54 = 0.0f;
        arg0->rotation[1] = 228.0f;
    }
}

// func_808001A0_chfantasysafe
void chfantasysafe_update(Actor* arg0)
{
    Unkfunc_800E0960_1* model;
    s32 sound;
    f32 t;

    switch (arg0->unk70_10) {
        case 1:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808009DC_chfantasysafe, D_808009AC_chfantasysafe, 5);
            break;

        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                if (SAFE_SWITCHES_HIT() >= 3) {
                    arg0->unk58 = 1.0f;
                    func_80101FDC(arg0, 3);
                    sound = 0x10;
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_13DD_DIALOG_SUPERSTASH_OPEN, 0, arg0->position, 0);
                } else {
                    func_80101FDC(arg0, 1);
                    sound = 0xE;
                }
                flag_setValueTrue(arg0->unk6C_0 + FLAG_389_CCL_SUPERSTASH_SWITCH_1_PRESSED);
                _subaddieaudioloop_entrypoint_2(arg0);
                comusic_playTrack(sound);
                arg0->unk50 = SAFE_DATA(arg0)->unk1C = SAFE_DATA(arg0)->unkC;
            } else {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009F4_chfantasysafe);
                arg0->unk50 = ml_map_f(arg0->unk58, 2.0f, 0.0f, SAFE_DATA(arg0)->unk1C, SAFE_DATA(arg0)->unkC);
            }
            break;

        case 3:
            arg0->unk54 = ml_map_f(arg0->unk58, 1.0f, 0.0f, 0.0f, 110.0f);
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                arg0->unk54 = 110.0f;
                arg0->unk58 = 3.0f;
                func_80101FDC(arg0, 4);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009D4_chfantasysafe);
            }
            break;

        case 4:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80101FDC(arg0, 5);
                flag_setValueTrue(FLAG_38D_CCL_SUPERSTASH_OPEN);
                _subaddieaudioloop_entrypoint_2(arg0);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009D4_chfantasysafe);
            } else {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009FC_chfantasysafe);
            }
            arg0->rotation[1] = ml_map_f(arg0->unk58, 3.0f, 0.0f, 228.0f, 360.0f);
            break;

        case 5:
            func_80103110(arg0, 0);
            break;

        case 6:
            timer_countUp(&arg0->unk58);
            if (D_80800A08_chfantasysafe[SAFE_DATA(arg0)->unk10 + 1].unk0 < arg0->unk58) {
                SAFE_DATA(arg0)->unk10++;
                if (D_80800A08_chfantasysafe[SAFE_DATA(arg0)->unk10].unk4 == 0.0f) {
                    func_800C3F48(0x66538800 + SFX_4A0_METAL_BREAK);
                    func_800C3F48(0x4CB38800 + SFX_4A1_GRIMLET_SQUEAK);
                } else {
                    func_800C3F48(0x66538800 + SFX_4A1_GRIMLET_SQUEAK);
                }
                arg0->unk79_4 = D_80800A08_chfantasysafe[SAFE_DATA(arg0)->unk10].unk8;
            }
            t = func_800F12D4(arg0->unk58,
                D_80800A08_chfantasysafe[SAFE_DATA(arg0)->unk10].unk0,
                D_80800A08_chfantasysafe[SAFE_DATA(arg0)->unk10 + 1].unk0,
                D_80800A08_chfantasysafe[SAFE_DATA(arg0)->unk10].unk4,
                D_80800A08_chfantasysafe[SAFE_DATA(arg0)->unk10 + 1].unk4);
            arg0->rotation[1] = ml_mapNormal_f(t, 228.0f, 360.0f);
            arg0->unk54 = ml_mapNormal_f(t, 0.0f, 110.0f);
            arg0->unk50 = ml_mapNormal_f(t, 0.0f, 360.0f);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800A98_chfantasysafe);
            break;
    }
    model = func_8010262C(arg0->unk0, 2);
    if (model) {
        func_800E0AFC(model, 0x2A, 1.0f, 0.0f, 0.0f, arg0->unk54);
        func_800E0AFC(model, 0x2B, 1.0f, 0.0f, 0.0f, arg0->unk50);
    }
}

// func_80800630_chfantasysafe
s32 chfantasysafe_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    s32 index;
    s32 flags;

    switch (msg) {
        case EVENT_49_MAP_LOADED:
            index = arg2 - 0x51;
            flags = (func_800DB9B0() ? 0x100 : 0) | 0x810;
            if (index < 4 && index >= 0) {
                arg0->unk58 = 2.0f;
                func_80101FDC(arg0, 2);
                arg0->unk6C_0 = index;
                SAFE_DATA(arg0)->unk1C = arg0->unk50 = D_80800998_chfantasysafe[index];
                SAFE_DATA(arg0)->unkC = D_80800998_chfantasysafe[index + 1];
                if (SAFE_SWITCHES_HIT() >= 3) {
                    _capod_entrypoint_13(arg0->unk0, NULL, 0, flags);
                    return TRUE;
                }
                _capod_entrypoint_13(arg0->unk0, NULL, 2, flags);
                return TRUE;
            }
            return FALSE;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            if (_glcutDll_entrypoint_20()) {
                modelRender_setAppendageVisibility(1, (arg0->unk79_4 & 1) ? 1 : 0);
                modelRender_setAppendageVisibility(2, (arg0->unk79_4 & 2) ? 1 : 0);
                modelRender_setAppendageVisibility(3, (arg0->unk79_4 & 4) ? 1 : 0);
                modelRender_setAppendageVisibility(4, (arg0->unk79_4 & 8) ? 1 : 0);
                return TRUE;
            }
            modelRender_setAppendageVisibility(1, flag_getValue(FLAG_389_CCL_SUPERSTASH_SWITCH_1_PRESSED) ? 1 : 0);
            modelRender_setAppendageVisibility(2, flag_getValue(FLAG_38A_CCL_SUPERSTASH_SWITCH_9_PRESSED) ? 1 : 0);
            modelRender_setAppendageVisibility(3, flag_getValue(FLAG_38B_CCL_SUPERSTASH_SWITCH_8_PRESSED) ? 1 : 0);
            modelRender_setAppendageVisibility(4, flag_getValue(FLAG_38C_CCL_SUPERSTASH_SWITCH_4_PRESSED) ? 1 : 0);
            return TRUE;
    }
    return FALSE;
}

ActorData* chfantasysafe_entrypoint_0(void)
{
    return &D_80800AA0_chfantasysafe;
}
ActorData* chfantasysafe_entrypoint_1(void)
{
    return &D_80800AE8_chfantasysafe;
}
