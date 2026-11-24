#include "ch/digger/ground.h"

void func_808000C4_chdiggerground(Actor* arg0);
void func_80800214_chdiggerground(Actor* arg0);

extern void _sucoaster_entrypoint_1();
extern void _sucoasterhit_entrypoint_0();

void func_8080000C_chdiggerground(Actor* arg0);
void func_808001C8_chdiggerground(Actor* arg0, GraphicsBuffers* arg1);
void func_80800070_chdiggerground(Actor* arg0);
s32 func_80800168_chdiggerground(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800370_chdiggerground[38] = {
    0x0,        0x0,       0x40B00000, 0x1E70001, 0x40B00000, 0x1E70001, 0x3FC00000, 0x1E60001,
    0x3F800000, 0x1E80001, 0x3FC00000, 0x1E60001, 0x3FC00000, 0x1E60001, 0x3F800000, 0x1E90002,
    0x3F800000, 0x1E80001, 0x3F800000, 0x3DF0002, 0x3F800000, 0x1E80001, 0x3F000000, 0x3E00002,
    0x3F8CCCCD, 0x1EA0002, 0x3F8CCCCD, 0x1EA0084, 0x40B00000, 0x1E70001, 0x3FC00000, 0x1E60020,
    0x0,        0x0,       0x40B00000, 0x1E70001, 0x3F800000, 0x1E80001};
ActorData D_80800408_chdiggerground = {418, 305, 0x671, 4, D_80800370_chdiggerground, func_8080000C_chdiggerground, func_80105834,
    func_808001C8_chdiggerground, 0xBB8, 0, 1.0f, 0, 0, {{17157, 800}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_80800070_chdiggerground, func_80107C2C,
    {{-31694, 20511}}, func_80800168_chdiggerground, -32750, 17744};
s32 D_80800450_chdiggerground[12] = {0x1D09E8, 0x2B0099, 0xCC0022, 0x4C0066, 0x190026, 0x150000, 0x800027, 0xFF9CFF9C,
    0x640064, 0x2D00E1, 0x12C011A, 0};

ActorData* chdiggerground_entrypoint_0()
{
    return &D_80800408_chdiggerground;
}

void func_8080000C_chdiggerground(Actor* arg0)
{
    if (arg0->unk64_20) {
        if (actor_getAdditionalMem(arg0, 0) == NULL) {
            func_808000C4_chdiggerground(arg0);
            event_sendToActor(arg0, 0x95, 0);
        }
        _sucoaster_entrypoint_2(arg0);
    }
}

void func_80800070_chdiggerground(Actor* arg0)
{
    if (arg0->unk6C_21) {
        func_80101FDC(arg0, 1);
        func_808000C4_chdiggerground(arg0);
        arg0->unk64_20 = 1;
    }
    func_8010A3E8(arg0, 0.75f);
}

void func_808000C4_chdiggerground(Actor* arg0)
{
    _subaddieDll_entrypoint_1(arg0);
    if (_sucoaster_entrypoint_0(arg0, 0)) {
        _sucoaster_entrypoint_10(arg0, rand_percentChance(0.65f) ? 3 : 2);
        if (!arg0->unk6C_21) {
            arg0->unk6C_0 = func_800D9058(1.5f);
        }
        arg0->unk64_24 = 1;
        actor_enableCollision(arg0);
    }
}

s32 func_80800168_chdiggerground(Actor* arg0, s32 msg, s32 arg2)
{
    if (actor_getAdditionalMem(arg0, 0) == NULL) {
        return FALSE;
    }
    if (msg == 0xB6) {
        func_80800214_chdiggerground(arg0);
    }
    return _sucoaster_entrypoint_21(arg0, msg, arg2);
}

void func_808001C8_chdiggerground(Actor* arg0, GraphicsBuffers* arg1)
{
    if (actor_getAdditionalMem(arg0, 0) == NULL) {
        func_80101870(arg0, arg1);
    } else {
        _sucoaster_entrypoint_20(arg0, arg1);
    }
}

void func_80800214_chdiggerground(Actor* arg0)
{
    s32 i;
    f32 pos[3];
    f32 center[3];
    f32 target[3];
    s32 particles;

    ml_vec3f_copy(center, arg0->position);
    ml_translateAngleDist(center, arg0->rotation[1], arg0->scale * 80.0f);
    ml_vec3f_copy(target, center);
    target[1] -= 10.0f;
    particles = func_800B53A4(8);
    for (i = 0; i < 8; i++) {
        ml_vec3f_getVecFromYaw(pos, i * 45.0f, 20.0f);
        ml_vec3f_add(pos, center);
        func_800BABB8(particles, pos, target, 1.0f, D_80800450_chdiggerground);
    }
}
