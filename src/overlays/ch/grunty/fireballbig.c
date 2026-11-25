#include "ch/grunty/fireballbig.h"

void func_8080034C_chgruntyfireballbig(Actor* actor);
void func_808004C4_chgruntyfireballbig(Actor* actor);
void func_80800590_chgruntyfireballbig(Actor* actor);

void func_80800030_chgruntyfireballbig(Actor* actor);
void func_8080000C_chgruntyfireballbig(Actor* actor);
s32 func_808001B4_chgruntyfireballbig(Actor* actor, s32 arg1, s32 arg2);

ActorData D_80800680_chgruntyfireballbig = {688, 1270, 0x6FB, 1, NULL, func_80800030_chgruntyfireballbig, func_80102EC0, func_8010A73C,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_8080000C_chgruntyfireballbig,
    func_80107C2C, {{-32768, 2}}, func_808001B4_chgruntyfireballbig, NULL};
s16 D_808006C8_chgruntyfireballbig[2] = {19, 1326};
s32 D_808006CC_chgruntyfireballbig[5] = {0x180001, 0x3E81F40, 0xE00D9, 0xF30166, 0};
s32 D_808006E0_chgruntyfireballbig[2][3] = {{255, 96, 255}, {255, 255, 255}};
s16 D_808006F8_chgruntyfireballbig[2] = {19, 1168};
s32 D_808006FC_chgruntyfireballbig[4] = {0xD00F3, 0x10C0018, 0x103E8, 0x1F400000};
f32 D_8080070C_chgruntyfireballbig = 3.5e+02f;
s32 D_80800710_chgruntyfireballbig[1] = {0x44098000};
s16 D_80800714_chgruntyfireballbig[2] = {19, 1169};
s32 D_80800718_chgruntyfireballbig[3] = {0x180001, 0x3E81770, 0};
s16 D_80800724_chgruntyfireballbig[2] = {29, 2537};
s32 D_80800728_chgruntyfireballbig[11] = {0x15000C, 0x990022, 0x1000100, 0x660066,
    0x270064, 0x6400C8, 0xC8002B, 0x59008C, 0x2D00C8, 0x12C011A, 0};
s16 D_80800754_chgruntyfireballbig[2] = {29, 2537};
s32 D_80800758_chgruntyfireballbig[12] = {0xE0032, 0x3C0015, 0x190099, 0x220100,
    0x1000066, 0x660027, 0x640064, 0xC800C8, 0x2B0040, 0x59002D, 0xC8012C, 0};
s16 D_80800788_chgruntyfireballbig[2] = {29, 2492};
s32 D_8080078C_chgruntyfireballbig[21] = {0x190001, 0x5001B, 0x1310242, 0x2D0009,
    0xF000E, 0xA0014, 0x160600, 0x26FEF4, 0xFF26FF27, 0xE300CD, 0xF70022, 0x1CC0200,
    0x400059, 0x150019, 0x99002B, 0x660080, 0x2F0017, 0x190019, 0, 0xEE, 0};

ActorData* chgruntyfireballbig_entrypoint_0()
{
    return &D_80800680_chgruntyfireballbig;
}

void func_8080000C_chgruntyfireballbig(Actor* actor)
{
    actor->actorData[3] = 0;
    func_80109EEC(actor, 0x40);
}

void func_80800030_chgruntyfireballbig(Actor* actor)
{
    f32 sp2C;

    _subaddieaudioloop_entrypoint_4(actor, actor->position, 1U, D_808006C8_chgruntyfireballbig);
    switch (actor->unk70_10)
    {
    case 1:
        func_808004C4_chgruntyfireballbig(actor);
        break;
    case 2:
        func_80800590_chgruntyfireballbig(actor);
        if (func_8010B990(actor, 0x400007) & 0x20)
        {
            func_80018820(0, 1.2f, 0.22f);
            func_800E15CC(0, 24.0f, 0.84f);
            func_8080034C_chgruntyfireballbig(actor);
        }
        else
        {
            func_808004C4_chgruntyfireballbig(actor);
        }
        break;
    case 3:
        sp2C = time_getDelta();
        func_808004C4_chgruntyfireballbig(actor);
        actor->position[1] -= ((f32*)actor->actorData)[2] * sp2C;
        ((f32*)actor->actorData)[2] = ((f32*)actor->actorData)[2] + (800.0f * sp2C);
        if (actor->position[1] <= ((f32*)actor->actorData)[1])
        {
            actor_mark_delete(actor);
        }
        break;
    }
    if (((s32*)actor->actorData)[3] != 0)
    {
        func_800C8CB8(((s32*)actor->actorData)[3], actor->position);
        func_800C8E84(((s32*)actor->actorData)[3], D_808006E0_chgruntyfireballbig[func_8001210C(1)]);
    }
}

