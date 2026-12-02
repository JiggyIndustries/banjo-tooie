#include "ch/digger/groundgen.h"

void func_80800118_chdiggergroundgen(Actor* arg0);
void func_808002C4_chdiggergroundgen(Actor* arg0);
void func_8080035C_chdiggergroundgen(Actor* arg0);

void func_80800034_chdiggergroundgen(Actor* arg0);
void func_8080000C_chdiggergroundgen(Actor* arg0);
s32 func_808000AC_chdiggergroundgen(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800500_chdiggergroundgen = {MARKER_1A3_DIGGER_GROUND_GEN, PROP_132_DIGGER_GROUND_GEN, 0, 1, NULL, func_80800034_chdiggergroundgen, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 1}}, NULL, NULL, 0x14, 0, func_8080000C_chdiggergroundgen,
    actor_new, {{-32768, 2}}, func_808000AC_chdiggergroundgen, NULL};
s16 D_80800548_chdiggergroundgen[6] = {19, SFX_4BE_DIGGER_GROUND_ALERT, 13, 243, 268, 0};
u8 D_80800554_chdiggergroundgen[12] = {110, 100, 80, 224, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chdiggergroundgen_entrypoint_0(void)
{
    return &D_80800500_chdiggergroundgen;
}

void func_8080000C_chdiggergroundgen(Actor* arg0)
{
    _subaddielink_entrypoint_0(actor_getAdditionalMem(arg0, 0));
}

void func_80800034_chdiggergroundgen(Actor* arg0)
{
    DiggerGroundGenMem* mem = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10)
    {
    case 1:
        if (!_subaddielink_entrypoint_4(&mem->link))
        {
            func_80800118_chdiggergroundgen(arg0);
        }
        break;
    case 2:
        func_8080035C_chdiggergroundgen(arg0);
        break;
    }
}

s32 func_808000AC_chdiggergroundgen(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
    case EVENT_3D_SPAWN_QUEUE_CALL:
        func_808002C4_chdiggergroundgen(arg0);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        _subaddielink_entrypoint_3(&((DiggerGroundGenMem*)actor_getAdditionalMem(arg0, 0))->link);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800118_chdiggergroundgen(Actor* arg0)
{
    f32 pos[3];
    f32 yaw;
    f32 top[3];
    f32 bottom[3];
    f32 hit[3];
    f32 angle;
    f32 dist;
    DiggerGroundGenMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    yaw = func_8010CD28(arg0);
    while (TRUE)
    {
        angle = rand_f() * 360.0f;
        if (func_800F2094(angle, yaw) < 30.0f)
        {
            continue;
        }
        dist = rand_fBounded(300.0f, 500.0f);
        ml_vec3f_copy(pos, arg0->position);
        ml_translateAngleDist(pos, angle, dist);
        if (func_800CC338(pos, arg0->unk70_25 - 1, 0) == -1)
        {
            continue;
        }
        break;
    }
    ml_vec3f_copy(top, pos);
    ml_vec3f_copy(bottom, pos);
    top[1] += 200.0f;
    bottom[1] -= 200.0f;
    mapModel_intersectLine(top, bottom, hit, arg0->unk14);
    pos[1] = bottom[1];
    ml_vec3f_copy(mem->position, pos);
    actor_queueSpawnCall(arg0, 0);
    func_80101FDC(arg0, 2);
    arg0->unk58 = 0.85f;
}

void func_808002C4_chdiggergroundgen(Actor* arg0)
{
    DiggerGroundGenMem* mem;
    Actor* shell;

    mem = actor_getAdditionalMem(arg0, 0);
    shell = spawn_child_actor(PROP_131_DIGGER_GROUND, &arg0);
    func_80102FDC(shell, rand_fBounded(0.8f, 1.2f));
    shell->rotation[1] = func_800F1DF4(arg0->position, mem->position);
    _subaddielink_entrypoint_1(&mem->link, shell->unk0);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800548_chdiggergroundgen);
}

void func_8080035C_chdiggergroundgen(Actor* arg0)
{
    DiggerGroundGenMem* mem;
    Actor* shell;
    s32 done;
    f32 t;

    mem = actor_getAdditionalMem(arg0, 0);
    shell = _subaddielink_entrypoint_4(&mem->link);
    done = timer_reachedZero(&arg0->unk58);
    t = ml_map_f(arg0->unk58, 0.0f, 0.85f, 1.0f, 0.0f);
    ml_vec3f_interpolate(shell->position, arg0->position, mem->position, t);
    shell->position[1] += ml_sin_rad(t * 3.1415927f) * 250.0f;
    func_8008FB10(shell->position, 90.0f, arg0->position[1] - shell->position[1], shell->scale * 100.0f);
    if (done)
    {
        func_800B4470(shell->position, NULL, D_80800554_chdiggergroundgen, 1, 0.8f, 0.0f, 100, 150, 0);
        func_800C4104(SFX_419_BANJO_LANDING_09, 1.0f, 0x6D60, shell->position, 1250.0f, 2500.0f);
        shell->unk64_20 = 1;
        func_80101FDC(arg0, 1);
    }
}
