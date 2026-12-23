#include "ch/newshovel.h"
#include "ch/newfreezy.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 gravity;
} NewShovelData;

typedef struct {
    /* 0x00 */ RouteResult route;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ s16 unk10;
} NewShovelMem;

#define NEWSHOVEL_DATA(a) ((NewShovelData*)(a)->actorData)

void func_80800570_chnewshovel(Actor* arg0);
s32 func_80800610_chnewshovel(Actor* arg0);
s32 func_808006B0_chnewshovel(Actor* arg0, s32 state);
s32 func_808007F8_chnewshovel(Actor* arg0, s32 arg1);
s32 func_80800930_chnewshovel(Actor* arg0);
s32 func_80800A50_chnewshovel(Actor* arg0);
s32 func_80800B5C_chnewshovel(Actor* arg0);
s32 func_80800BC0_chnewshovel(Actor* arg0);
s32 func_80800C58_chnewshovel(Actor* arg0);
void func_80800CC4_chnewshovel(Actor* arg0);
void func_80800D18_chnewshovel(Actor* arg0);
s32 func_80800DC8_chnewshovel(Actor* arg0);

void func_8080004C_chnewshovel(Actor* arg0);
void func_80800310_chnewshovel(Actor* arg0);
void func_8080000C_chnewshovel(Actor* arg0);
s32 func_80800330_chnewshovel(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800F50_chnewshovel[10] = {
    {0.0f, 0, 0},
    {0.94f, ASSET_1B8_ANIM_SHOVEL_ALERT, 68},
    {0.94f, ASSET_1B8_ANIM_SHOVEL_ALERT, 66},
    {0.6f, ASSET_1B9_ANIM_SHOVEL_MOVE, 66},
    {0.9f, ASSET_1BA_ANIM_SHOVEL_ATTACK, 2},
    {3.0f, ASSET_1BB_ANIM_SHOVEL_ATTACK_EXIT, 2},
    {0.6f, ASSET_1B9_ANIM_SHOVEL_MOVE, 66},
    {0.94f, ASSET_1B8_ANIM_SHOVEL_ALERT, 68},
    {0.0f, 0, 0},
    {0.94f, ASSET_1B8_ANIM_SHOVEL_ALERT, 68},
};
Unk80107388Entry D_80800FA0_chnewshovel[5] = {{1, 0}, {7, 0}, {7, 0}, {8, 0}, {9, 0}};
ActorData D_80800FB4_chnewshovel = {
    MARKER_00A_NEW_SHOVEL, PROP_11A_NEW_SHOVEL, ASSET_66F_MODEL_GGM_SHOVEL, 1, D_80800F50_chnewshovel, func_8080004C_chnewshovel, func_80102EC0,
    actor_drawWithPreDrawEvent, 0x7D0, 0, 0.6f, 0, 0, {{17157, 801}}, func_80800310_chnewshovel, func_80108ED0,
    20, 0, func_8080000C_chnewshovel, actor_new, {{-32736, 5149}}, func_80800330_chnewshovel,
    D_80800FA0_chnewshovel
};
s16 D_80800FFC_chnewshovel[6] = {19, SFX_407_EGGSHELL_BREAKING, 13, 243, 268, 0};
s16 D_80801008_chnewshovel[8] = {19, SFX_41D_PULLING_NOISE, 13, 332, 358, 22, 15000, 0};
f32 D_80801018_chnewshovel[3] = {0.15f, 0.4f, -1.0f};
s16 D_80801024_chnewshovel[8] = {19, SFX_3FF_CLAW_SWIPE, 13, 179, 204, 22, 16000, 0};
Vec2f D_80801034_chnewshovel[3] = {{0.0f, 0.15f}, {0.5f, 1.0f}, {1.0f, 0.15f}};
Vec2f D_8080104C_chnewshovel[3] = {{0.0f, 0.0f}, {0.5f, 1.0f}, {0.85f, 0.0f}};
s16 D_80801064_chnewshovel[8] = {33, 13, 243, 268, 22, 18000, 0, 0};
s16 D_80801074_chnewshovel[30] = {
    29, ASSET_6A4_MODEL_DIRT_PIECE, 22, 4096, 27, -600, -600, 39, -600, -600, 600, 600, 45, 150, 200, 34, 12, 25, 0, 0,
    43, 153, 204, 21, 0, 179, 14, 10, 15, 0
};
FreezyConfig D_808010B0_chnewshovel[2] = {
    {3, 1.0f, 0, 1},
    {107, 1.4f, 2, 18},
};

ActorData* chnewshovel_entrypoint_0(void)
{
    return &D_80800FB4_chnewshovel;
}
void func_8080000C_chnewshovel(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    func_808007F8_chnewshovel(arg0, 0);
}

void func_8080004C_chnewshovel(Actor* arg0)
{
    s32 flags;
    NewShovelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk78_2) {
        return;
    }
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    flags = func_80800930_chnewshovel(arg0);
    func_80800570_chnewshovel(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (func_80800610_chnewshovel(arg0)) {
                func_808006B0_chnewshovel(arg0, 2);
            }
            break;

        case 2:
            if (func_80101DDC(arg0)) {
                func_808006B0_chnewshovel(arg0, func_80800610_chnewshovel(arg0) ? 3 : 1);
            }
            break;

        case 3:
            func_80800BC0_chnewshovel(arg0);
            if (func_80800610_chnewshovel(arg0)) {
                character_getCoords(func_8010D290(0x10000), NEWSHOVEL_DATA(arg0)->target);
                if (mem->unkC == 2) {
                    func_808006B0_chnewshovel(arg0, func_80800C58_chnewshovel(arg0) ? 4 : 3);
                }
            } else if (mem->unkC == 2) {
                func_808006B0_chnewshovel(arg0, 6);
            }
            break;

        case 4:
            if (func_80800610_chnewshovel(arg0)) {
                character_getCoords(func_8010D290(0x10000), NEWSHOVEL_DATA(arg0)->target);
            }
            if (flags & 8) {
                NEWSHOVEL_DATA(arg0)->speed = 0.0f;
            }
            if (mem->unkC == 2) {
                func_808006B0_chnewshovel(arg0, 5);
            }
            break;

        case 5:
            if (func_80101DDC(arg0)) {
                func_808006B0_chnewshovel(arg0, func_80800610_chnewshovel(arg0) ? 3 : func_80800B5C_chnewshovel(arg0) ? 1 : 6);
            }
            break;

        case 6:
            if (func_80800610_chnewshovel(arg0)) {
                if (mem->unkC == 2) {
                    func_808006B0_chnewshovel(arg0, 3);
                }
            } else {
                if (func_80800B5C_chnewshovel(arg0)) {
                    NEWSHOVEL_DATA(arg0)->speed *= 0.9f;
                }
                if (mem->unkC == 2) {
                    func_808006B0_chnewshovel(arg0, func_80800B5C_chnewshovel(arg0) ? 1 : 6);
                }
            }
            break;
    }
}