s32 func_808001B4_chgruntyfireballbig(Actor* actor, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    u32* temp_a0;

    switch (arg1)
    {
    case 0xA:
        actor->unk6C_0 = (arg2 >> 0x10) & 0xFFFF;
        ((f32*)actor->actorData)[0] = func_80101068();
        actor_enableCollision(actor);
        func_80101FDC(actor, 2U);
        character_getCoords(actor->unk6C_0, sp34);
        temp_a0 = &actor->actorData[4];
        sp34[1] += 50.0f;
        ml_getdiff_vec3f((f32*)temp_a0, sp34, actor->position);
        ml_vec3f_set_length((f32*)temp_a0, (f32)(arg2 & 0xFFFF));
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808006F8_chgruntyfireballbig);
        break;
    case 0x40:
        func_8080034C_chgruntyfireballbig(actor);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        actor->actorData[3] = func_800C8A98();
        func_800C8CB8(actor->actorData[3], actor->position);
        func_800C8D4C(actor->actorData[3], &D_8080070C_chgruntyfireballbig);
        break;
    case 0x9B:
        func_80101FDC(actor, 3U);
        ((f32*)actor->actorData)[1] = arg2;
        ((f32*)actor->actorData)[2] = -150.0f;
        if (((s32*)actor->actorData)[3] != 0)
        {
            actor->actorData[3] = _chlightfader_entrypoint_1(((s32*)actor->actorData)[3], 1.5f, 2);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_8080034C_chgruntyfireballbig(Actor* actor)
{
    f32 sp7C[3];
    f32 sp70[3];
    Emitter *temp_s5;
    s32 var_s1;
    actor_disableCollision(actor);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800714_chgruntyfireballbig);
    ml_vec3f_copy(sp7C, actor->position);
    sp7C[1] += -10.0f;
    temp_s5 = func_800B53A4(0xA);
    for (var_s1 = 0; var_s1 < 0xA; var_s1++)
    {
        ml_vec3f_getVecFromYaw(sp70, (f32)var_s1 * 36.0f, rand_fBounded(60.0f, 80.0f));
        ml_vec3f_add(sp70, actor->position);
        func_800BABB8(temp_s5, sp70, sp7C, 1.0f, D_80800724_chgruntyfireballbig);
    }

    if (((s32*)actor->actorData)[3])
    {
        ((s32*)actor->actorData)[3] = _chlightfader_entrypoint_1(((s32*)actor->actorData)[3], 1.5f, 2);
    }
    actor_mark_delete(actor);
}

void func_808004C4_chgruntyfireballbig(Actor* actor)
{
    f32 sp2C[3];

    func_800BBCB8(actor->position, actor->position, actor->scale * 1.2f, 1, D_80800788_chgruntyfireballbig);
    ml_vec3f_copy(sp2C, &actor->actorData[4]);
    ml_vec3f_set_length(sp2C, 100.0f);
    ml_vec3f_apply_scale(sp2C, -1.0f);
    ml_vec3f_add(sp2C, actor->position);
    func_800BBCB8(sp2C, actor->position, actor->scale * 0.8f, 1, D_80800754_chgruntyfireballbig);
}

void func_80800590_chgruntyfireballbig(Actor* actor)
{
    f32 sp3C[3];
    f32 sp34[2];
    s32 pad;

    if (!(actor->unk64_20) && (func_800F6438(actor->unk6C_0) != 0))
    {
        character_getCoords(actor->unk6C_0, sp3C);
        sp3C[1] += 50.0f;
        if (ml_vec3f_distance_sq(actor->position, sp3C) < (((f32*)actor->actorData)[0] * ((f32*)actor->actorData)[0]))
        {
            actor->unk64_20 = 1;
            return;
        }
        func_800F18FC(actor->position, sp3C, sp34);
        func_800EEBF0(&actor->actorData[4], sp34, ml_vec3f_magnitude(&actor->actorData[4]));
    }
}
