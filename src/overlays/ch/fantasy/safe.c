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
    ((flag_getValue(FLAG_389_PHYSICAL_CCL_SUPERSTASH_HIT_1_SWITCH) ? 1 : 0) \
    + (flag_getValue(FLAG_38A_PHYSICAL_CCL_SUPERSTASH_HIT_9_SWITCH) ? 1 : 0) \
    + (flag_getValue(FLAG_38B_PHYSICAL_CCL_SUPERSTASH_HIT_8_SWITCH) ? 1 : 0) \
    + (flag_getValue(FLAG_38C_PHYSICAL_CCL_SUPERSTASH_HIT_4_SWITCH) ? 1 : 0))

void func_808001A0_chfantasysafe(Actor* arg0);
void func_80800000_chfantasysafe(Actor* arg0);
s32 func_80800630_chfantasysafe(Actor* arg0, s32 msg, s32 arg2);

u8 D_80800960_chfantasysafe[56] = {
    0x0, 0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0x3F, 0x80, 0x0,  0x0,  0x0,  0x4A,
    0x0, 0x44, 0x3F, 0x80, 0x0,  0x0,  0x0,  0x4A, 0x0,  0x44, 0x3F, 0x80, 0x0,  0x0,
    0x0, 0x4A, 0x0,  0x44, 0x3F, 0x80, 0x0,  0x0,  0x0,  0x4A, 0x0,  0x44, 0x3F, 0x80,
    0x0, 0x0,  0x0,  0x4A, 0x0,  0x44, 0x3F, 0x80, 0x0,  0x0,  0x0,  0x4A, 0x0,  0x44};
f32 D_80800998_chfantasysafe[5] = {135.0f, 7.2e+02f, 3.2e+02f, 6.4e+02f, 1.2e+02f};
s32 D_808009AC_chfantasysafe[10] = {1, 0x13DB0100, 1537, 0x13DC0200, 512, 0x14570100, 1024, 0x14580100, 0xFFFEDFFF, 0x120B0300};
s32 D_808009D4_chfantasysafe[2] = {0x1304C7, 0};
s32 D_808009DC_chfantasysafe[6] = {0x3880000, 0x3E80069, 15, 256, 0x130521, 0};
u32 D_808009F4_chfantasysafe[2] = {0x130507, 0};
u32 D_808009FC_chfantasysafe[3] = {0x1304A1, 0xA0099, 0};
SafeKeyframe D_80800A08_chfantasysafe[12] = {{0.0f, 0.0f, 0}, {2.0f, 1.0f, 1}, {2.5f, 0.0f, 0}, {3.0f, 0.25f, 2}, {3.5f, 0.0f,
    0}, {4.0f, 0.5f, 4}, {4.5f, 0.0f, 0}, {5.0f, 0.75f, 8}, {5.5f, 0.0f, 0}, {6.25f,
    1.0f, 0}, {7.0f, 0.0f, 0xF}, {1e+02f, 0.0f, 0xF}};
u32 D_80800A98_chfantasysafe[2] = {0x130507, 0};
ActorData D_80800AA0_chfantasysafe = {172, 1047, 0x8DA, 1, D_80800960_chfantasysafe, func_808001A0_chfantasysafe, func_80105834,
    func_801018A4, 0, 0, 0.0f, 0, 0, {{128, 3104}}, NULL, func_80108ED0, 0, 0, func_80800000_chfantasysafe,
    func_80107C2C, {{-32768, 9218}}, func_80800630_chfantasysafe, 0, 0};
ActorData D_80800AE8_chfantasysafe = {344, 1293, 0x930, 1, NULL, func_8010C964, func_80105834, func_80101870, 0x12C, 0,
    0.0f, 0, 0, {{0, 256}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, {{-32768,
    9218}}, NULL, 0, 0};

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
    } else if (flag_getValue(FLAG_38D_PHYSICAL_CCL_SUPERSTASH_OPENED)) {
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

void func_808001A0_chfantasysafe(Actor* arg0)
{
    Unkfunc_800E0960_1* model;
    s32 sound;
    f32 t;

    switch (arg0->unk70_10) {
        case 1:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_808009DC_chfantasysafe, (s32)D_808009AC_chfantasysafe, 5);
            break;

        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                if (SAFE_SWITCHES_HIT() >= 3) {
                    arg0->unk58 = 1.0f;
                    func_80101FDC(arg0, 3);
                    sound = 0x10;
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x13DD, 0, arg0->position, 0);
                } else {
                    func_80101FDC(arg0, 1);
                    sound = 0xE;
                }
                flag_setValueTrue(arg0->unk6C_0 + FLAG_389_PHYSICAL_CCL_SUPERSTASH_HIT_1_SWITCH);
                _subaddieaudioloop_entrypoint_2(arg0);
                func_800FC6B0(sound);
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
                flag_setValueTrue(FLAG_38D_PHYSICAL_CCL_SUPERSTASH_OPENED);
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
                    func_800C3F48(0x66538CA0);
                    func_800C3F48(0x4CB38CA1);
                } else {
                    func_800C3F48(0x66538CA1);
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
    model = (Unkfunc_800E0960_1*)func_8010262C(arg0->unk0, 2);
    if (model) {
        func_800E0AFC(model, 0x2A, 1.0f, 0.0f, 0.0f, arg0->unk54);
        func_800E0AFC(model, 0x2B, 1.0f, 0.0f, 0.0f, arg0->unk50);
    }
}

s32 func_80800630_chfantasysafe(Actor* arg0, s32 msg, s32 arg2)
{
    s32 index;
    s32 flags;

    switch (msg) {
        case 0x49:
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

        case EVENT_1F_ACTOR_ONSCREEN:
            func_801015D0(arg0);
            if (_glcutDll_entrypoint_20()) {
                func_800DF744(1, (arg0->unk79_4 & 1) ? 1 : 0);
                func_800DF744(2, (arg0->unk79_4 & 2) ? 1 : 0);
                func_800DF744(3, (arg0->unk79_4 & 4) ? 1 : 0);
                func_800DF744(4, (arg0->unk79_4 & 8) ? 1 : 0);
                return TRUE;
            }
            func_800DF744(1, flag_getValue(FLAG_389_PHYSICAL_CCL_SUPERSTASH_HIT_1_SWITCH) ? 1 : 0);
            func_800DF744(2, flag_getValue(FLAG_38A_PHYSICAL_CCL_SUPERSTASH_HIT_9_SWITCH) ? 1 : 0);
            func_800DF744(3, flag_getValue(FLAG_38B_PHYSICAL_CCL_SUPERSTASH_HIT_8_SWITCH) ? 1 : 0);
            func_800DF744(4, flag_getValue(FLAG_38C_PHYSICAL_CCL_SUPERSTASH_HIT_4_SWITCH) ? 1 : 0);
            return TRUE;
    }
    return FALSE;
}

ActorData* chfantasysafe_entrypoint_0()
{
    return &D_80800AA0_chfantasysafe;
}
ActorData* chfantasysafe_entrypoint_1()
{
    return &D_80800AE8_chfantasysafe;
}