void func_80800310_chnewshovel(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_80800330_chnewshovel(Actor* arg0, s32 msg, s32 arg2)
{
    ExpressionState *expression;
    ExpressionState *handle;
    ActorMarker* other;
    f32 pos[3];

    switch (msg) {
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            modelRender_setAppendageVisibility(3, 1);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            expression = _suexpression_entrypoint_7(arg0, 1, 0x5A);
            _suexpression_entrypoint_12(expression, 70.0f, 10.0f);
            _suexpression_entrypoint_14(expression, 1.0f, 1.0f);
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case EVENT_40_ACTOR_KILLED:
            other = *(ActorMarker**)&arg2;
            _chskeletonexplode_entrypoint_8(arg0, &other->unk0->unk4);
            actor_disableCollision(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800FFC_chnewshovel);
            _subaddiejoy_entrypoint_10(arg0, 1.0, 0.25f);
            arg0->unk64_24 = FALSE;
            break;

        case EVENT_0F_SKELETON_EXPLODE_CREATED:
            _chskeletonexplode_entrypoint_3(actorList_getFromMarker(event_getPointer()), 3, 2);
            if (!func_80107070(arg0, 3)) {
                actor_mark_delete(arg0);
            }
            break;

        case EVENT_8F_RESPAWN_STATE:
            if (!*&arg2) {
                func_808006B0_chnewshovel(arg0, 1);
            }
            break;

        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                if (!func_80107070(arg0, 1)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            } else {
                func_808006B0_chnewshovel(arg0, 6);
            }
            break;

        case EVENT_38_GET_FREEZY_CONFIG:
            return func_80800DC8_chnewshovel(arg0);

        case EVENT_94_FREEZE_GET_EXPRESSION:
            handle = _suexpression_entrypoint_20(arg0);
            if (!handle) {
                return FALSE;
            }
            ml_vec3f_clear(pos);
            _suexpression_entrypoint_13(handle, &pos[1], pos);
            event_setVec3(pos);
            break;

        case EVENT_01_EVIL_SPIRIT_POSSESS:
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800570_chnewshovel(Actor* arg0)
{
    switch (func_801022E4(arg0)) {
        case 0x1BB:
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801008_chnewshovel, D_80801018_chnewshovel);
            if (func_80101E14(arg0, 0.7f)) {
                func_80800CC4_chnewshovel(arg0);
                func_80800D18_chnewshovel(arg0);
            }
            break;

        case 0x1BA:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801024_chnewshovel, 0.4f);
            break;
    }
}

s32 func_80800610_chnewshovel(Actor* arg0)
{
    s32 player;

    if (arg0->unk64_29) {
        return TRUE;
    }
    player = func_8010D290(0x10000);
    if (player == -1) {
        return FALSE;
    }
    if (!func_800F6478(player)) {
        return FALSE;
    }
    if (!func_8010C550(arg0, player)) {
        return FALSE;
    }
    if (!_suchase_entrypoint_1(arg0)) {
        return FALSE;
    }
    return TRUE;
}

s32 func_808006B0_chnewshovel(Actor* arg0, s32 state)
{
    ((NewShovelMem*)actor_getAdditionalMem(arg0, 0))->unk10 = 0;
    switch (state) {
        case 1:
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 0);
            break;

        case 2:
            func_80102424(arg0, state);
            break;

        case 3:
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 1);
            break;

        case 4:
            character_getCoords(func_8010D290(0x10000), NEWSHOVEL_DATA(arg0)->target);
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 3);
            break;

        case 5:
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 0);
            break;

        case 6:
            func_80107B70(arg0, NEWSHOVEL_DATA(arg0)->target);
            func_80102424(arg0, state);
            func_808007F8_chnewshovel(arg0, 1);
            break;

        default:
            func_80102424(arg0, state);
            break;
    }
    return TRUE;
}

