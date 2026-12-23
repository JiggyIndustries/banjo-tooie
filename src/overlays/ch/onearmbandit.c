#include "ch/onearmbandit.h"
#include "ch/newfreezy.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 spin;
} OneArmBanditData;

#define ONEARMBANDIT_DATA(a) ((OneArmBanditData*)(a)->actorData)

void func_80800040_chonearmbandit(Actor* arg0);
void func_80800680_chonearmbandit(Actor* arg0, s32 state);
void func_808006F8_chonearmbandit(Actor* arg0, s32 arg1);
void func_80800740_chonearmbandit(Actor* arg0, f32 arg1);
s32 func_808008E0_chonearmbandit(Actor* arg0, f32 arg1);
void func_80800A14_chonearmbandit(Actor* arg0, f32 arg1);
void func_80800AB8_chonearmbandit(Actor* arg0);
void func_80800D00_chonearmbandit(Actor* arg0);
s32 func_80800E78_chonearmbandit(Actor* arg0);
void func_808010AC_chonearmbandit(Actor* arg0, s32 arg1);
void func_80801114_chonearmbandit(Actor* arg0);
s32 func_80801154_chonearmbandit(Actor* arg0);

void func_8080007C_chonearmbandit(Actor* arg0);
void func_8080063C_chonearmbandit(Actor* arg0, GraphicsBuffers* arg1);
void func_80800018_chonearmbandit(Actor* arg0);
s32 func_80800520_chonearmbandit(Actor* arg0, s32 msg, s32 arg2);
void func_80800EBC_chonearmbandit(Actor* arg0);
void func_80801040_chonearmbandit(Actor* arg0, GraphicsBuffers* arg1);
void func_80800F80_chonearmbandit(Actor* arg0);
s32 func_80801008_chonearmbandit(Actor* arg0, s32 msg, s32 arg2);

s16 D_808011F0_chonearmbandit[6] = {19, SFX_417_HITTING_AN_ENEMY_3, 22, 15000, 0, 0};
Vec2f D_808011FC_chonearmbandit[3] = {{0.0f, 0.0f}, {0.5f, 1.0f}, {1.0f, 0.0f}};
Unk80107388Entry D_80801214_chonearmbandit[5] = {{1, 0}, {8, 0}, {8, 0}, {9, 0}, {10, 0}};
ActorAnimation D_80801228_chonearmbandit[11] = {
    {0.0f, 0, 0},
    {0.8f, ASSET_180_ANIM_ONE_ARM_BANDIT_WALK, 68},
    {0.8f, ASSET_180_ANIM_ONE_ARM_BANDIT_WALK, 1},
    {0.6f, ASSET_182_ANIM_ONE_ARM_BANDIT_RUN, 1},
    {0.8f, ASSET_180_ANIM_ONE_ARM_BANDIT_WALK, 1},
    {0.9f, ASSET_181_ANIM_ONE_ARM_BANDIT_ATTACK, 2},
    {0.8f, ASSET_180_ANIM_ONE_ARM_BANDIT_WALK, 1},
    {1.25f, ASSET_17F_ANIM_ONE_ARM_BANDIT_HIT, 2},
    {0.8f, ASSET_180_ANIM_ONE_ARM_BANDIT_WALK, 68},
    {1.25f, 0, 2},
    {0.8f, ASSET_180_ANIM_ONE_ARM_BANDIT_WALK, 68},
};
FreezyConfig D_80801280_chonearmbandit[5] = {
    {3, 4.0f, 0, -3},
    {42, 3.0f, 0, -3},
    {18, 2.0f, 0, -1},
    {67, 1.5f, 2, 66},
    {66, 1.75f, 2, 67},
};
ActorData D_808012BC_chonearmbandit = {
    MARKER_196_ONE_ARM_BANDIT, PROP_144_ONE_ARM_BANDIT, ASSET_6C9_MODEL_WW_ONE_ARM_BANDIT, 1, D_80801228_chonearmbandit, func_8080007C_chonearmbandit, func_80105834,
    func_8080063C_chonearmbandit, 0x9C4, 0, 2.0f, 0, 0, {{17157, 609}}, NULL, func_80108ED0, 0, 12,
    func_80800018_chonearmbandit, actor_new, {{-32718, 20509}}, func_80800520_chonearmbandit,
    D_80801214_chonearmbandit
};
ActorData D_80801304_chonearmbandit = {MARKER_2EE_ONE_ARM_BANDIT_PROJECTILE, PROP_35B_ONE_ARM_BANDIT_PROJECTILE, ASSET_6CA_MODEL_WW_ONE_ARM_BANDIT_PROJECTILE, 1, NULL, func_80800EBC_chonearmbandit, func_80105834, func_80801040_chonearmbandit,
    0, 0, 1.0f, 0, 0, {{0, 0}}, NULL, func_80108ED0, 0, 0, func_80800F80_chonearmbandit,
    actor_new, {{-32768, 1040}}, func_80801008_chonearmbandit, NULL};
