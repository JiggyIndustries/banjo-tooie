#include "ch/icywind.h"

void func_808001AC_chicywind(Actor*);

void func_80800044_chicywind(Actor* arg0);
void func_8080000C_chicywind(Actor* arg0);

ActorData D_80800300_chicywind = {MARKER_33E_ICY_WIND, PROP_3AF_ICY_WIND, 0, 1, NULL, func_80800044_chicywind, func_80105834, func_8010A730, 0x7D0,
    0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chicywind, actor_new,
    {{-32768, 1538}}, NULL, NULL};
s16 D_80800348_chicywind[8] = {19, SFX_4A3_WIND_LOOP, 14, 358, 460, 51, 24, 0};
s16 D_80800358_chicywind[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 45, 1600, 1800, 14, 15, 20, 34, 307, 358, 1024, 1280, 21, 0, 153, 43, 256, 384, 39,
    -200, -200, 200, 200, 50, 0, 0, 0
};

ActorData* chicywind_entrypoint_0(void)
{
    return &D_80800300_chicywind;
}

void func_8080000C_chicywind(Actor* arg0)
{
    if (collectable_isCollected(0x21U, TYPE_0_JINJO) != 0)
    {
        actor_mark_delete(arg0);
    }
}

void func_80800044_chicywind(Actor* arg0)
{
    int temp = arg0->unk70_10 == 2;
    f32 sp30[3];
    if ((temp != 0) || ((temp == 0) && (arg0->unk5F != 0)))
    {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, temp, D_80800348_chicywind);
    }
    if (collectable_isCollected(0x21U, TYPE_0_JINJO) != 0)
    {
        actor_mark_delete(arg0);
        return;
    }
    switch (arg0->unk70_10)
    {
    case 1:
        if (func_8010C9B0(arg0->position, 0x3E8U) != 0)
        {
            func_80101FDC(arg0, 2U);
            arg0->unk58 = rand_fBounded(0.15f, 0.2f);
            return;
        }
        return;
    case 2:
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            ml_vec3f_copy(sp30, arg0->position);
            ml_translateAngleDist(sp30, arg0->rotation[1], -200.0f);
            func_800BBCB8(arg0->position, sp30, 1.0f, 1, D_80800358_chicywind);
            arg0->unk58 = rand_fBounded(0.15f, 0.2f);
        }
        func_808001AC_chicywind(arg0);
        if (func_8010C9B0(arg0->position, 0x708U) == 0)
        {
            func_80101FDC(arg0, 1U);
        }
        break;
    }
}

void func_808001AC_chicywind(Actor* arg0)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 var_f2;
    f32 sp38;
    f32 sp34;
    u32 characterIndex;

    characterIndex = character_getActiveIndex();
    switch (character_getTransform(characterIndex))
    {
    default:
        sp34 = 0.85f;
        break;
    case TRANSFORM_B_KAZOOIE:
    case TRANSFORM_11_CLOCKWORK:
        sp34 = 0.65f;
        break;
    case TRANSFORM_2_SNOWBALL:
        sp34 = ml_map_f(character_getCurrentHealth(characterIndex), 1.0f, character_getMaxHealth(characterIndex), 0.6f, 1.0f);
        break;
    }
    character_getCoords(characterIndex, sp40);
    sp38 = ml_map_f(ml_vec3f_distance(sp40, arg0->position), 1000.0f, 1800.0f, 1200.0f, 300.0f) * (1.0f / sp34);
    ml_vec3f_getVecFromYaw(sp4C, func_800F1DF4(arg0->position, sp40), sp38);
    func_800F48BC(characterIndex, sp4C);
}