s32 func_808007F8_chnewshovel(Actor* arg0, s32 arg1)
{
    NewShovelMem* mem;
    f32 velocity;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0:
            NEWSHOVEL_DATA(arg0)->speed = 0;
            NEWSHOVEL_DATA(arg0)->velocity[1] = 0;
            break;

        case 1:
            velocity = arg0->scale * 450.0f;
            ml_vec3f_assign_value(NEWSHOVEL_DATA(arg0)->velocity, 0.0f, velocity, 0.0f);
            NEWSHOVEL_DATA(arg0)->gravity = (-velocity - velocity) / 0.6f;
            break;

        case 2:
            func_80800D18_chnewshovel(arg0);
            func_80800CC4_chnewshovel(arg0);
            NEWSHOVEL_DATA(arg0)->speed = 0;
            NEWSHOVEL_DATA(arg0)->velocity[1] = 0;
            break;

        case 3:
            velocity = arg0->scale * 550.0f;
            ml_vec3f_assign_value(NEWSHOVEL_DATA(arg0)->velocity, 0.0f, velocity, 0.0f);
            NEWSHOVEL_DATA(arg0)->gravity = (-velocity - velocity) / 0.765f;
            break;
    }
    mem->unkC = arg1;
    return TRUE;
}

s32 func_80800930_chnewshovel(Actor* arg0)
{
    NewShovelMem* mem;
    s32 flags;

    mem = actor_getAdditionalMem(arg0, 0);
    flags = 0;
    switch (mem->unkC) {
        case 0:
            break;

        case 1:
            NEWSHOVEL_DATA(arg0)->speed = func_800F3780(func_80101F24(arg0), D_80801034_chnewshovel, 3) * 550.0f;
            flags = func_80800A50_chnewshovel(arg0);
            if (func_80101DDC(arg0) && (flags & 8)) {
                func_808007F8_chnewshovel(arg0, 2);
            }
            break;

        case 2:
            break;

        case 3:
            NEWSHOVEL_DATA(arg0)->speed = func_800F3780(func_80101F24(arg0), D_8080104C_chnewshovel, 3) * 600.0f;
            flags = func_80800A50_chnewshovel(arg0);
            if (func_80101DDC(arg0) && (flags & 8)) {
                func_808007F8_chnewshovel(arg0, 2);
            }
            break;
    }
    return flags;
}

