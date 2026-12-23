#include "ch/seaweedbaddy.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 velocity[3];
} SeaweedBaddyData;

typedef struct {
    /* 0x00 */ f32 home[3];
    /* 0x0C */ f32 yaw;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ RouteResult route;
} SeaweedBaddyMem;

#define SEAWEEDBADDY_DATA(a) ((SeaweedBaddyData*)(a)->actorData)

void func_80800710_chseaweedbaddy(Actor* arg0, s32 state);
void func_808007E4_chseaweedbaddy(Actor* arg0, s32 arg1);
s32 func_8080082C_chseaweedbaddy(Actor* arg0);
s32 func_80800910_chseaweedbaddy(Actor* arg0);
void func_808009BC_chseaweedbaddy(Actor* arg0);
void func_80800BCC_chseaweedbaddy(Actor* arg0);
void func_80800CE0_chseaweedbaddy(Actor* arg0, f32 prevYaw);

void func_80800018_chseaweedbaddy(Actor* arg0);
void func_808006A8_chseaweedbaddy(Actor* arg0, GraphicsBuffers* arg1);
void func_80800498_chseaweedbaddy(Actor* arg0);
s32 func_80800554_chseaweedbaddy(Actor* arg0, s32 msg, s32 arg2);
void func_8080043C_chseaweedbaddy(Actor* arg0);
void func_8080065C_chseaweedbaddy(Actor* arg0);

Unk80107388Entry D_80800E40_chseaweedbaddy[5] = {{1, 0}, {9, 0}, {9, 0}, {8, 0}, {10, 0}};
ActorAnimation D_80800E54_chseaweedbaddy[12] = {
    {0.0f, 0, 0},
    {0.75f, ASSET_1D3_ANIM_SEAWEED_BADDY_IDLE, 1},
    {0.85f, ASSET_177_ANIM_SEAWEED_BADDY_ALERT, 10},
    {0.5f, ASSET_174_ANIM_SEAWEED_BADDY_CHASE, 1},
    {0.85f, ASSET_176_ANIM_SEAWEED_BADDY_HIT, 2},
    {1.68f, ASSET_175_ANIM_SEAWEED_BADDY_HIT_EXIT, 2},
    {0.5f, ASSET_174_ANIM_SEAWEED_BADDY_CHASE, 1},
    {0.85f, ASSET_177_ANIM_SEAWEED_BADDY_ALERT, 18},
    {0.0f, 0, 0},
    {0.75f, ASSET_1D3_ANIM_SEAWEED_BADDY_IDLE, 0x401},
    {0.75f, ASSET_1D3_ANIM_SEAWEED_BADDY_IDLE, 9},
    {0.75f, ASSET_1D3_ANIM_SEAWEED_BADDY_IDLE, 1},
};
ActorData D_80800EB4_chseaweedbaddy = {
    MARKER_2EF_SEAWEED_BADDY_1, PROP_35C_SEAWEED_BADDY_1, ASSET_6CE_MODEL_JRL_SEAWEED_BADDY_1, 1, D_80800E54_chseaweedbaddy, func_80800018_chseaweedbaddy, func_80105834,
    func_808006A8_chseaweedbaddy, 0xBB8, 0, 1.5f, 0, 0, {{773, 552}}, NULL, func_80108ED0, 0, 32,
    func_80800498_chseaweedbaddy, actor_new, {{-32736, 17437}}, func_80800554_chseaweedbaddy,
    D_80800E40_chseaweedbaddy
};
ActorData D_80800EFC_chseaweedbaddy = {MARKER_2F0_SEAWEED_BADDY_2, PROP_35D_SEAWEED_BADDY_2, ASSET_6CF_MODEL_JRL_SEAWEED_BADDY_2, 11, D_80800E54_chseaweedbaddy, func_8080043C_chseaweedbaddy, func_80105834,
    func_808006A8_chseaweedbaddy, 0x320, 0, 1.5f, 0, 0, {{0, 8}}, NULL, NULL, 0,
    0, func_8080065C_chseaweedbaddy, actor_new, {{-32768, 9218}}, NULL, NULL};