s16 D_8080134C_chonearmbandit[4] = {19, SFX_52D_ONE_ARM_BANDIT_SHOOT, 24, 0};
s16 D_80801354_chonearmbandit[8] = {19, SFX_52F_ONE_ARM_BANDIT_ATTACK, 13, 268, 294, 24, 0, 0};
s16 D_80801364_chonearmbandit[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 32, -16192, -16256, 22, 8, 34, 153, 204, 256, 307, 21, 51, 153, 43, 179, 230, 11, 10,
    20, 5, 2, 45, 300, 400, 0, 0
};
s16 D_8080139C_chonearmbandit[4] = {19, SFX_413_EXPLOSION_1, 0, 0};
s16 D_808013A4_chonearmbandit[28] = {
    29, ASSET_75C_MODEL_ONE_ARM_BANDIT_PROJECTILE_PIECE, 21, 51, 153, 39, 100, 200, 100, 200, 43, 204, 256, 22, 5120, 27, -400, -300, 45, 300, 400,
    30, 5, 5, 13, 10, 0, 0
};
s16 D_808013DC_chonearmbandit[6] = {19, SFX_52C_ONE_ARM_BANDIT_PROJECTILE_HIT, 13, 243, 268, 0};
s16 D_808013E8_chonearmbandit[28] = {
    29, ASSET_9E6_SPRITE_BROWN_SPARKLE, 21, 51, 153, 39, 100, 200, 100, 200, 43, 76, 102, 22, 4096, 36, 76, 102, 12, 10, 0, 0,
    0, 0, 0, 0, 0, 0
};

ActorData* chonearmbandit_entrypoint_0(void)
{
    return &D_808012BC_chonearmbandit;
}
ActorData* chonearmbandit_entrypoint_1(void)
{
    return &D_80801304_chonearmbandit;
}
void func_80800018_chonearmbandit(Actor* arg0)
{
    ONEARMBANDIT_DATA(arg0)->speed = 400.0f;
    func_80800040_chonearmbandit(arg0);
}

void func_80800040_chonearmbandit(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 1), arg0->position);
    _subaddierouteDll_entrypoint_1(arg0);
}

