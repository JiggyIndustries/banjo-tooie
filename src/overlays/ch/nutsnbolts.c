#include "ch/nutsnbolts.h"
#include "ch/newfreezy.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 velocity[3];
} NutsNBoltsData;

typedef struct {
    /* 0x00 */ SuBaddieFx fx;
    /* 0x08 */ RouteResult route;
    /* 0x14 */ s16 unk14;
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

s16 D_80800CC0_chnutsnbolts[8] = {19, SFX_45A_METALLIC_THUD, 13, 320, 345, 22, 14000, 0};
ActorAnimation D_80800CD0_chnutsnbolts[12] = {
    {0.0f, 0, 0},
    {1.6f, ASSET_2E3_ANIM_NUTS_N_BOLTS_1_REST, 76},
    {1.6f, ASSET_2E3_ANIM_NUTS_N_BOLTS_1_REST, 76},
    {1.6f, ASSET_2E3_ANIM_NUTS_N_BOLTS_1_REST, 2},
    {0.66f, ASSET_2E4_ANIM_NUTS_N_BOLTS_1_WALK, 1},
    {0.66f, ASSET_2E4_ANIM_NUTS_N_BOLTS_1_WALK, 1},
    {2.0f, ASSET_2E3_ANIM_NUTS_N_BOLTS_1_REST, 146},
    {1.12f, ASSET_2E5_ANIM_NUTS_N_BOLTS_1_HIT, 1},
    {1.12f, ASSET_2E5_ANIM_NUTS_N_BOLTS_1_HIT, 1},
    {0.0f, 0, 0},
    {0.66f, ASSET_2E4_ANIM_NUTS_N_BOLTS_1_WALK, 0x401},
    {1.6f, ASSET_2E3_ANIM_NUTS_N_BOLTS_1_REST, 76},
};
ActorAnimation D_80800D30_chnutsnbolts[12] = {
    {0.0f, 0, 0},
    {1.6f, ASSET_2E9_ANIM_NUTS_N_BOLTS_2_REST, 76},
    {1.6f, ASSET_2E9_ANIM_NUTS_N_BOLTS_2_REST, 76},
    {1.6f, ASSET_2E9_ANIM_NUTS_N_BOLTS_2_REST, 2},
    {0.66f, ASSET_2EA_ANIM_NUTS_N_BOLTS_2_WALK, 1},
    {0.66f, ASSET_2EA_ANIM_NUTS_N_BOLTS_2_WALK, 1},
    {2.0f, ASSET_2E9_ANIM_NUTS_N_BOLTS_2_REST, 146},
    {1.12f, ASSET_2EB_ANIM_NUTS_N_BOLTS_2_HIT, 1},
    {1.37f, ASSET_2EB_ANIM_NUTS_N_BOLTS_2_HIT, 1},
    {0.0f, 0, 0},
    {0.66f, ASSET_2EA_ANIM_NUTS_N_BOLTS_2_WALK, 0x401},
    {1.6f, ASSET_2E9_ANIM_NUTS_N_BOLTS_2_REST, 76},
};
ActorAnimation D_80800D90_chnutsnbolts[12] = {
    {0.0f, 0, 0},
    {1.6f, ASSET_2E6_ANIM_NUTS_N_BOLTS_3_REST, 76},
    {1.6f, ASSET_2E6_ANIM_NUTS_N_BOLTS_3_REST, 76},
    {1.6f, ASSET_2E6_ANIM_NUTS_N_BOLTS_3_REST, 2},
    {0.66f, ASSET_2E7_ANIM_NUTS_N_BOLTS_3_WALK, 1},
    {0.66f, ASSET_2E7_ANIM_NUTS_N_BOLTS_3_WALK, 1},
    {2.0f, ASSET_2E6_ANIM_NUTS_N_BOLTS_3_REST, 146},
    {1.12f, ASSET_2E8_ANIM_NUTS_N_BOLTS_3_HIT, 1},
    {1.12f, ASSET_2E8_ANIM_NUTS_N_BOLTS_3_HIT, 1},
    {0.0f, 0, 0},
    {0.66f, ASSET_2E7_ANIM_NUTS_N_BOLTS_3_WALK, 0x401},
    {1.6f, ASSET_2E6_ANIM_NUTS_N_BOLTS_3_REST, 76},
};
Unk80107388Entry D_80800DF0_chnutsnbolts[5] = {{2, 0}, {10, 0}, {8, 0}, {9, 0}, {11, 0}};
FreezyConfig D_80800E04_chnutsnbolts[1] = {{1, 1.8f, 0, 18}};
FreezyConfig D_80800E10_chnutsnbolts[2] = {
    {3, 1.5f, 0, 18},
    {1, 2.0f, 0, 18},
};
ActorData D_80800E28_chnutsnbolts = {
    MARKER_19D_NUTS_N_BOLTS, PROP_43E_NUTS_N_BOLTS_1, ASSET_7EA_MODEL_NUTS_N_BOLTS_1, 2, D_80800CD0_chnutsnbolts, func_80800080_chnutsnbolts, func_80105834,
    actor_draw, 0x9C4, 0, 1.0f, 0, 0, {{901, 609}}, func_808008FC_chnutsnbolts, func_80108ED0,
    32, 0, func_80800024_chnutsnbolts, actor_new, {{-32734, 21533}}, func_808005D0_chnutsnbolts,
    D_80800DF0_chnutsnbolts
};
ActorData D_80800E70_chnutsnbolts = {
    MARKER_19D_NUTS_N_BOLTS, PROP_43F_NUTS_N_BOLTS_2, ASSET_7EB_MODEL_NUTS_N_BOLTS_2, 2, D_80800D30_chnutsnbolts, func_80800080_chnutsnbolts, func_80105834,
    actor_draw, 0x9C4, 0, 0.8f, 0, 0, {{901, 609}}, func_808008FC_chnutsnbolts, func_80108ED0,
    32, 0, func_80800024_chnutsnbolts, actor_new, {{-32734, 21533}}, func_808005D0_chnutsnbolts,
    D_80800DF0_chnutsnbolts
};
ActorData D_80800EB8_chnutsnbolts = {
    MARKER_19D_NUTS_N_BOLTS, PROP_440_NUTS_N_BOLTS_3, ASSET_7EC_MODEL_NUTS_N_BOLTS_3, 2, D_80800D90_chnutsnbolts, func_80800080_chnutsnbolts, func_80105834,
    actor_draw, 0x9C4, 0, 1.2f, 0, 0, {{901, 609}}, func_808008FC_chnutsnbolts, func_80108ED0,
    32, 0, func_80800024_chnutsnbolts, actor_new, {{-32734, 21533}}, func_808005D0_chnutsnbolts,
    D_80800DF0_chnutsnbolts
};
s16 D_80800F00_chnutsnbolts[10] = {19, SFX_5C1_METAL_CLANK_1, 13, 179, 204, 1, 1500, 5000, 0, 0};
Vec2f D_80800F14_chnutsnbolts[3] = {{0.0f, 0.1f}, {0.5f, 1.0f}, {1.0f, 0.1f}};
s16 D_80800F2C_chnutsnbolts[8] = {19, SFX_4B2_UNKNOWN, 13, 217, 243, 22, 14000, 0};
f32 D_80800F3C_chnutsnbolts[3] = {0.6f, 0.9f, -1.0f};
s16 D_80800F48_chnutsnbolts[8] = {19, SFX_4B2_UNKNOWN, 13, 192, 217, 22, 14000, 0};
f32 D_80800F58_chnutsnbolts[6] = {0.2f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f};

ActorData* chnutsnbolts_entrypoint_0(void)
{
    return &D_80800E28_chnutsnbolts;
}
ActorData* chnutsnbolts_entrypoint_1(void)
{
    return &D_80800E70_chnutsnbolts;
}
ActorData* chnutsnbolts_entrypoint_2(void)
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
                        mem->unk14 = mem->route.flags;
                    }
                    _subaddierouteDll_entrypoint_5(arg0, &mem->route, mem->unk14, 0.15f, 8.0f, 200.0f);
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
        case EVENT_3F_ACTOR_HIT:
            if (arg0->unk78_2) {
                return FALSE;
            }
            if (arg0->unk70_10 != 7) {
                func_8080092C_chnutsnbolts(arg0, 7);
            }
            break;
        case EVENT_40_ACTOR_KILLED:
            func_80103DFC(arg0, (f32*)pos);
            if (mem->unk16 == 0) {
                if (func_8010A430(arg0)) {
                    _chbaddiesetup_entrypoint_5((void (*)()) _chbaddiesetup_entrypoint_10, 3, pos[0], pos[1], pos[2], *(s32*)&arg0->rotation[1]);
                }
            } else {
                spawn = TRUE;
                for (propId = PROP_43E_NUTS_N_BOLTS_1; propId < 0x441; propId++) {
                    for (other = _subaddiefind_entrypoint_2(propId, &iter); other != NULL; other = _subaddiefind_entrypoint_3(propId, &iter)) {
                        if (other != arg0 && (s32)other->unk70_10 < 8) {
                            spawn = FALSE;
                            goto done;
                        }
                    }
                }
            done:
                if (spawn) {
                    _chbaddiesetup_entrypoint_5((void (*)()) _chbaddiesetup_entrypoint_10, 3, pos[0], pos[1], pos[2], *(s32*)&arg0->rotation[1]);
                }
            }
            func_8080092C_chnutsnbolts(arg0, 8);
            break;
        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if (!_subaddieDll_entrypoint_3(arg0) && !func_80107070(arg0, 1)) {
                func_8080092C_chnutsnbolts(arg0, 0xA);
                _subaddiefade_entrypoint_3(arg0);
                arg0->unk70_16 = FALSE;
                arg0->unk64_24 = arg0->unk64_31 = arg0->unk70_16 & 1;
            }
            break;
        case EVENT_8E_THROW_AT_TARGET:
            event_getVec3(sp44);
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
        case EVENT_38_GET_FREEZY_CONFIG:
            if (arg0->unk6C_9 == PROP_440_NUTS_N_BOLTS_3) {
                event_setPointer(D_80800E10_chnutsnbolts);
                return 2;
            }
            event_setPointer(D_80800E04_chnutsnbolts);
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
