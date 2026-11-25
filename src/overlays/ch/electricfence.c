#include "ch/electricfence.h"

void func_80800060_chelectricfence(Actor* arg0);
void func_8080000C_chelectricfence(Actor* arg0);
s32 func_8080010C_chelectricfence(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_808004C0_chelectricfence = {817, 979, 0x79D, 1, NULL, func_80800060_chelectricfence, func_80105834, func_80101870,
    0x1770, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_8080000C_chelectricfence,
    func_80107C2C, {{-32768, 8192}}, func_8080010C_chelectricfence, NULL};
s16 D_80800508_chelectricfence[10] = {19, 1463, 14, 243, 268, 25, 22, 18000, 0, 0};
s16 D_8080051C_chelectricfence[2] = {29, 2509};
static u32 D_8080051C_chelectricfence_rest[14] = {
    0x1BFC18,  0xFCE0002D, 0x12C0190, 0xE0014,  0x140016, 0x11000018, 0x1,
    0xA000F00, 0x220040,   0x590019,  0x330015, 0xCC,     0x2B0119,   0x14C0000};
s16 D_80800558_chelectricfence[2] = {29, 2525};
static u32 D_80800558_chelectricfence_rest[12] = {0x2D000A,   0x1E000E, 0x140014,  0x20C0C0,
                                                  0xC0C00016, 0x80022,  0xCC0100,  0x1330166,
                                                  0x150000,   0x99002B, 0x119014C, 0x0};
s16 D_8080058C_chelectricfence[2] = {19, 1200};
static u32 D_8080058C_chelectricfence_rest[2] = {0xA014C, 0x180000};
u32 D_80800598_chelectricfence[3] = {0xE0, 0xE0, 0xFF};
s16 D_808005A4_chelectricfence[30] = {
    52, 29, 2509, 22, 4608, 24, 0, 4, 7680, 8960, 34, 64, 89, 25, 51, 21, 25, 230, 1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0
};

ActorData* chelectricfence_entrypoint_0()
{
    return &D_808004C0_chelectricfence;
}

void func_8080000C_chelectricfence(Actor* arg0)
{
    if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL)
    {
        func_8010A624(arg0);
        actor_disableCollision(arg0);
    }
    func_80104004(arg0, (f32*)&arg0->actorData[0], (f32*)&arg0->actorData[4]);
}

void func_80800060_chelectricfence(Actor* arg0)
{
    if (timer_reachedZero(&arg0->unk58))
    {
        actor_enableCollision(arg0);
    }
    _subaddieaudioloop_entrypoint_5(arg0, arg0->position, arg0->unk70_10 == 1, -1, D_80800508_chelectricfence);
    if (arg0->unk70_10 == 1 && arg0->unk7C_12 && rand_percentChance(0.2f))
    {
        chelectricfence_entrypoint_2(arg0, (f32*)&arg0->actorData[0], (f32*)&arg0->actorData[4]);
    }
}

s32 func_8080010C_chelectricfence(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];
    Unk80132ED0* marker;

    switch (arg1)
    {
    case 0x3F:
        marker = *(Unk80132ED0**)&arg2;
        func_800EC75C(marker, sp2C);
        chelectricfence_entrypoint_1(arg0, sp2C);
        arg0->unk58 = 0.2f;
        actor_disableCollision(arg0);
        if (marker->unk24_22 == 0)
        {
            return 1;
        }
        break;
    case EVENT_95_ACTOR_SPAWNED:
        actor_setCollision(arg0, func_800F6438(character_getActiveIndex()) && !character_includedInTransformMask(character_getActiveIndex(), 0x8000));
        break;
    default:
        return 0;
    }
    return 1;
}

void chelectricfence_entrypoint_1(Actor* arg0, f32* arg1)
{
    s32 light;

    func_800BBCB8(arg1, arg1, 1.0f, 3, D_80800558_chelectricfence);
    func_800BBCB8(arg1, arg1, 1.0f, 0xC, D_8080051C_chelectricfence);
    _subaddieaudioquick_entrypoint_2(arg0, arg1, D_8080058C_chelectricfence);
    light = func_800C8A98();
    func_800C8CB8(light, arg1);
    func_800C8E84(light, D_80800598_chelectricfence);
    func_800C8E54(light, 300.0f, 600.0f);
    _chlightfader_entrypoint_1(light, 0.8f, 5);
}

void chelectricfence_entrypoint_2(Actor* arg0, f32* arg1, f32* arg2)
{
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 z;
    s32 particle;
    f32 scale;

    if (rand_percentChance(0.5f))
    {
        z = arg1[2];
    }
    else
    {
        z = arg2[2];
    }
    ml_vec3f_assign_value(sp5C, rand_fBounded(arg1[0], arg2[0]), rand_fBounded(arg1[1], arg2[1]), z);
    ml_vec3f_assign_value(sp50, rand_fBounded(arg1[0], arg2[0]), rand_fBounded(arg1[1], arg2[1]), z);
    func_800EF934(sp5C, sp5C, arg0->rotation[1]);
    ml_vec3f_add(sp5C, arg0->position);
    func_800EF934(sp50, sp50, arg0->rotation[1]);
    ml_vec3f_add(sp50, arg0->position);
    ml_getdiff_vec3f(sp44, sp50, sp5C);
    ml_vec3f_set_length(sp44, 400.0f);
    scale = ml_vec3f_distance(sp50, sp5C) / 500.0f;
    particle = func_800B5BE4(0x12);
    func_800BABB8(particle, sp5C, NULL, 1.8f, D_808005A4_chelectricfence);
    func_800BA930(particle, sp44[0], sp44[1], sp44[2], sp44[0], sp44[1], sp44[2]);
    func_800BA8F8(particle, scale, scale);
    func_800BA22C(particle, 1);
}
