#include "ch/weldarboss/fireball.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 padC;
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ s32 light;
} WeldarBossFireballData;

#define FIREBALL_DATA(a) ((WeldarBossFireballData*)(a)->actorData)

void func_808002E0_chweldarbossfireball(Actor* arg0);
void func_80800404_chweldarbossfireball(Actor* arg0);

void func_808000C4_chweldarbossfireball(Actor* arg0);
void func_808001B4_chweldarbossfireball(Actor* arg0, GraphicsBuffers* arg1);
void func_8080017C_chweldarbossfireball(Actor* arg0);
void func_8080000C_chweldarbossfireball(Actor* arg0);
s32 func_80800284_chweldarbossfireball(Actor* arg0, s32 msg, s32 arg2);

f32 B_808004E0_chweldarbossfireball[3];
ActorData D_80800410_chweldarbossfireball = {768, 292, 0x89C, 1, NULL, func_808000C4_chweldarbossfireball, func_80105834, func_808001B4_chweldarbossfireball,
    0, 0, 0.0f, 0, 0, {{0, 4100}}, func_8080017C_chweldarbossfireball, func_80108ED0,
    0, 0, func_8080000C_chweldarbossfireball, func_80107C2C, {{0, 0}}, func_80800284_chweldarbossfireball,
    0, 0};
s32 D_80800458_chweldarbossfireball[4] = {0x130601, 0x180002, 0xD00F3, 0x10C0000};
u32 D_80800468_chweldarbossfireball[3] = {0, 0xE0, 0xFF};
u32 D_80800474_chweldarbossfireball[3] = {0xFF, 0xFF, 0xFF};
s32 D_80800480_chweldarbossfireball[17] = {0x1D09E5, 0x160586, 0x2B0133, 0x1990027, 0xC800C8, 0x1900190, 0x2D01F4, 0x258001B,
    0xFC18FCE0, 0x220100, 0x1330080, 0x990015, 204, 0xE001E, 0x320004, 0xCC0007,
    0x30000};
s32 D_808004C4_chweldarbossfireball[7] = {0x130413, 0x1661A8, 0x2000D, 0x1260140, 0, 0, 0};

ActorData* chweldarbossfireball_entrypoint_0()
{
    return &D_80800410_chweldarbossfireball;
}

void func_8080000C_chweldarbossfireball(Actor* arg0)
{
    f32 angles[2];

    FIREBALL_DATA(arg0)->light = 0;
    arg0->unk50 = rand_fBounded(0.0f, 360.0f);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800458_chweldarbossfireball);
    ml_getdiff_vec3f(FIREBALL_DATA(arg0)->velocity, FIREBALL_DATA(arg0)->target, arg0->position);
    func_800F18FC(arg0->position, FIREBALL_DATA(arg0)->target, angles);
    arg0->rotation[0] = -angles[0];
    arg0->rotation[1] = angles[1];
    ml_vec3f_set_length(FIREBALL_DATA(arg0)->velocity, 1800.0f);
    FIREBALL_DATA(arg0)->light = func_800C8A98();
    func_800C8E54(FIREBALL_DATA(arg0)->light, 500.0f, 800.0f);
}

void func_808000C4_chweldarbossfireball(Actor* arg0)
{
    arg0->unk50 += time_getDelta() * 500.0f;
    if (arg0->unk70_10 == 1) {
        if (func_8010B990(arg0, 0x400007) & 0x20) {
            func_808002E0_chweldarbossfireball(arg0);
        }
        func_80800404_chweldarbossfireball(arg0);
    }
    if (FIREBALL_DATA(arg0)->light != 0) {
        func_800C8CB8(FIREBALL_DATA(arg0)->light, arg0->position);
        func_800C8E84(FIREBALL_DATA(arg0)->light, func_8001210C(1) ? D_80800474_chweldarbossfireball : D_80800468_chweldarbossfireball);
    }
}

void func_8080017C_chweldarbossfireball(Actor* arg0)
{
    if (FIREBALL_DATA(arg0)->light != 0) {
        func_800C8B84(FIREBALL_DATA(arg0)->light);
        FIREBALL_DATA(arg0)->light = 0;
    }
}

void func_808001B4_chweldarbossfireball(Actor* arg0, GraphicsBuffers* arg1)
{
    func_80101970(arg0);
    func_800DF830(2);
    func_800DE448(arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(0x89D));
    func_801018A4(arg0, arg1);
}

void func_80800214_chweldarbossfireball(Actor* arg0, s32 arg1)
{
    s32 handle;
    f32 rotation[3];
    f32 quat[4];

    handle = func_801040D0();
    func_801015D0(arg0);
    func_800DF41C(handle);
    ml_vec3f_assign_value(rotation, arg0->unk50, 0.0f, 0.0f);
    func_800D93A0(quat, rotation);
    func_800DFF2C(handle, 0x2A, quat);
}

s32 func_80800284_chweldarbossfireball(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x40:
            func_808002E0_chweldarbossfireball(arg0);
            break;

        case 0x1F:
            func_80800214_chweldarbossfireball(arg0, *(s32*)&arg2);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808002E0_chweldarbossfireball(Actor* arg0)
{
    f32 start[3];
    f32 end[3];
    f32* target;
    Actor* parent;
    f32 lightPos[3];

    parent = func_80106790(arg0->unk3C);
    func_80103DFC(arg0, start);
    ml_vec3f_copy(end, start);
    target = (parent != NULL) ? parent->position : B_808004E0_chweldarbossfireball;
    ml_translateAngleDist(end, func_800F1DF4(arg0->position, target), 60.0f);
    end[1] -= 40.0f;
    func_800BBCB8(start, end, 1.0f, 0xA, D_80800480_chweldarbossfireball);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004C4_chweldarbossfireball);
    if (FIREBALL_DATA(arg0)->light != 0) {
        ml_vec3f_copy(lightPos, arg0->position);
        lightPos[1] += 100.0f;
        func_800C8CB8(FIREBALL_DATA(arg0)->light, lightPos);
        FIREBALL_DATA(arg0)->light = _chlightfader_entrypoint_1(FIREBALL_DATA(arg0)->light, 1.4f, 1);
    }
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

void func_80800404_chweldarbossfireball(Actor* arg0)
{
}
