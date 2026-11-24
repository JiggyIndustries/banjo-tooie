#include "ch/nutsnbolts.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 velocity[3];
} NutsNBoltsData;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s16 unkC;
} NutsNBoltsRoute;

typedef struct {
    /* 0x00 */ SuBaddieFx fx;
    /* 0x08 */ NutsNBoltsRoute route;
    /* 0x16 */ u8 unk16;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} NutsNBoltsMem;

#define NUTSNBOLTS_DATA(a) ((NutsNBoltsData*)(a)->actorData)

void func_8080092C_chnutsnbolts(Actor* arg0, s32 state);
s32 func_80800A88_chnutsnbolts(Actor* arg0, s32 arg1, s32 state);
void func_80800B80_chnutsnbolts(Actor* arg0);
void func_80800BD4_chnutsnbolts(Actor* arg0);
void func_80800C04_chnutsnbolts(Actor* arg0);

void func_80800080_chnutsnbolts(Actor* arg0);
void func_808008FC_chnutsnbolts(Actor* arg0);
void func_80800024_chnutsnbolts(Actor* arg0);
s32 func_808005D0_chnutsnbolts(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800CC0_chnutsnbolts[4] = {0x13045A, 0xD0140, 0x1590016, 0x36B00000};
u8 D_80800CD0_chnutsnbolts[96] = {
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0,  0x3F, 0xCC, 0xCC, 0xCD, 0x2, 0xE3, 0x0, 0x4C,
    0x3F, 0xCC, 0xCC, 0xCD, 0x2, 0xE3, 0x0, 0x4C, 0x3F, 0xCC, 0xCC, 0xCD, 0x2, 0xE3, 0x0, 0x2,
    0x3F, 0x28, 0xF5, 0xC3, 0x2, 0xE4, 0x0, 0x1,  0x3F, 0x28, 0xF5, 0xC3, 0x2, 0xE4, 0x0, 0x1,
    0x40, 0x0,  0x0,  0x0,  0x2, 0xE3, 0x0, 0x92, 0x3F, 0x8F, 0x5C, 0x29, 0x2, 0xE5, 0x0, 0x1,
    0x3F, 0x8F, 0x5C, 0x29, 0x2, 0xE5, 0x0, 0x1,  0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0,
    0x3F, 0x28, 0xF5, 0xC3, 0x2, 0xE4, 0x4, 0x1,  0x3F, 0xCC, 0xCC, 0xCD, 0x2, 0xE3, 0x0, 0x4C};
u32 D_80800D30_chnutsnbolts[24] = {
    0x0,        0x0,       0x3FCCCCCD, 0x2E9004C, 0x3FCCCCCD, 0x2E9004C, 0x3FCCCCCD, 0x2E90002,
    0x3F28F5C3, 0x2EA0001, 0x3F28F5C3, 0x2EA0001, 0x40000000, 0x2E90092, 0x3F8F5C29, 0x2EB0001,
    0x3FAF5C29, 0x2EB0001, 0x0,        0x0,       0x3F28F5C3, 0x2EA0401, 0x3FCCCCCD, 0x2E9004C};
u32 D_80800D90_chnutsnbolts[24] = {
    0x0,        0x0,       0x3FCCCCCD, 0x2E6004C, 0x3FCCCCCD, 0x2E6004C, 0x3FCCCCCD, 0x2E60002,
    0x3F28F5C3, 0x2E70001, 0x3F28F5C3, 0x2E70001, 0x40000000, 0x2E60092, 0x3F8F5C29, 0x2E80001,
    0x3F8F5C29, 0x2E80001, 0x0,        0x0,       0x3F28F5C3, 0x2E70401, 0x3FCCCCCD, 0x2E6004C};
u8 D_80800DF0_chnutsnbolts[20] = {0x0, 0x2, 0x0, 0x0, 0x0, 0xA, 0x0, 0x0, 0x0, 0x8,
                                  0x0, 0x0, 0x0, 0x9, 0x0, 0x0, 0x0, 0xB, 0x0, 0x0};
s32 D_80800E04_chnutsnbolts[3] = {1, 0x3FE66666, 0x120000};
s32 D_80800E10_chnutsnbolts[6] = {3, 0x3FC00000, 0x120000, 1, 0x40000000, 0x120000};
int D_80800E28_chnutsnbolts[18] = {0x19D043E,
                                   0x7EA0002,
                                   (u32) &D_80800CD0_chnutsnbolts,
                                   (u32) func_80800080_chnutsnbolts,
                                   (u32) func_80105834,
                                   (u32) func_80101870,
                                   0x9C40000,
                                   0x3F800000,
                                   0x0,
                                   0x3850261,
                                   (u32) func_808008FC_chnutsnbolts,
                                   (u32) func_80108ED0,
                                   0x200000,
                                   (u32) func_80800024_chnutsnbolts,
                                   (u32) func_80107C2C,
                                   -0x7FDDABE3,
                                   (u32) func_808005D0_chnutsnbolts,
                                   (u32) &D_80800DF0_chnutsnbolts};
int D_80800E70_chnutsnbolts[18] = {0x19D043F,
                                   0x7EB0002,
                                   (u32) &D_80800D30_chnutsnbolts,
                                   (u32) func_80800080_chnutsnbolts,
                                   (u32) func_80105834,
                                   (u32) func_80101870,
                                   0x9C40000,
                                   0x3F4CCCCD,
                                   0x0,
                                   0x3850261,
                                   (u32) func_808008FC_chnutsnbolts,
                                   (u32) func_80108ED0,
                                   0x200000,
                                   (u32) func_80800024_chnutsnbolts,
                                   (u32) func_80107C2C,
                                   -0x7FDDABE3,
                                   (u32) func_808005D0_chnutsnbolts,
                                   (u32) &D_80800DF0_chnutsnbolts};
int D_80800EB8_chnutsnbolts[18] = {0x19D0440,
                                   0x7EC0002,
                                   (u32) &D_80800D90_chnutsnbolts,
                                   (u32) func_80800080_chnutsnbolts,
                                   (u32) func_80105834,
                                   (u32) func_80101870,
                                   0x9C40000,
                                   0x3F99999A,
                                   0x0,
                                   0x3850261,
                                   (u32) func_808008FC_chnutsnbolts,
                                   (u32) func_80108ED0,
                                   0x200000,
                                   (u32) func_80800024_chnutsnbolts,
                                   (u32) func_80107C2C,
                                   -0x7FDDABE3,
                                   (u32) func_808005D0_chnutsnbolts,
                                   (u32) &D_80800DF0_chnutsnbolts};
s32 D_80800F00_chnutsnbolts[5] = {0x1305C1, 0xD00B3, 0xCC0001, 0x5DC1388, 0};
s32 D_80800F14_chnutsnbolts[6] = {0, 0x3DCCCCCD, 0x3F000000, 0x3F800000, 0x3F800000, 0x3DCCCCCD};
u32 D_80800F2C_chnutsnbolts[4] = {0x1304B2, 0xD00D9, 0xF30016, 0x36B00000};
u32 D_80800F3C_chnutsnbolts[3] = {0x3F19999A, 0x3F666666, 0xBF800000};
u32 D_80800F48_chnutsnbolts[4] = {0x1304B2, 0xD00C0, 0xD90016, 0x36B00000};
u32 D_80800F58_chnutsnbolts[6] = {0x3E4CCCCD, 0x3F000000, 0xBF800000, 0, 0, 0};

ActorData* chnutsnbolts_entrypoint_0()
{
    return &D_80800E28_chnutsnbolts;
}
ActorData* chnutsnbolts_entrypoint_1()
{
    return &D_80800E70_chnutsnbolts;
}
ActorData* chnutsnbolts_entrypoint_2()
{
    return &D_80800EB8_chnutsnbolts;
}
void func_80800024_chnutsnbolts(Actor* arg0)
{
    NutsNBoltsMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, &mem->route, arg0->position);
    func_8080092C_chnutsnbolts(arg0, 2);
    mem->unk1C = 0.0f;
    NUTSNBOLTS_DATA(arg0)->unkC = 0.0f;
}

