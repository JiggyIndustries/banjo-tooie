#include "ch/grunty/fireball.h"


void func_80800260_chgruntyfireball(Actor*);
void func_808003D8_chgruntyfireball(Actor*);

void func_80800030_chgruntyfireball(Actor* actor);
void func_8080000C_chgruntyfireball(Actor* actor);
s32 func_80800130_chgruntyfireball(Actor* actor, s32 arg1, s32 arg2);

ActorData D_80800480_chgruntyfireball = {443, 1266, 0x6FB, 1, NULL, func_80800030_chgruntyfireball, func_80102EC0, func_8010A73C,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_8080000C_chgruntyfireball,
    func_80107C2C, {{-32768, 2}}, func_80800130_chgruntyfireball, NULL};
s16 D_808004C8_chgruntyfireball[2] = {19, 1326};
s32 D_808004CC_chgruntyfireball[5] = {0x180001, 0x3E81F40, 0xE00C0, 0xD90166, 0};
s32 D_808004E0_chgruntyfireball[2][3] = {{192, 255, 124}, {255, 255, 255}};
s16 D_808004F8_chgruntyfireball[2] = {19, 1167};
s32 D_808004FC_chgruntyfireball[4] = {0x18000D, 0xF3010C, 0x103E8, 0x1F400000};
f32 D_8080050C_chgruntyfireball = 3.5e+02f;
s32 D_80800510_chgruntyfireball[1] = {0x44098000};
s16 D_80800514_chgruntyfireball[2] = {19, 1169};
s32 D_80800518_chgruntyfireball[3] = {0x180001, 0x3E81770, 0};
s16 D_80800524_chgruntyfireball[2] = {29, 2529};
s32 D_80800528_chgruntyfireball[11] = {0x15000C, 0x990022, 0x1000100, 0x660066, 0x270064,
    0x6400C8, 0xC8002B, 0x59008C, 0x2D00C8, 0x12C011A, 0};
s16 D_80800554_chgruntyfireball[2] = {29, 2529};
s32 D_80800558_chgruntyfireball[12] = {0xE0032, 0x3C0015, 0x190099, 0x220100, 0x1000066,
    0x660027, 0x640064, 0xC800C8, 0x2B0040, 0x59002D, 0xC8012C, 0};
s16 D_80800588_chgruntyfireball[2] = {29, 2489};
s32 D_8080058C_chgruntyfireball[21] = {0x190001, 0x5001B, 0x1310242, 0x2D0009, 0xF000E,
    0xA0014, 0x160600, 0x26FEF4, 0xFF26FF27, 0xE300CD, 0xF70022, 0x1CC0200, 0x400059,
    0x150019, 0x99002B, 0x660080, 0x2F0017, 0x190019, 0, 0xEE, 0};

ActorData* chgruntyfireball_entrypoint_0()
{
    return &D_80800480_chgruntyfireball;
}

void func_8080000C_chgruntyfireball(Actor* actor)
{
    actor->actorData[3] = 0;
    func_80109EEC(actor, 0x40);
}

void func_80800030_chgruntyfireball(Actor* actor)
{
    _subaddieaudioloop_entrypoint_4(actor, actor->position, 1U, D_808004C8_chgruntyfireball);
    switch (actor->unk70_10)
    {
    case 1:
        func_808003D8_chgruntyfireball(actor);
        break;
    case 2:
        if (func_8010B990(actor, 0x400007) & 0x20)
        {
            func_80018820(0, 1.0f, 0.18f);
            func_800E15CC(0, 22.0f, 0.8f);
            func_80800260_chgruntyfireball(actor);
        }
        else
        {
            func_808003D8_chgruntyfireball(actor);
        }
        break;
    }
    if (((s32*)actor->actorData)[3] != 0)
    {
        func_800C8CB8(((s32*)actor->actorData)[3], actor->position);
        func_800C8E84(((s32*)actor->actorData)[3], D_808004E0_chgruntyfireball[func_8001210C(1)]);
    }
}

s32 func_80800130_chgruntyfireball(Actor* actor, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    s32 temp_v0;
    u32* temp_a0;

    switch (arg1)
    {
    case 0xA:
        actor_enableCollision(actor);
        func_80101FDC(actor, 2U);
        func_8010D09C((arg2 >> 0x10) & 0xFFFF, sp34, 0);
        temp_a0 = &actor->actorData[4];
        sp34[1] += 50.0f;
        ml_getdiff_vec3f((f32*)temp_a0, sp34, actor->position);
        ml_vec3f_set_length((f32*)temp_a0, (f32)(arg2 & 0xFFFF));
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808004F8_chgruntyfireball);
        break;
    case 0x40:
        func_80800260_chgruntyfireball(actor);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        temp_v0 = func_800C8A98();
        actor->actorData[3] = temp_v0;
        func_800C8CB8(temp_v0, actor->position);
        func_800C8D4C(actor->actorData[3], &D_8080050C_chgruntyfireball);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800260_chgruntyfireball(Actor* actor)
{
    f32 sp7C[3];
    f32 sp70[3];
    Emitter *temp_s5;
    s32 var_s1;

    actor_disableCollision(actor);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800514_chgruntyfireball);
    ml_vec3f_copy(sp7C, actor->position);
    sp7C[1] += -10.0f;
    temp_s5 = func_800B53A4(0xA);
    for (var_s1 = 0; var_s1 < 0xA; var_s1++)
    {
        ml_vec3f_getVecFromYaw(sp70, (f32)var_s1 * 36.0f, rand_fBounded(60.0f, 80.0f));
        ml_vec3f_add(sp70, actor->position);
        func_800BABB8(temp_s5, sp70, sp7C, 1.0f, D_80800524_chgruntyfireball);
    }
    if (((s32*)actor->actorData)[3] != 0)
    {
        ((s32*)actor->actorData)[3] = _chlightfader_entrypoint_1(((s32*)actor->actorData)[3], 1.5f, 2);
    }
    actor_mark_delete(actor);
}

void func_808003D8_chgruntyfireball(Actor* actor)
{
    f32 sp2C[3];
    func_800BBCB8(actor->position, actor->position, 1.0f, 1, D_80800588_chgruntyfireball);
    ml_vec3f_copy(sp2C, &actor->actorData[4]);
    ml_vec3f_set_length(sp2C, 100.0f);
    ml_vec3f_apply_scale(sp2C, -1.0f);
    ml_vec3f_add(sp2C, actor->position);
    func_800BBCB8(sp2C, actor->position, 0.8f, 1, D_80800554_chgruntyfireball);
}