s16 D_80800F44_chseaweedbaddy[6] = {19, SFX_4FF_UNKNOWN, 13, 499, 512, 0};
s16 D_80800F50_chseaweedbaddy[6] = {19, SFX_49D_SHAKING_MOUTH, 13, 358, 384, 0};
s16 D_80800F5C_chseaweedbaddy[26] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 34, 460, 512, 307, 358, 21, 0, 153, 25, 0, 7, 45, 50, 60, 43, 409, 460, 14, 60, 80,
    32, -32513, -32578, 0
};
s16 D_80800F90_chseaweedbaddy[6] = {19, SFX_4FE_UNKNOWN, 13, 499, 512, 0};
s16 D_80800F9C_chseaweedbaddy[8] = {81, 83, 84, 85, 86, 87, 88, -1};
f32 D_80800FAC_chseaweedbaddy[2] = {-9e+01f, 9e+01f};
s16 D_80800FB4_chseaweedbaddy[6] = {19, SFX_3FF_CLAW_SWIPE, 29, 0, 0, 0};

ActorData* chseaweedbaddy_entrypoint_0(void)
{
    return &D_80800EB4_chseaweedbaddy;
}
ActorData* chseaweedbaddy_entrypoint_1(void)
{
    return &D_80800EFC_chseaweedbaddy;
}
void func_80800018_chseaweedbaddy(Actor* arg0)
{
    f32 dt;
    f32 speed;
    SeaweedBaddyMem* mem;
    RouteResult* route;
    f32 joy;
    s32 pad;
    f32 prevYaw;

    speed = 0.0f;
    mem = actor_getAdditionalMem(arg0, 1);
    if (arg0->unk78_2) {
        return;
    }
    dt = time_getDelta();
    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            if (func_8080082C_chseaweedbaddy(arg0)) {
                func_80800710_chseaweedbaddy(arg0, 2);
            }
            break;

        case 2:
            speed = 700.0f;
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800F44_chseaweedbaddy, 0.2f);
            if (func_80101DDC(arg0)) {
                func_80800710_chseaweedbaddy(arg0, 3);
            }
            break;

        case 3:
            speed = 700.0f;
            func_8010D254(SEAWEEDBADDY_DATA(arg0)->target);
            if (arg0->unk64_29) {
                joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                mem->yaw = arg0->unk54;
                ml_vec3f_getVecFromYaw(SEAWEEDBADDY_DATA(arg0)->velocity, mem->yaw, joy * 350.0f);
                func_8010B990(arg0, 0x205027);
            } else {
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    arg0->unk54 = func_80102D78(arg0, SEAWEEDBADDY_DATA(arg0)->target);
                    route = &mem->route;
                    _subaddierouteDll_entrypoint_7(arg0, route, mem->yaw, arg0->unk54, 100.0f, 0x5000);
                    mem->unk10 = route->flags;
                }
                mem->yaw = func_800F1FF0(mem->yaw, arg0->unk54, 0.2f, 2.0f, time_getDelta() * 450.0f);
                ml_vec3f_getVecFromYaw(SEAWEEDBADDY_DATA(arg0)->velocity, mem->yaw, 350.0f);
                func_8010B990(arg0, 0x5307);
            }
            if (func_80800910_chseaweedbaddy(arg0)) {
                func_80800710_chseaweedbaddy(arg0, 6);
            }
            break;

        case 4:
            if (func_80101DDC(arg0)) {
                func_80800710_chseaweedbaddy(arg0, 5);
            }
            break;

        case 5:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800F50_chseaweedbaddy, 0.2f);
            if (func_80101DDC(arg0)) {
                func_80800710_chseaweedbaddy(arg0, 6);
            }
            break;

        case 6:
            speed = 300.0f;
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                arg0->unk54 = func_80102D78(arg0, SEAWEEDBADDY_DATA(arg0)->target);
                route = &mem->route;
                _subaddierouteDll_entrypoint_7(arg0, route, mem->yaw, arg0->unk54, 100.0f, 0x5000);
                mem->unk10 = route->flags;
            }
            mem->yaw = func_800F1FF0(mem->yaw, arg0->unk54, 0.2f, 2.0f, time_getDelta() * 450.0f);
            ml_vec3f_getVecFromYaw(SEAWEEDBADDY_DATA(arg0)->velocity, mem->yaw, 350.0f);
            func_8010B990(arg0, 0x5307);
            if (ml_vec3f_distance_sq(arg0->position, SEAWEEDBADDY_DATA(arg0)->target) < 6400.0f) {
                func_80800710_chseaweedbaddy(arg0, 7);
            } else if (func_8080082C_chseaweedbaddy(arg0)) {
                func_80800710_chseaweedbaddy(arg0, 3);
            }
            break;

        case 7:
            if (func_80101DDC(arg0)) {
                func_80800710_chseaweedbaddy(arg0, 1);
            }
            break;
    }
    prevYaw = arg0->rotation[1];
    arg0->unk50 = func_800F15F8(arg0->unk50, speed, dt * 800.0f);
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + arg0->unk50 * dt);
    func_80800CE0_chseaweedbaddy(arg0, prevYaw);
}

