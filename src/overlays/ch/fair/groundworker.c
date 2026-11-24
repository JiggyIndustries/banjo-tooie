#include "ch/fair/groundworker.h"

void func_8080013C_chfairgroundworker(Actor* arg0);

extern void _sucoaster_entrypoint_1();
extern void _sucoasterhit_entrypoint_0();

void func_80800098_chfairgroundworker(Actor* arg0);
void func_80800030_chfairgroundworker(Actor* arg0);
s32 func_808000FC_chfairgroundworker(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800270_chfairgroundworker[38] = {
    0x0,        0x0,      0x4129999A, 0xF90001,  0x4129999A, 0xF90001, 0x3FAA3D71, 0xDE0001,
    0x3F333333, 0xF80001, 0x3FAA3D71, 0xDE0001,  0x3FAA3D71, 0xDE0001, 0x3FAE147B, 0xDF0002,
    0x3F333333, 0xF80001, 0x3FD5C28F, 0x4280002, 0x3F333333, 0xF80001, 0x3F947AE1, 0x4270002,
    0x3FD70A3D, 0xF70002, 0x3FD70A3D, 0xF70084,  0x4129999A, 0xF90001, 0x3FAA3D71, 0xDE0020,
    0x0,        0x0,      0x4129999A, 0xF90001,  0x3F333333, 0xF80001};
ActorData D_80800308_chfairgroundworker = {400, 807, 0x6B1, 1, D_80800270_chfairgroundworker, func_80800098_chfairgroundworker,
    func_80105834, _sucoaster_entrypoint_20, 0xBB8, 0, 0.0f, 0, 0, {{17157, 809}},
    _sucoaster_entrypoint_1, _sucoasterhit_entrypoint_0, 0, 0, func_80800030_chfairgroundworker,
    func_80107C2C, {{-31694, 20509}}, func_808000FC_chfairgroundworker, -32750, 17744};
ActorData D_80800350_chfairgroundworker = {400, 808, 0x6B3, 1, D_80800270_chfairgroundworker, func_80800098_chfairgroundworker,
    func_80105834, _sucoaster_entrypoint_20, 0xBB8, 0, 0.0f, 0, 0, {{17157, 809}},
    _sucoaster_entrypoint_1, _sucoasterhit_entrypoint_0, 0, 0, func_80800030_chfairgroundworker,
    func_80107C2C, {{-31694, 20509}}, func_808000FC_chfairgroundworker, -32750, 17744};
ActorData D_80800398_chfairgroundworker = {400, 809, 0x6B2, 1, D_80800270_chfairgroundworker, func_80800098_chfairgroundworker,
    func_80105834, _sucoaster_entrypoint_20, 0xBB8, 0, 0.0f, 0, 0, {{17157, 809}},
    _sucoaster_entrypoint_1, _sucoasterhit_entrypoint_0, 0, 0, func_80800030_chfairgroundworker,
    func_80107C2C, {{-31694, 20509}}, func_808000FC_chfairgroundworker, -32750, 17744};
ActorData D_808003E0_chfairgroundworker = {400, 810, 0x6B4, 1, D_80800270_chfairgroundworker, func_80800098_chfairgroundworker,
    func_80105834, _sucoaster_entrypoint_20, 0xBB8, 0, 0.0f, 0, 0, {{17157, 809}},
    _sucoaster_entrypoint_1, _sucoasterhit_entrypoint_0, 0, 0, func_80800030_chfairgroundworker,
    func_80107C2C, {{-31694, 20509}}, func_808000FC_chfairgroundworker, -32750, 17744};
s16 D_80800428_chfairgroundworker[4] = {12, 13, -1, 0};
s32 D_80800430_chfairgroundworker[16] = {0x1D09DD, 0x2B0099, 0xCC0022, 0x4C0066, 0x1000133, 0x150000, 0x660027, 0xFF9CFF9C,
    0x640064, 0x190000, 0x70032, 45, 0x9600FA, 0x20DEA7, 0x71C0011A, 0};

ActorData* chfairgroundworker_entrypoint_0()
{
    return &D_80800308_chfairgroundworker;
}
ActorData* chfairgroundworker_entrypoint_1()
{
    return &D_80800350_chfairgroundworker;
}
ActorData* chfairgroundworker_entrypoint_2()
{
    return &D_80800398_chfairgroundworker;
}
ActorData* chfairgroundworker_entrypoint_3()
{
    return &D_808003E0_chfairgroundworker;
}
void func_80800030_chfairgroundworker(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 0.85f);
    func_8010A3E8(arg0, 0.7f);
    arg0->unk94_16 = 1;
}

void func_80800098_chfairgroundworker(Actor* arg0)
{
    _sucoaster_entrypoint_2(arg0);
    if (arg0->unk7C_12) {
        _chbadshad_entrypoint_3(arg0, arg0->position, 3, arg0->scale * 1.5294117f, D_80800428_chfairgroundworker);
    }
}

s32 func_808000FC_chfairgroundworker(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 0xB6) {
        func_8080013C_chfairgroundworker(arg0);
    }
    return _sucoaster_entrypoint_21(arg0, msg, arg2);
}

void func_8080013C_chfairgroundworker(Actor* arg0)
{
    s32 i;
    f32 vec[3];
    f32 pos[3];
    s32 sp50;

    ml_vec3f_copy(pos, arg0->position);
    ml_translateAngleDist(pos, arg0->rotation[1], arg0->scale * 300.0f);
    sp50 = func_800B53A4(5);
    for (i = 0; i < 5; i++) {
        ml_vec3f_getVecFromYaw(vec, i * 72.0f, 5.0f);
        ml_vec3f_add(vec, pos);
        func_800BABB8(sp50, vec, pos, 1.0f, D_80800430_chfairgroundworker);
    }
}
