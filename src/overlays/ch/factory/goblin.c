#include "ch/factory/goblin.h"
#include "core2/1EE06E0.h"

void func_8080007C_chfactorygoblin(Actor* arg0);

extern void _sucoaster_entrypoint_1();
extern void _sucoasterhit_entrypoint_0();

void func_8080000C_chfactorygoblin(Actor* arg0);
s32 func_8080003C_chfactorygoblin(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800200_chfactorygoblin[19] = {
    {0.0f, 0, 0},
    {3.5f, 846, 1},
    {3.5f, 846, 1},
    {1.3f, 840, 1},
    {0.8f, 841, 1},
    {1.3f, 840, 1},
    {1.3f, 840, 1},
    {1.0f, 842, 2},
    {0.8f, 841, 1},
    {1.0f, 843, 2},
    {0.8f, 841, 1},
    {0.4f, 845, 2},
    {1.5f, 844, 2},
    {1.5f, 844, 132},
    {3.5f, 846, 1},
    {3.5f, 846, 32},
    {0.0f, 0, 0},
    {3.5f, 846, 1},
    {0.8f, 841, 1},
};
ActorData D_80800298_chfactorygoblin = {806, 963, 0x7FF, 1, D_80800200_chfactorygoblin, _sucoaster_entrypoint_2, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 1.6f, 0, 0, {{17157, 809}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chfactorygoblin, func_80107C2C,
    {{-31694, 20509}}, func_8080003C_chfactorygoblin, D_80124550};
s16 D_808002E0_chfactorygoblin[2] = {29, 2530};
s32 D_808002E4_chfactorygoblin[15] = {0x160302, 0x150000, 0xC0002B, 0x9900CC, 0x22004C,
    0x590026, 0x33002D, 0x1C20226, 0xB0014, 0x1E000A, 0x1B, 0xFCE0FDA8, 0x11A0000,
    0, 0};

ActorData* chfactorygoblin_entrypoint_0()
{
    return &D_80800298_chfactorygoblin;
}

void func_8080000C_chfactorygoblin(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
    func_8010A3E8(arg0, 0.75f);
}

s32 func_8080003C_chfactorygoblin(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 0xB6) {
        func_8080007C_chfactorygoblin(arg0);
    }
    return _sucoaster_entrypoint_21(arg0, msg, arg2);
}

void func_8080007C_chfactorygoblin(Actor* arg0)
{
    f32 center[3];
    f32 target[3];
    f32 pos[3];
    s32 count;
    s32 i;
    Emitter *temp;

    count = rand_iBounded(6, 8);
    ml_vec3f_copy(center, arg0->position);
    ml_translateAngleDist(center, arg0->rotation[1], arg0->scale * 200.0f);
    ml_vec3f_copy(target, center);
    target[1] -= 5.0f;
    temp = func_800B53A4(count);
    for (i = 0; i < count; i++) {
        ml_vec3f_getVecFromYaw(pos, i * (360.0f / count), 20.0f);
        ml_vec3f_add(pos, center);
        func_800BABB8(temp, pos, target, arg0->scale * 0.5f, D_808002E0_chfactorygoblin);
    }
}