void func_8080007C_chonearmbandit(Actor* arg0)
{
    s32 pad;

    if (arg0->unk78_2) {
        return;
    }
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk64_29) {
                func_80800680_chonearmbandit(arg0, 2);
            } else if (func_8010C9B0(arg0->position, 1500)) {
                func_80800680_chonearmbandit(arg0, 4);
            }
            break;

        case 2:
            if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, 0.75f)) {
                _subaddiejoy_entrypoint_10(arg0, 0.8f, 0.2f);
            }
            func_808008E0_chonearmbandit(arg0, 0.0f);
            if (_subaddiejoy_entrypoint_6(arg0, 1)) {
                func_80800680_chonearmbandit(arg0, 3);
            } else if (_subaddiejoy_entrypoint_6(arg0, 0)) {
                func_80800680_chonearmbandit(arg0, 5);
            }
            if (!arg0->unk64_29) {
                func_80800680_chonearmbandit(arg0, 3);
            }
            break;

        case 3:
            if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, 0.75f)) {
                _subaddiejoy_entrypoint_10(arg0, 0.8f, 0.2f);
            }
            func_80800A14_chonearmbandit(arg0, 0.7f);
            func_808008E0_chonearmbandit(arg0, 0.0f);
            if (func_80101E14(arg0, 0.999f)) {
                if (arg0->unk64_29) {
                    if (!_subaddiejoy_entrypoint_6(arg0, 1)) {
                        func_80800680_chonearmbandit(arg0, 2);
                    }
                } else if (!func_8010C9B0(arg0->position, 800)) {
                    func_80800680_chonearmbandit(arg0, 4);
                }
            }
            break;

        case 4:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, 0.75f);
            if (func_80101E14(arg0, 0.999f)) {
                if (arg0->unk64_29) {
                    func_80800680_chonearmbandit(arg0, 2);
                } else if (!func_8010C9B0(arg0->position, 1500)) {
                    func_80800680_chonearmbandit(arg0, 1);
                } else if (func_8010C9B0(arg0->position, 800)) {
                    func_80800680_chonearmbandit(arg0, (func_8010D278() == 0x10) ? 6 : 2);
                }
            } else {
                func_80800740_chonearmbandit(arg0, 0.0f);
                if (func_8010C9B0(arg0->position, 1500)) {
                    if (func_80102CF4(arg0, 8.0f)) {
                        func_80800680_chonearmbandit(arg0, 5);
                    }
                } else {
                    func_80800680_chonearmbandit(arg0, 1);
                }
            }
            break;

        case 5:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080134C_chonearmbandit, 0.1f);
            if (func_80101E14(arg0, 0.25f)) {
                actor_queueSpawnCall(arg0, 0);
            }
            if (func_80101DDC(arg0)) {
                arg0->unk58 -= time_getDelta();
                if (arg0->unk58 < 0.0f) {
                    if (arg0->unk64_29) {
                        func_80800680_chonearmbandit(arg0, 2);
                    } else {
                        func_80800680_chonearmbandit(arg0, func_8010C9B0(arg0->position, 800) ? ((func_8010D278() == 0x10) ? 6 : 2) : 4);
                    }
                }
            }
            break;

        case 7:
            if (func_80101DDC(arg0)) {
                func_80800680_chonearmbandit(arg0, 1);
            }
            break;

        case 6:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, 0.75f);
            if (func_80101E14(arg0, 0.999f)) {
                if (arg0->unk64_29) {
                    func_80800680_chonearmbandit(arg0, 2);
                } else if (!func_8010C9B0(arg0->position, 800)) {
                    func_80800680_chonearmbandit(arg0, 4);
                }
            }
            func_808008E0_chonearmbandit(arg0, 180.0f);
            break;
    }
}

s32 func_80800520_chonearmbandit(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3F_ACTOR_HIT:
            func_808006F8_chonearmbandit(arg0, arg2);
            break;

        case EVENT_40_ACTOR_KILLED:
            _chexploder_entrypoint_4(arg0, &(*(Unk80132ED0**)&arg2)->unk0->unk4, 4);
            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            if (!func_801072A8(arg0)) {
                func_80800AB8_chonearmbandit(arg0);
            }
            break;

        case EVENT_90_EXPLODER_CREATED:
            func_80800D00_chonearmbandit(arg0);
            break;

        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if ((s32)arg0->unk70_10 > 0 && !_subaddieDll_entrypoint_3(arg0)) {
                func_80107070(arg0, 1);
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case EVENT_38_GET_FREEZY_CONFIG:
            event_setPointer(D_80801280_chonearmbandit);
            return 5;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080063C_chonearmbandit(Actor* arg0, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(3, 1);
    modelRender_setAppendageVisibility(4, 0);
    actor_draw(arg0, arg1);
}

void func_80800680_chonearmbandit(Actor* arg0, s32 state)
{
    func_80102424(arg0, state);
    if (state == 5) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801354_chonearmbandit);
        if (arg0->unk64_29) {
            arg0->unk58 = 0.36f;
        } else {
            arg0->unk58 = 1.2f;
        }
    }
}

void func_808006F8_chonearmbandit(Actor* arg0, s32 arg1)
{
    if (!arg0->unk78_2 && arg0->unk70_10 != 7) {
        func_80800680_chonearmbandit(arg0, 7);
    }
}