void func_80800080_chnutsnbolts(Actor* arg0)
{
    NutsNBoltsMem* mem;
    s32 timer;
    s32 flags;
    f32 normal[3];
    f32 joy;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk78_2) {
        return;
    }
    func_8010D254(NUTSNBOLTS_DATA(arg0)->target);
    if (!func_801072A8(arg0) || func_801072E4(arg0)) {
        func_8010D690(arg0);
    }
    timer = timer_reachedZero_dupe(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            NUTSNBOLTS_DATA(arg0)->velocity[1] -= time_getDelta() * 1000.0f;
            flags = func_8010B990(arg0, 0x400027);
            if (!func_800BFA1C(arg0->position)) {
                actor_mark_delete(arg0);
                return;
            }
            if (flags & 0x20) {
                func_8010AA54(normal);
                func_800EFDE8(NUTSNBOLTS_DATA(arg0)->velocity, NUTSNBOLTS_DATA(arg0)->velocity, normal);
                NUTSNBOLTS_DATA(arg0)->velocity[0] *= 0.8f;
                NUTSNBOLTS_DATA(arg0)->velocity[1] *= 0.4f;
                NUTSNBOLTS_DATA(arg0)->velocity[2] *= 0.8f;
                if (ml_vec2f_magnitude(NUTSNBOLTS_DATA(arg0)->velocity) < 50.0f) {
                    func_8010B990(arg0, 0x1000);
                    func_8080092C_chnutsnbolts(arg0, 3);
                } else if (timer) {
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800F00_chnutsnbolts);
                    arg0->unk58 = 0.6f;
                }
            }
            break;
        case 2:
            func_80800A88_chnutsnbolts(arg0, 0, 3);
            break;
        case 3:
            func_80800B80_chnutsnbolts(arg0);
            if (func_80101DDC(arg0)) {
                func_8080092C_chnutsnbolts(arg0, 4);
            }
            break;
        case 4:
            if (arg0->unk64_29) {
                joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                NUTSNBOLTS_DATA(arg0)->unkC = mem->unk1C;
                func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
                func_8010C3A8(arg0, 0x205025, func_800F3780(func_80101F24(arg0), D_80800F14_chnutsnbolts, 3) * joy);
            } else {
                if (mem->unk16 == 0) {
                    if (_subaddierouteDll_entrypoint_4(arg0)) {
                        arg0->unk54 = func_80102D78(arg0, NUTSNBOLTS_DATA(arg0)->target);
                        _subaddierouteDll_entrypoint_7(arg0, &mem->route, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                        mem->route.unkC = mem->route.unk6;
                    }
                    _subaddierouteDll_entrypoint_5(arg0, &mem->route, mem->route.unkC, 0.15f, 8.0f, 200.0f);
                } else {
                    arg0->unk54 = func_80102D78(arg0, NUTSNBOLTS_DATA(arg0)->target);
                    func_80102BF8(arg0, 0.15f, 8.0f, 200.0f);
                }
                NUTSNBOLTS_DATA(arg0)->unkC = func_800F15F8(NUTSNBOLTS_DATA(arg0)->unkC, mem->unk1C, time_getDelta() * 400.0f);
                func_8010C3A8(arg0, 0x305425, func_800F3780(func_80101F24(arg0), D_80800F14_chnutsnbolts, 3));
                if (mem->unk16 == 0) {
                    if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                        && (!func_8010C9B0(arg0->position, 1500) || !func_8010C500(arg0))) {
                        func_8080092C_chnutsnbolts(arg0, 6);
                    }
                } else if (!func_800F6478(character_getActiveIndex())) {
                    func_8080092C_chnutsnbolts(arg0, 5);
                }
            }
            func_80800BD4_chnutsnbolts(arg0);
            break;
        case 5:
            func_80800BD4_chnutsnbolts(arg0);
            if (func_800F6478(character_getActiveIndex()) && !func_80800A88_chnutsnbolts(arg0, 1, 4)) {
                func_8080092C_chnutsnbolts(arg0, 6);
            }
            break;
        case 6:
            func_80800C04_chnutsnbolts(arg0);
            if (func_80101DDC(arg0)) {
                func_8080092C_chnutsnbolts(arg0, 2);
                arg0->unk58 = rand_fBounded(1.5f, 2.0f);
            }
            break;
        case 7:
            if (mem->unk16 == 0) {
                _subaddiefx_entrypoint_0(arg0, 4, &mem->fx);
            }
            if (timer_reachedZero(&mem->unk18)) {
                _subaddiefx_entrypoint_1(arg0, &mem->fx);
                if (!func_80800A88_chnutsnbolts(arg0, 1, 4)) {
                    func_8080092C_chnutsnbolts(arg0, 6);
                }
            }
            break;
        case 8:
            if (mem->unk16 == 0) {
                _subaddiefx_entrypoint_0(arg0, 4, &mem->fx);
            }
            break;
    }
}