void func_8080043C_chseaweedbaddy(Actor* arg0)
{
    _sudeflect_entrypoint_1(arg0->position, arg0->scale * 120.0f, arg0->scale * 100.0f, 0.0f, 10);
}

void func_80800498_chseaweedbaddy(Actor* arg0)
{
    SeaweedBaddyMem* mem;

    if (rand_percentChance(0.4f)) {
        func_808009BC_chseaweedbaddy(arg0);
    }
    _subaddieDll_entrypoint_1(arg0);
    func_80107200(arg0);
    mem = actor_getAdditionalMem(arg0, 1);
    _subaddierouteDll_entrypoint_3(arg0, &mem->route, arg0->position);
    mem->unk10 = 0;
    ml_vec3f_copy(mem->home, arg0->position);
    func_80102FDC(arg0, arg0->scale * 0.7f);
    arg0->unk50 = 0.0f;
    func_80101EE4(arg0, rand_f());
}

s32 func_80800554_chseaweedbaddy(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3F_ACTOR_HIT:
            func_808007E4_chseaweedbaddy(arg0, arg2);
            break;

        case EVENT_40_ACTOR_KILLED:
            _chexploder_entrypoint_3(arg0, arg0->position, 4);
            break;

        case EVENT_90_EXPLODER_CREATED:
            func_80800BCC_chseaweedbaddy(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case EVENT_8F_RESPAWN_STATE:
            if (!*(s32*)&arg2) {
                func_80800710_chseaweedbaddy(arg0, 1);
            }
            break;

        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                if (!func_80107070(arg0, 1)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            } else {
                func_80800710_chseaweedbaddy(arg0, 6);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080065C_chseaweedbaddy(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.7f);
    func_80101EE4(arg0, rand_f());
}

void func_808006A8_chseaweedbaddy(Actor* arg0, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(1, 0);
    modelRender_setAppendageVisibility(2, 0);
    modelRender_setAppendageVisibility(3, 1);
    modelRender_setAppendageVisibility(4, 0);
    modelRender_setAppendageVisibility(5, 1);
    actor_draw(arg0, arg1);
}

void func_80800710_chseaweedbaddy(Actor* arg0, s32 state)
{
    SeaweedBaddyMem* mem;

    mem = actor_getAdditionalMem(arg0, 1);
    switch (state) {
        case 1:
            _subaddieDll_entrypoint_4(arg0, 0);
            break;

        case 2:
            _subaddieDll_entrypoint_4(arg0, 1);
            break;

        case 3:
            func_8010D254(SEAWEEDBADDY_DATA(arg0)->target);
            mem->yaw = func_8010CD28(arg0);
            break;

        case 6:
            ml_vec3f_copy(SEAWEEDBADDY_DATA(arg0)->target, mem->home);
            arg0->unk58 = 1.4f;
            break;

        case 7:
            arg0->unk58 = 1.4f;
            break;
    }
    func_80102424(arg0, state);
}

void func_808007E4_chseaweedbaddy(Actor* arg0, s32 arg1)
{
    if (!arg0->unk78_2 && arg0->unk70_10 != 4) {
        func_80800710_chseaweedbaddy(arg0, 4);
    }
}

s32 func_8080082C_chseaweedbaddy(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return FALSE;
    }
    if (arg0->unk64_29) {
        return TRUE;
    }
    if (func_801072A8(arg0)) {
        return FALSE;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return FALSE;
    }
    if (!func_8010C9FC(arg0->position, 1000, 500, -50)) {
        return FALSE;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return FALSE;
    }
    return _suchase_entrypoint_0() == arg0->unk0;
}

s32 func_80800910_chseaweedbaddy(Actor* arg0)
{
    if (arg0->unk64_29) {
        return FALSE;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return FALSE;
    }
    if (!func_8010C9FC(arg0->position, 1000, 500, -50)) {
        return TRUE;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return TRUE;
    }
    return _suchase_entrypoint_0() != arg0->unk0;
}

void func_808009BC_chseaweedbaddy(Actor* arg0)
{
    Actor* found[8];
    s32 count;
    s32 i;
    f32 pos[3];
    Actor* other;
    f32 temp;
    s32 pad;

    count = _subaddiefind_entrypoint_5(PROP_35D_SEAWEED_BADDY_2, found, 8, arg0->position, 3500.0f, ml_vec3f_distance_sq);
    i = 0;
    while (i < count) {
        if (mlAbsF(found[i]->position[1] - arg0->position[1]) > 800.0f) {
            found[i] = found[--count];
        } else {
            i++;
        }
    }
    if (count != 0) {
        other = found[rand_iBounded(0, count)];
        ml_vec3f_copy(pos, arg0->position);
        ml_vec3f_copy(arg0->position, other->position);
        ml_vec3f_copy(other->position, pos);
        temp = arg0->rotation[1];
        arg0->rotation[1] = other->rotation[1];
        other->rotation[1] = temp;
        temp = arg0->unk74_7;
        arg0->unk74_7 = other->unk74_7;
        other->unk74_7 = temp;
        func_80103014(other);
    }
}

void func_80800BCC_chseaweedbaddy(Actor* arg0)
{
    Actor* exploder;
    f32 pos[3];

    exploder = actorList_getFromMarker(event_getPointer());
    _chexploder_entrypoint_9(exploder, 1, 0);
    _chexploder_entrypoint_9(exploder, 2, 0);
    _chexploder_entrypoint_9(exploder, 3, 0);
    _chexploder_entrypoint_9(exploder, 4, 1);
    _chexploder_entrypoint_9(exploder, 5, 0);
    _chexploder_entrypoint_10(exploder, D_80800F9C_chseaweedbaddy);
    _chexploder_entrypoint_6(exploder, 500.0f, 600.0f);
    _chexploder_entrypoint_14(exploder, 3);
    func_80103DFC(arg0, pos);
    func_800BBCB8(pos, pos, arg0->scale, 4, D_80800F5C_chseaweedbaddy);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800F90_chseaweedbaddy);
    if (!func_80107070(arg0, 3)) {
        actor_mark_delete(arg0);
    }
}

void func_80800CE0_chseaweedbaddy(Actor* arg0, f32 prevYaw)
{
    s32 i;
    s32 crossed;

    crossed = FALSE;
    for (i = 0; i < 2; i++) {
        if (ml_absNormalizeAngle_f(prevYaw) <= D_80800FAC_chseaweedbaddy[i]
            && D_80800FAC_chseaweedbaddy[i] < ml_absNormalizeAngle_f(arg0->rotation[1])) {
            crossed = TRUE;
            break;
        }
    }
    if (crossed && arg0->unk50 > 100.0f) {
        func_800C4B64(ml_map_f(arg0->unk50, 100.0f, 700.0f, 1.0f, 1.15f));
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800FB4_chseaweedbaddy);
    }
}