void func_80800740_chonearmbandit(Actor* arg0, f32 arg1)
{
    f32 target[3];
    s32 state;
    f32 turn;
    f32 dt;

    if (arg0->unk64_29) {
        _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
        func_80102BF8(arg0, 0.2f, 6.0f, 220.0f);
        return;
    }
    dt = time_getDelta();
    func_8010D09C(character_getActiveIndex(), target, 0.8f);
    state = arg0->unk70_10;
    if (state == 2 || state == 3 || state == 6) {
        if (_subaddierouteDll_entrypoint_4(arg0)) {
            arg0->unk54 = ml_normalizeAngle_f(func_80102D78(arg0, target) + arg1);
            _subaddierouteDll_entrypoint_7(arg0, actor_getAdditionalMem(arg0, 1), arg0->rotation[1], arg0->unk54, 200.0f, 0x4000);
        }
    } else {
        arg0->unk54 = ml_normalizeAngle_f(func_80102D78(arg0, target) + arg1);
    }
    turn = mlDiffDegF(func_800F1FF0(arg0->rotation[1], arg0->unk54, 0.15f, dt * 4.0f, dt * 120.0f), arg0->rotation[1]);
    turn *= func_800F3780(func_80101F24(arg0), D_808011FC_chonearmbandit, 3);
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + turn);
}

s32 func_808008E0_chonearmbandit(Actor* arg0, f32 arg1)
{
    f32 speed;
    s32 pad;
    f32 factor;
    s32 moved;

    speed = ONEARMBANDIT_DATA(arg0)->speed;
    if (arg0->unk64_29) {
        factor = _subaddiejoy_entrypoint_9(arg0, NULL, 0);
        ONEARMBANDIT_DATA(arg0)->speed = func_800F3780(func_80101F24(arg0), D_808011FC_chonearmbandit, 3) * (arg0->scale * (factor * 400.0f));
    } else {
        ONEARMBANDIT_DATA(arg0)->speed = func_800F3780(func_80101F24(arg0), D_808011FC_chonearmbandit, 3) * (arg0->scale * 400.0f);
    }
    func_80800740_chonearmbandit(arg0, arg1);
    if (arg0->unk64_29) {
        func_8010B990(arg0, 0x205025);
    } else {
        func_8010B990(arg0, 0x5425);
    }
    moved = FALSE;
    if (ONEARMBANDIT_DATA(arg0)->speed > 0.0f) {
        moved = TRUE;
    }
    ONEARMBANDIT_DATA(arg0)->speed = speed;
    return moved;
}

void func_80800A14_chonearmbandit(Actor* arg0, f32 arg1)
{
    f32 pos[3];

    if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011F0_chonearmbandit, arg1)) {
        if (_subaddieskeleton_entrypoint_2(arg0->unk0, 5, pos)) {
            if (arg0->position[1] < pos[1]) {
                pos[1] = arg0->position[1];
            }
            func_800BBCB8(pos, pos, 0.7f, 6, D_80801364_chonearmbandit);
        }
        _subaddiejoy_entrypoint_10(arg0, 1.4f, 0.3f);
    }
}

void func_80800AB8_chonearmbandit(Actor* arg0)
{
    f32 target[3];
    f32 pos[3];
    f32 diff;
    f32 angle;
    Actor* child;

    if (!_subaddieskeleton_entrypoint_2(arg0->unk0, 4, pos)) {
        ml_vec3f_copy(pos, arg0->position);
        pos[1] += arg0->scale * 60.0f;
    }
    child = func_80108528(PROP_35B_ONE_ARM_BANDIT_PROJECTILE, pos, (s32)arg0->rotation[1], &arg0);
    func_80102FDC(child, arg0->scale);
    func_8010D09C(character_getActiveIndex(), target, 0.8f);
    target[1] += 60.0f;
    if (arg0->unk64_29) {
        angle = ml_normalizeAngle_f(func_800F1DF4(child->position, target));
        if (func_800F20BC(angle, arg0->rotation[1], 8.0f)) {
            child->rotation[1] = angle;
        } else {
            child->rotation[1] = arg0->rotation[1];
        }
    } else {
        child->rotation[1] = ml_normalizeAngle_f(func_800F1DF4(child->position, target));
        diff = mlDiffDegF(child->rotation[1], arg0->rotation[1]);
        if (diff < -60.0f) {
            child->rotation[1] = arg0->rotation[1] - 60.0f;
        } else if (diff > 60.0f) {
            child->rotation[1] = arg0->rotation[1] + 60.0f;
        }
    }
    child->rotation[0] = ml_normalizeAngle_f(func_800F1828(child->position, target));
    if (child->rotation[0] > 180.0f) {
        if (child->rotation[0] < 350.0f) {
            child->rotation[0] = 350.0f;
        }
    } else if (child->rotation[0] > 10.0f) {
        child->rotation[0] = 10.0f;
    }
    func_80108944(child, arg0);
}