s32 func_808005D0_chnutsnbolts(Actor* arg0, s32 msg, s32 arg2)
{
    NutsNBoltsMem* mem;
    s32 pos[3];
    s32 iter;
    Actor* other;
    s32 spawn;
    s32 propId;
    f32 sp44[3];
    s32 pad[2];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            if (!arg0->unk64_29 && arg0->unk70_10 == 4) {
                func_8080092C_chnutsnbolts(arg0, 5);
            }
            break;
        case 0x3F:
            if (arg0->unk78_2) {
                return FALSE;
            }
            if (arg0->unk70_10 != 7) {
                func_8080092C_chnutsnbolts(arg0, 7);
            }
            break;
        case 0x40:
            func_80103DFC(arg0, (f32*)pos);
            if (mem->unk16 == 0) {
                if (func_8010A430(arg0)) {
                    _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 3, pos[0], pos[1], pos[2], *(s32*)&arg0->rotation[1]);
                }
            } else {
                spawn = TRUE;
                for (propId = 0x43E; propId < 0x441; propId++) {
                    for (other = _subaddiefind_entrypoint_2(propId, &iter); other != NULL; other = _subaddiefind_entrypoint_3(propId, &iter)) {
                        if (other != arg0 && (s32)other->unk70_10 < 8) {
                            spawn = FALSE;
                            goto done;
                        }
                    }
                }
            done:
                if (spawn) {
                    _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 3, pos[0], pos[1], pos[2], *(s32*)&arg0->rotation[1]);
                }
            }
            func_8080092C_chnutsnbolts(arg0, 8);
            break;
        case 2:
            if (!_subaddieDll_entrypoint_3(arg0) && !func_80107070(arg0, 1)) {
                func_8080092C_chnutsnbolts(arg0, 0xA);
                _subaddiefade_entrypoint_3(arg0);
                arg0->unk70_16 = FALSE;
                arg0->unk64_24 = arg0->unk64_31 = arg0->unk70_16 & 1;
            }
            break;
        case 0x8E:
            func_80101038(sp44);
            ml_getdiff_vec3f(NUTSNBOLTS_DATA(arg0)->velocity, sp44, arg0->position);
            ml_vec3f_set_length(NUTSNBOLTS_DATA(arg0)->velocity, rand_fBounded(1800.0f, 2000.0f));
            func_8080092C_chnutsnbolts(arg0, 1);
            _subaddieDll_entrypoint_4(arg0, 1);
            mem->unk16 = TRUE;
            arg0->unk58 = 0.0f;
            break;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;
        case 0x38:
            if (arg0->unk6C_9 == 0x440) {
                func_80101074(D_80800E10_chnutsnbolts);
                return 2;
            }
            func_80101074(D_80800E04_chnutsnbolts);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void func_808008FC_chnutsnbolts(Actor* arg0)
{
    _subaddiefx_entrypoint_1(arg0, actor_getAdditionalMem(arg0, 0));
}