s32 func_80800A50_chnewshovel(Actor* arg0)
{
    s32 result;
    NewShovelMem* mem;
    f32 joy;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_29) {
        joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
        func_80102BF8(arg0, 0.12f, 5.0f, 180.0f);
        result = func_8010C3A8(arg0, 0x200025, joy);
        result |= func_8010B990(arg0, 0x4004);
    } else {
        arg0->unk54 = func_80102D78(arg0, NEWSHOVEL_DATA(arg0)->target);
        _subaddierouteDll_entrypoint_7(arg0, &mem->route, arg0->rotation[1], arg0->unk54, 200.0f, 0x5000);
        func_80102BF8(arg0, 0.12f, 5.0f, 180.0f);
        result = func_8010B990(arg0, 0x325);
        result |= func_8010B990(arg0, 0x4004);
    }
    return result;
}

s32 func_80800B5C_chnewshovel(Actor* arg0)
{
    f32 pos[3];

    if (func_80107B70(arg0, pos)) {
        return ml_vec3f_distance_sq(arg0->position, pos) < 10000.0f;
    }
    return FALSE;
}

s32 func_80800BC0_chnewshovel(Actor* arg0)
{
    NewShovelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!arg0->unk64_29) {
        return FALSE;
    }
    if (_subaddiejoy_entrypoint_6(arg0, 0) == 1 || _subaddiejoy_entrypoint_6(arg0, 1) == 1 || _subaddiejoy_entrypoint_7(arg0, 0) == 1) {
        mem->unk10 = 1;
    }
    return mem->unk10;
}

s32 func_80800C58_chnewshovel(Actor* arg0)
{
    if (arg0->unk64_29) {
        return func_80800BC0_chnewshovel(arg0);
    }
    if (ml_vec3f_distance_sq(arg0->position, NEWSHOVEL_DATA(arg0)->target) > 40000.0f) {
        return FALSE;
    }
    return TRUE;
}

void func_80800CC4_chnewshovel(Actor* arg0)
{
    func_800C4B7C(rand_percentChance(0.5f) ? SFX_517_SHOVEL_LAND_1 : SFX_518_SHOVEL_LAND_2);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801064_chnewshovel);
}

void func_80800D18_chnewshovel(Actor* arg0)
{
    f32 pos[3];
    u8 color[4];
    Emitter *emitter;

    if (arg0->unk7C_12) {
        func_800F2EA0(color, arg0->color);
        color[3] = 0xFF;
        ml_vec3f_copy(pos, arg0->position);
        pos[1] -= 20.0f;
        emitter = func_800B53A4(3);
        func_800BABB8(emitter, arg0->position, pos, 0.8f, D_80801074_chnewshovel);
        func_800BAB60(emitter, color);
        func_800BA22C(emitter, 3);
    }
}

s32 func_80800DC8_chnewshovel(Actor* arg0)
{
    event_setPointer(D_808010B0_chnewshovel);
    return 2;
}