void func_80800D00_chonearmbandit(Actor* arg0)
{
    s32 color[3];
    Actor* other;
    s32 id;
    s32 pos[3];
    f32 rot;
    s32 type;

    other = actorList_getFromMarker(event_getPointer());
    _chexploder_entrypoint_9(other, 3, 0);
    _chexploder_entrypoint_9(other, 4, 1);
    _chexploder_entrypoint_6(other, 1000.0f, 1200.0f);
    _subaddiefade_entrypoint_9(arg0, color);
    _subaddiefade_entrypoint_11(other, color);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080139C_chonearmbandit);
    _subaddiejoy_entrypoint_10(arg0, 1.4f, 0.3f);
    arg0->unk64_24 = FALSE;
    id = func_80800E78_chonearmbandit(arg0);
    if (id) {
        collectable_spawnItem(id, TYPE_8_BIG_TOP_TICKET, arg0->position, 1, NULL);
    } else if (func_8010A430(arg0)) {
        rot = rand_fBounded(0.0f, 359.0f);
        if (rand_percentChance(0.5f)) {
            type = 0x18;
        } else {
            type = 0x19;
        }
        func_80103DFC(arg0, (f32*)pos);
        _chbaddiesetup_entrypoint_5((void (*)()) _chbaddiesetup_entrypoint_10, type, pos[0], pos[1], pos[2], *(s32*)&rot);
    }
    if (!func_80107070(arg0, 3)) {
        actor_mark_delete(arg0);
    }
}

s32 func_80800E78_chonearmbandit(Actor* arg0)
{
    s32 id;

    id = arg0->unk74_7 - 0x31;
    if (collectable_isSpawned(id, TYPE_8_BIG_TOP_TICKET)) {
        return 0;
    }
    return id;
}

void func_80800EBC_chonearmbandit(Actor* arg0)
{
    f32 dt;

    dt = time_getDelta();
    if (timer_reachedZero_dupe(&arg0->unk58) && !arg0->unk7C_12 && !arg0->unk64_20) {
        actor_disableCollision(arg0);
        _subaddiefade_entrypoint_3(arg0);
        arg0->unk64_20 = TRUE;
    }
    arg0->unk54 += dt * ONEARMBANDIT_DATA(arg0)->spin;
    if (globalTimer_getTimeMasked(1)) {
        func_80801114_chonearmbandit(arg0);
    }
    if (arg0->unk70_10 == 1) {
        func_80801154_chonearmbandit(arg0);
    }
}

void func_80800F80_chonearmbandit(Actor* arg0)
{
    f32 sign;

    if (rand_percentChance(0.5f)) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    ONEARMBANDIT_DATA(arg0)->spin = rand_fBounded(600.0f, 800.0f) * sign;
    arg0->unk58 = 4.0f;
    ONEARMBANDIT_DATA(arg0)->speed = 1000.0f;
}

s32 func_80801008_chonearmbandit(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_40_ACTOR_KILLED) {
        func_808010AC_chonearmbandit(arg0, *(s32*)&arg2);
        return TRUE;
    }
    return FALSE;
}

void func_80801040_chonearmbandit(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 rot[3];

    ml_vec3f_assign_value(rot, arg0->unk50, arg0->unk54, 0.0f);
    modelRender_setPreDrawCallback((void (*)(void *)) actor_predrawMethod, arg0);
    func_800DE448(arg0->position, rot, arg0->scale, NULL, func_8010347C(arg0->unk0));
}

void func_808010AC_chonearmbandit(Actor* arg0, s32 arg1)
{
    func_800BBCB8(arg0->position, arg0->position, arg0->scale, 6, D_808013A4_chonearmbandit);
    sfx_playCommandList(arg0->position, D_808013DC_chonearmbandit);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

void func_80801114_chonearmbandit(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_808013E8_chonearmbandit);
}

s32 func_80801154_chonearmbandit(Actor* arg0)
{
    s32 flags;

    flags = 6;
    if (!arg0->unk64_20) {
        flags = 0x100006;
    }
    if (func_8010B990(arg0, flags) & 0x30) {
        func_801096C8(arg0, NULL);
        func_808010AC_chonearmbandit(arg0, 0);
        return TRUE;
    }
    return FALSE;
}
