#include "ch/electricfence.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ f32 unk10[3];
} ElectricfenceData;

#define ELECTRICFENCE_DATA(a) ((ElectricfenceData *) (a)->actorData)

void func_80800060_chelectricfence(Actor* arg0);
void func_8080000C_chelectricfence(Actor* arg0);
s32 func_8080010C_chelectricfence(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_808004C0_chelectricfence = {MARKER_331_ELECTRIC_BARRIER, PROP_3D3_ELECTRIC_FENCE, ASSET_79D_MODEL_WW_ELECTRIC_FENCE, 1, NULL, func_80800060_chelectricfence, func_80105834, actor_draw,
    0x1770, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_8080000C_chelectricfence,
    actor_new, {{-32768, 8192}}, func_8080010C_chelectricfence, NULL};
s16 D_80800508_chelectricfence[10] = {19, SFX_5B7_FORCE_FIELD_LOOP, 14, 243, 268, 25, 22, 18000, 0, 0};
s16 D_8080051C_chelectricfence[30] = {
    29, ASSET_9CD_SPRITE_ELECTRICITY, 27, -1000, -800, 45, 300, 400, 14, 20, 20, 22, 4352, 24, 0, 1, 2560, 3840, 34, 64, 89,
    25, 51, 21, 0, 204, 43, 281, 332, 0
};
s16 D_80800558_chelectricfence[26] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 45, 10, 30, 14, 20, 20, 32, -16192, -16192, 22, 8, 34, 204, 256, 307, 358, 21, 0, 153,
    43, 281, 332, 0, 0
};
s16 D_8080058C_chelectricfence[6] = {19, SFX_4B0_XMAS_LIGHTS_FLICKERING, 10, 332, 24, 0};
s32 D_80800598_chelectricfence[3] = {0xE0, 0xE0, 0xFF};
s16 D_808005A4_chelectricfence[30] = {
    52, 29, ASSET_9CD_SPRITE_ELECTRICITY, 22, 4608, 24, 0, 4, 7680, 8960, 34, 64, 89, 25, 51, 21, 25, 230, 1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0
};

ActorData* chelectricfence_entrypoint_0(void)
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
    func_80104004(arg0, ELECTRICFENCE_DATA(arg0)->unk0, ELECTRICFENCE_DATA(arg0)->unk10);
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
        chelectricfence_entrypoint_2(arg0, ELECTRICFENCE_DATA(arg0)->unk0, ELECTRICFENCE_DATA(arg0)->unk10);
    }
}

s32 func_8080010C_chelectricfence(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];
    Unk80132ED0* marker;

    switch (arg1)
    {
    case EVENT_3F_ACTOR_HIT:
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
    light = light_createNew();
    light_setPosition(light, arg1);
    light_setColors(light, D_80800598_chelectricfence);
    func_800C8E54(light, 300.0f, 600.0f);
    _chlightfader_entrypoint_1(light, 0.8f, 5);
}

void chelectricfence_entrypoint_2(Actor* arg0, f32* arg1, f32* arg2)
{
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 z;
    Emitter *particle;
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
    ml_vec3f_yaw_rotate_copy(sp5C, sp5C, arg0->rotation[1]);
    ml_vec3f_add(sp5C, arg0->position);
    ml_vec3f_yaw_rotate_copy(sp50, sp50, arg0->rotation[1]);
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
