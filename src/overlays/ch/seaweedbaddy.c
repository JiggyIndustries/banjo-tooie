#include "ch/seaweedbaddy.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 velocity[3];
} SeaweedBaddyData;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
} SeaweedBaddyRoute;

typedef struct {
    /* 0x00 */ f32 home[3];
    /* 0x0C */ f32 yaw;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ SeaweedBaddyRoute route;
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

u8 D_80800E40_chseaweedbaddy[20] = {0x0, 0x1, 0x0, 0x0, 0x0, 0x9, 0x0, 0x0, 0x0, 0x9,
                                    0x0, 0x0, 0x0, 0x8, 0x0, 0x0, 0x0, 0xA, 0x0, 0x0};
u8 D_80800E54_chseaweedbaddy[96] = {
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0, 0x3F, 0x40, 0x0,  0x0,  0x1, 0xD3, 0x0, 0x1,
    0x3F, 0x59, 0x99, 0x9A, 0x1, 0x77, 0x0, 0xA, 0x3F, 0x0,  0x0,  0x0,  0x1, 0x74, 0x0, 0x1,
    0x3F, 0x59, 0x99, 0x9A, 0x1, 0x76, 0x0, 0x2, 0x3F, 0xD7, 0xA,  0x3D, 0x1, 0x75, 0x0, 0x2,
    0x3F, 0x0,  0x0,  0x0,  0x1, 0x74, 0x0, 0x1, 0x3F, 0x59, 0x99, 0x9A, 0x1, 0x77, 0x0, 0x12,
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0, 0x3F, 0x40, 0x0,  0x0,  0x1, 0xD3, 0x4, 0x1,
    0x3F, 0x40, 0x0,  0x0,  0x1, 0xD3, 0x0, 0x9, 0x3F, 0x40, 0x0,  0x0,  0x1, 0xD3, 0x0, 0x1};
int D_80800EB4_chseaweedbaddy[18] = {0x2EF035C,
                                     0x6CE0001,
                                     (u32) &D_80800E54_chseaweedbaddy,
                                     (u32) func_80800018_chseaweedbaddy,
                                     (u32) func_80105834,
                                     (u32) func_808006A8_chseaweedbaddy,
                                     0xBB80000,
                                     0x3FC00000,
                                     0x0,
                                     0x3050228,
                                     0x0,
                                     (u32) func_80108ED0,
                                     0x20,
                                     (u32) func_80800498_chseaweedbaddy,
                                     (u32) func_80107C2C,
                                     -0x7FDFBBE3,
                                     (u32) func_80800554_chseaweedbaddy,
                                     (u32) &D_80800E40_chseaweedbaddy};
ActorData D_80800EFC_chseaweedbaddy = {752, 861, 0x6CF, 11, D_80800E54_chseaweedbaddy, func_8080043C_chseaweedbaddy, func_80105834,
    func_808006A8_chseaweedbaddy, 0x320, 0, 1.5f, 0, 0, {{0, 8}}, NULL, NULL, 0,
    0, func_8080065C_chseaweedbaddy, func_80107C2C, {{-32768, 9218}}, NULL, 0, 0};
u32 D_80800F44_chseaweedbaddy[3] = {0x1304FF, 0xD01F3, 0x2000000};
u32 D_80800F50_chseaweedbaddy[3] = {0x13049D, 0xD0166, 0x1800000};
s32 D_80800F5C_chseaweedbaddy[13] = {0x1D09DD, 0x2201CC, 0x2000133, 0x1660015, 153, 0x190000, 0x7002D, 0x32003C, 0x2B0199,
    0x1CC000E, 0x3C0050, 0x2080FF, 0x80BE0000};
s32 D_80800F90_chseaweedbaddy[3] = {0x1304FE, 0xD01F3, 0x2000000};
s16 D_80800F9C_chseaweedbaddy[8] = {81, 83, 84, 85, 86, 87, 88, -1};
f32 D_80800FAC_chseaweedbaddy[2] = {-9e+01f, 9e+01f};
s32 D_80800FB4_chseaweedbaddy[3] = {0x1303FF, 0x1D0000, 0};

ActorData* chseaweedbaddy_entrypoint_0()
{
    return &D_80800EB4_chseaweedbaddy;
}
ActorData* chseaweedbaddy_entrypoint_1()
{
    return &D_80800EFC_chseaweedbaddy;
}
void func_80800018_chseaweedbaddy(Actor* arg0)
{
    f32 dt;
    f32 speed;
    SeaweedBaddyMem* mem;
    SeaweedBaddyRoute* route;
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
                    mem->unk10 = route->unk6;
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
                mem->unk10 = route->unk6;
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
        case 0x3F:
            func_808007E4_chseaweedbaddy(arg0, arg2);
            break;

        case 0x40:
            _chexploder_entrypoint_3(arg0, arg0->position, 4);
            break;

        case 0x90:
            func_80800BCC_chseaweedbaddy(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case 0x8F:
            if (!*(s32*)&arg2) {
                func_80800710_chseaweedbaddy(arg0, 1);
            }
            break;

        case 2:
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
    func_800DF744(1, 0);
    func_800DF744(2, 0);
    func_800DF744(3, 1);
    func_800DF744(4, 0);
    func_800DF744(5, 1);
    func_80101870(arg0, arg1);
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

    count = _subaddiefind_entrypoint_5(0x35D, found, 8, arg0->position, 3500.0f, ml_vec3f_distance_sq);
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

    exploder = func_80106790(func_80101080());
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
