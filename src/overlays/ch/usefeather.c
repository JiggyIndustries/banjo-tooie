#include "ch/usefeather.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 ySpeed;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 speed;
} UseFeatherData;

#define FEATHER_DATA(a) ((UseFeatherData*)((a)->actorData))

extern s32 _chusefeather_entrypoint_0;

void func_80800000_chusefeather(Actor* arg0);

s16 D_80800340_chusefeather[18] = {272, 34, 61, 51, 2, 2, 42, 0, 0, 64, 64, 21, 0, 76, 22, 4096, 0, 0};
ActorData D_80800364_chusefeather = {MARKER_158_GENERIC, PROP_26A_USE_RED_FEATHER, ASSET_9BE_SPRITE_RED_FEATHER, 1, NULL, func_80800000_chusefeather, func_80105834, _subaddiedraw25d_entrypoint_2,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    2}}, NULL, NULL};
ActorData D_808003AC_chusefeather = {MARKER_158_GENERIC, PROP_26B_USE_GOLD_FEATHER, ASSET_9BF_SPRITE_GOLD_FEATHER, 1, NULL, func_80800000_chusefeather, func_80105834, _subaddiedraw25d_entrypoint_2,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    2}}, NULL, NULL};

void func_80800000_chusefeather(Actor* arg0)
{
    s32 i;
    Emitter *particle;
    f32 sp54[3];
    s32 alpha;

    ml_translateAngleDist(arg0->position, arg0->rotation[1], FEATHER_DATA(arg0)->speed);
    if (FEATHER_DATA(arg0)->ySpeed > -100.0f)
    {
        FEATHER_DATA(arg0)->ySpeed -= 3.5f;
    }
    if (arg0->position[1] > -16000.0f)
    {
        arg0->position[1] += FEATHER_DATA(arg0)->ySpeed;
    }
    if (arg0->unk58 > 0.5f)
    {
        for (i = 0; i < 3; i++)
        {
            sp54[i] = arg0->position[i] + 2.0f * rand_f() * 25.0f - ((i == 1) ? 0 : 25);
        }
        particle = func_800BABB8(0, sp54, NULL, 1.0f, D_80800340_chusefeather);
        func_800BA3FC(particle, (arg0->unk6C_9 == PROP_26A_USE_RED_FEATHER) ? ASSET_9E4_SPRITE_RED_SPARKLE : ASSET_9E2_SPRITE_GOLD_SPARKLE);
        func_800BA75C(particle, sp54);
        func_800BABA0(particle, 0.25f);
    }
    arg0->unk58 -= time_getDelta();
    if (arg0->unk58 < 0)
    {
        actor_mark_delete(arg0);
        return;
    }
    alpha = ml_map_f(arg0->unk58, 0.0f, 0.3f, 0.0f, 255.0f);
    _subaddiefade_entrypoint_1(arg0, alpha);
    if (alpha == 0)
    {
        actor_mark_delete(arg0);
    }
}

void chusefeather_entrypoint_0(s32 arg0, PropId arg1)
{
    Actor* feather;
    f32 pos[3];
    s32 offset;
    f32 yaw;

    character_getCoords(arg0, pos);
    yaw = character_getYaw(arg0);
    offset = (rand_f() > 0.5f) ? 30 : -30;
    feather = actor_spawnWithYaw_f32(arg1, pos, offset + yaw);
    func_80102FDC(feather, 0.45f);
    FEATHER_DATA(feather)->speed = 22.0f;
    FEATHER_DATA(feather)->ySpeed = 48.0f;
    feather->unk58 = 1.2f;
}

void chusefeather_entrypoint_1(s32 arg0, s32 arg1)
{
    if (game_isMultiplayer() == 0)
    {
        _chbaddiesetup_entrypoint_2((void (*)()) &_chusefeather_entrypoint_0, arg0, (arg1 == 0) ? 0x26A : 0x26B);
    }
}

ActorData* chusefeather_entrypoint_2(void)
{
    return &D_80800364_chusefeather;
}

ActorData* chusefeather_entrypoint_3(void)
{
    return &D_808003AC_chusefeather;
}
