#include "ch/floorbubbles.h"

void func_80800000_chfloorbubbles(Actor* arg0);
void func_80800244_chfloorbubbles(s32 arg0);
void func_8080010C_chfloorbubbles(Actor* arg0);

s32 D_80800270_chfloorbubbles[23] = {0x1D09D9, 0x161004, 0x2C0000, 0x320000, 70, 27, 0x9600C8, 0x70001, 0x150000, 0xCC002B,
    0x1800280, 0xAFFF4, 0xFF9CFFF4, 0xC0000, 0xC0020, -257, 0x22001E, 0x260014, 0x19002F,
    0x400040, 0, 0x190000, 0x330000};
ActorData D_808002CC_chfloorbubbles = {527, 687, 0x674, 1, NULL, func_80800000_chfloorbubbles, func_80105834, func_8010A730,
    0x9C4, 0, 0.0f, 0, 0, {{0, 0}}, func_80800244_chfloorbubbles, NULL, 0x78, 0,
    func_8080010C_chfloorbubbles, func_80107C2C, {{-32768, 1538}}, NULL, 0, 0};

/* additional mem 0 holds 10 bubble spawn points on the floor; actorData[1] is the floor height */
void func_80800000_chfloorbubbles(Actor* arg0)
{
    f32 (*points)[3];
    s32 count;
    s32 emitter;

    points = actor_getAdditionalMem(arg0, 0);
    if (rand_f() < 0.1f) {
        count = rand_iBounded(0, 5);
        emitter = func_800B53A4(count);
        func_800BABB8(emitter, points[arg0->unk6C_0], NULL, 1.0f, D_80800270_chfloorbubbles);
        func_800BA568(emitter, ((f32*)arg0->actorData)[1]);
        func_800BA22C(emitter, count);
        if (rand_f() < 0.75f) {
            arg0->unk6C_0 = rand_iBounded(0, 10);
        }
    }
}

void func_8080010C_chfloorbubbles(Actor* arg0)
{
    f32 (*points)[3];
    s32 i;
    f32 yaw;

    points = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 10; i++) {
        yaw = rand_fBounded(0.0f, 359.0f);
        ml_vec3f_getVecFromYaw(points[i], yaw, rand_fBounded(0.0f, (s32)(arg0->unk74_7 * 10)));
        ml_vec3f_add(points[i], arg0->position);
        _subaddie3d_entrypoint_0(points[i], 100.0f, -100.0f, &points[i][1]);
    }
    _subaddie3d_entrypoint_1(arg0->position, 500.0f, 0.0f, &((f32*)arg0->actorData)[1]);
}

void func_80800244_chfloorbubbles(s32 arg0) 
{
}
ActorData* chfloorbubbles_entrypoint_0()
{
    return &D_808002CC_chfloorbubbles;
}
