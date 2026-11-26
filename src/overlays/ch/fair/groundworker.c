#include "ch/fair/groundworker.h"
#include "core2/1EE06E0.h"

void func_8080013C_chfairgroundworker(Actor* arg0);

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_80800098_chfairgroundworker(Actor* arg0);
void func_80800030_chfairgroundworker(Actor* arg0);
s32 func_808000FC_chfairgroundworker(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800270_chfairgroundworker[19] = {
    {0.0f, 0, 0},
    {10.6f, 249, 1},
    {10.6f, 249, 1},
    {1.33f, 222, 1},
    {0.7f, 248, 1},
    {1.33f, 222, 1},
    {1.33f, 222, 1},
    {1.36f, 223, 2},
    {0.7f, 248, 1},
    {1.67f, 0x428, 2},
    {0.7f, 248, 1},
    {1.16f, 0x427, 2},
    {1.68f, 247, 2},
    {1.68f, 247, 132},
    {10.6f, 249, 1},
    {1.33f, 222, 32},
    {0.0f, 0, 0},
    {10.6f, 249, 1},
    {0.7f, 248, 1},
};
ActorData D_80800308_chfairgroundworker = {400, 807, 0x6B1, 1, D_80800270_chfairgroundworker, func_80800098_chfairgroundworker,
    func_80105834, _sucoaster_entrypoint_20, 0xBB8, 0, 0.0f, 0, 0, {{17157, 809}},
    _sucoaster_entrypoint_1, _sucoasterhit_entrypoint_0, 0, 0, func_80800030_chfairgroundworker,
    func_80107C2C, {{-31694, 20509}}, func_808000FC_chfairgroundworker, D_80124550};
ActorData D_80800350_chfairgroundworker = {400, 808, 0x6B3, 1, D_80800270_chfairgroundworker, func_80800098_chfairgroundworker,
    func_80105834, _sucoaster_entrypoint_20, 0xBB8, 0, 0.0f, 0, 0, {{17157, 809}},
    _sucoaster_entrypoint_1, _sucoasterhit_entrypoint_0, 0, 0, func_80800030_chfairgroundworker,
    func_80107C2C, {{-31694, 20509}}, func_808000FC_chfairgroundworker, D_80124550};
ActorData D_80800398_chfairgroundworker = {400, 809, 0x6B2, 1, D_80800270_chfairgroundworker, func_80800098_chfairgroundworker,
    func_80105834, _sucoaster_entrypoint_20, 0xBB8, 0, 0.0f, 0, 0, {{17157, 809}},
    _sucoaster_entrypoint_1, _sucoasterhit_entrypoint_0, 0, 0, func_80800030_chfairgroundworker,
    func_80107C2C, {{-31694, 20509}}, func_808000FC_chfairgroundworker, D_80124550};
ActorData D_808003E0_chfairgroundworker = {400, 810, 0x6B4, 1, D_80800270_chfairgroundworker, func_80800098_chfairgroundworker,
    func_80105834, _sucoaster_entrypoint_20, 0xBB8, 0, 0.0f, 0, 0, {{17157, 809}},
    _sucoaster_entrypoint_1, _sucoasterhit_entrypoint_0, 0, 0, func_80800030_chfairgroundworker,
    func_80107C2C, {{-31694, 20509}}, func_808000FC_chfairgroundworker, D_80124550};
s16 D_80800428_chfairgroundworker[4] = {12, 13, -1, 0};
s16 D_80800430_chfairgroundworker[32] = {
    29, 2525, 43, 153, 204, 34, 76, 102, 256, 307, 21, 0, 102, 39, -100, -100, 100, 100, 25, 0, 7,
    50, 0, 45, 150, 250, 32, -8537, 29120, 282, 0, 0
};

ActorData* chfairgroundworker_entrypoint_0(void)
{
    return &D_80800308_chfairgroundworker;
}
ActorData* chfairgroundworker_entrypoint_1(void)
{
    return &D_80800350_chfairgroundworker;
}
ActorData* chfairgroundworker_entrypoint_2(void)
{
    return &D_80800398_chfairgroundworker;
}
ActorData* chfairgroundworker_entrypoint_3(void)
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
    Emitter *sp50;

    ml_vec3f_copy(pos, arg0->position);
    ml_translateAngleDist(pos, arg0->rotation[1], arg0->scale * 300.0f);
    sp50 = func_800B53A4(5);
    for (i = 0; i < 5; i++) {
        ml_vec3f_getVecFromYaw(vec, i * 72.0f, 5.0f);
        ml_vec3f_add(vec, pos);
        func_800BABB8(sp50, vec, pos, 1.0f, D_80800430_chfairgroundworker);
    }
}
