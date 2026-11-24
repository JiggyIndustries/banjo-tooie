#include "su/eggmove.h"

typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    f32 unk10;
    u8 pad14[0x20];
    s32 unk34;
} EggMoveData;

void func_80800000_sueggmove(Actor* arg0, f32* position, f32* next)
{
    f32 dt;
    f32 delta[3];
    f32 min;

    dt = time_getDelta();
    ((f32*)arg0->actorData)[5] += ((f32*)arg0->actorData)[7] * dt;
    min = arg0->unk54 * dt;
    if (((f32*)arg0->actorData)[5] < min) {
        ((f32*)arg0->actorData)[5] = min;
    }
    ml_getScaledVec3f(delta, (f32*)&arg0->actorData[4], dt);
    ml_vec3f_sum(next, position, delta);
}

void sueggmove_entrypoint_0(Unk80132ED0* arg0, Unk80132ED0* marker)
{
    func_80106790(marker)->unk3C = arg0;
    if (marker) {}
}

Unk80132ED0* sueggmove_entrypoint_1(Unk80132ED0* marker)
{
    return func_80106790(marker)->unk3C;
}

s32 sueggmove_entrypoint_2(Unk80132ED0* marker)
{
    EggMoveData* move;

    move = actor_getAdditionalMem(func_80106790(marker), 0);
    return move->unk34;
}

void func_80800108_sueggmove(EggMoveData* move)
{
    if (!move->unkD) {
        move->unkC = 1;
        move->unkD = 8;
    }
}

void func_8080012C_sueggmove(Actor* arg0)
{
    EggMoveData* move;
    f32 normal[3];
    f32 next[3];
    s32* hit;

    move = actor_getAdditionalMem(arg0, 0);
    move->unkC = 0;
    func_80800000_sueggmove(arg0, arg0->position, next);
    func_800EA600(_sueggmove_entrypoint_0, arg0->unk0);
    hit = func_800FAB50(arg0->position, next, normal, 0x24200A0, 15.0f);
    func_800EA614();
    if (hit != NULL) {
        if (!move->unkE) {
            ml_vec3f_clear((f32*)&arg0->actorData[4]);
            func_800F1988(normal, &arg0->rotation[0], &arg0->rotation[1]);
            arg0->rotation[0] = ml_normalizeAngle_f(arg0->rotation[0] - 90.0f);
        } else {
            func_800F059C((f32*)&arg0->actorData[4], (f32*)&arg0->actorData[4], normal);
            ((f32*)arg0->actorData)[5] = ml_max_f(((f32*)arg0->actorData)[5], 250.0f);
            func_80800108_sueggmove(move);
        }
        move->unk34 = hit[2];
    }
    ml_vec3f_copy(arg0->position, next);
    move->unk10 = -9000.0f;
}

s32 sueggmove_entrypoint_3(Actor* arg0)
{
    EggMoveData* move;

    move = actor_getAdditionalMem(arg0, 0);
    return move->unkC;
}

void sueggmove_entrypoint_4(Actor* arg0)
{
    EggMoveData* move;

    move = actor_getAdditionalMem(arg0, 0);
    arg0->unk54 = 0.0f;
    ((f32*)arg0->actorData)[7] = 0.0f;
    ml_vec3f_clear((f32*)&arg0->actorData[0]);
    move->unkC = 0;
    move->unkE = 0;
    move->unkF = 0;
    move->unkD = 0;
    sueggmove_entrypoint_8(arg0, 1);
}

void sueggmove_entrypoint_5(Actor* arg0, s32 arg1)
{
    EggMoveData* move;

    move = actor_getAdditionalMem(arg0, 0);
    move->unkE = arg1;
}

void sueggmove_entrypoint_6(Actor* arg0, f32 arg1, f32 arg2)
{
    ((f32*)arg0->actorData)[7] = arg1;
    arg0->unk54 = arg2;
}

void sueggmove_entrypoint_7(Actor* arg0, f32* velocity)
{
    ml_vec3f_copy((f32*)&arg0->actorData[4], velocity);
}

void sueggmove_entrypoint_8(Actor* arg0, s32 arg1)
{
    EggMoveData* move;

    move = actor_getAdditionalMem(arg0, 0);
    move->unkF = arg1;
}

void sueggmove_entrypoint_9(Actor* arg0)
{
    EggMoveData* move;
    f32 prev[3];

    move = actor_getAdditionalMem(arg0, 0);
    if (move->unkD) {
        move->unkD--;
    }
    ml_vec3f_copy(prev, arg0->position);
    if (move->unkF == 1) {
        func_8080012C_sueggmove(arg0);
    }
    ml_getdiff_vec3f((f32*)&arg0->actorData[0], arg0->position, prev);
}

s32* sueggmove_entrypoint_10(f32* arg0, f32* arg1)
{
    f32 normal[3];

    return func_800FAB50(arg0, arg1, normal, 0x24200A0, 15.0f);
}