void func_8080092C_chnutsnbolts(Actor* arg0, s32 state)
{
    NutsNBoltsMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            arg0->unk64_24 = FALSE;
            break;
        case 2:
            arg0->unk64_24 = TRUE;
            break;
        case 4:
            mem->unk1C = rand_fBounded(700.0f, 800.0f);
            NUTSNBOLTS_DATA(arg0)->unkC = 0.0f;
            break;
        case 7:
            mem->unk18 = rand_fBounded(3.0f, 4.0f);
            break;
        case 8:
            arg0->unk70_4 = 0;
            arg0->unk70_25 = arg0->unk70_4;
            arg0->unk70_16 = FALSE;
            arg0->unk64_24 = arg0->unk64_31 = arg0->unk70_16 & 1;
            if (!func_80107070(arg0, 2)) {
                actor_disableCollision(arg0);
                _subaddiefade_entrypoint_3(arg0);
            }
            break;
    }
}

s32 func_80800A88_chnutsnbolts(Actor* arg0, s32 arg1, s32 state)
{
    NutsNBoltsMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_29) {
        func_8080092C_chnutsnbolts(arg0, state);
        return TRUE;
    }
    if (0.0f < arg0->unk58) {
        return FALSE;
    }
    if (mem->unk16) {
        func_8080092C_chnutsnbolts(arg0, state);
        return TRUE;
    }
    if (arg1 || (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f))) {
        if (func_8010C9B0(arg0->position, 1500) && func_8010C500(arg0)) {
            func_8080092C_chnutsnbolts(arg0, state);
            return TRUE;
        }
    }
    return FALSE;
}

void func_80800B80_chnutsnbolts(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800CC0_chnutsnbolts, D_80800F3C_chnutsnbolts);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800F2C_chnutsnbolts, 0.2f);
}

void func_80800BD4_chnutsnbolts(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800CC0_chnutsnbolts, 0.65f);
}

void func_80800C04_chnutsnbolts(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800F48_chnutsnbolts, 0.7f);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800CC0_chnutsnbolts, D_80800F58_chnutsnbolts);
}
