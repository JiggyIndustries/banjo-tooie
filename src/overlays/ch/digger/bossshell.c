#include "ch/digger/bossshell.h"

#define BOSSSHELL_DATA(arg0) ((DiggerBossShellActorData*)(arg0->actorData))

void func_808001EC_chdiggerbossshell(Actor* arg0);
void func_808002CC_chdiggerbossshell(f32 pos[3]);
Actor* func_80800330_chdiggerbossshell(Actor* arg0);
void func_80800504_chdiggerbossshell(Actor* arg0);

void func_808000B4_chdiggerbossshell(Actor* arg0);
void func_80800018_chdiggerbossshell(Actor* arg0);
s32 func_80800188_chdiggerbossshell(Actor* arg0, s32 msg, s32 arg2);
void func_8080045C_chdiggerbossshell(Actor* arg0);
void func_8080044C_chdiggerbossshell(Actor* arg0);
s32 func_808004C8_chdiggerbossshell(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800560_chdiggerbossshell = {MARKER_1BD_HAG_1_SHELL, PROP_4F3_HAG_1_SHELL, ASSET_904_MODEL_HAG_1_SHELL, 1, NULL, func_808000B4_chdiggerbossshell, func_80102EC0, actor_draw,
    0, 0, 8.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_80800018_chdiggerbossshell,
    actor_new, {{-32640, 0}}, func_80800188_chdiggerbossshell, NULL};
ActorData D_808005A8_chdiggerbossshell = {MARKER_2AC_HAG_1_SHELL_PIECE, PROP_4F4_HAG_1_SHELL_PIECE, 0xFFFF, 1, NULL, func_8080045C_chdiggerbossshell, func_80102EC0, actor_draw,
    0, 0, 3.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_8080044C_chdiggerbossshell,
    actor_new, {{0, 0}}, func_808004C8_chdiggerbossshell, NULL};
s16 D_808005F0_chdiggerbossshell[8] = {19, SFX_413_EXPLOSION_1, 13, 243, 268, 24, 0, 0};
s32 D_80800600_chdiggerbossshell[3] = {0xFF, 0xC0, 0x60};
s16 D_8080060C_chdiggerbossshell[26] = {
    22, 4, 29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 32, -8996, -9056, 34, 51, 102, 153, 204, 43, 76, 128, 21, 25, 153, 45, 60, 80,
    14, 15, 20, 0, 0
};

ActorData* chdiggerbossshell_entrypoint_0(void)
{
    return &D_80800560_chdiggerbossshell;
}
ActorData* chdiggerbossshell_entrypoint_1(void)
{
    return &D_808005A8_chdiggerbossshell;
}

void func_80800018_chdiggerbossshell(Actor* arg0)
{
    f32 dist;
    f32 dy;
    s32 pad[2];

    dist = ml_vec3f_horizontal_distance_zero_likely(arg0->position, BOSSSHELL_DATA(arg0)->target);
    dy = arg0->position[1] - BOSSSHELL_DATA(arg0)->target[1];
    arg0->rotation[0] = 45.0f;
    arg0->rotation[1] = func_80102D78(arg0, BOSSSHELL_DATA(arg0)->target);
    func_800EEC30(BOSSSHELL_DATA(arg0)->velocity, arg0->rotation[0], arg0->rotation[1], sqrtf((dist * dist * 9800.0f) / (dist + dy)));
}

void func_808000B4_chdiggerbossshell(Actor* arg0)
{
    f32 dt;

    if (arg0->unk70_10 == 1)
    {
        dt = time_getDelta();
        _fxegg_entrypoint_5(arg0->position, BOSSSHELL_DATA(arg0)->velocity, 1.0f);
        ml_vec3f_translate_scale(arg0->position, BOSSSHELL_DATA(arg0)->velocity, time_getDelta());
        if (arg0->position[1] < BOSSSHELL_DATA(arg0)->target[1])
        {
            arg0->position[1] = BOSSSHELL_DATA(arg0)->target[1];
            func_808001EC_chdiggerbossshell(arg0);
        }
        BOSSSHELL_DATA(arg0)->velocity[1] += -9800.0f * dt;
        func_800F1A88(BOSSSHELL_DATA(arg0)->velocity, arg0->rotation);
        arg0->rotation[0] += 90.0f;
    }
}

s32 func_80800188_chdiggerbossshell(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
    case EVENT_40_ACTOR_KILLED:
        func_808001EC_chdiggerbossshell(arg0);
        break;
    case EVENT_3D_SPAWN_QUEUE_CALL:
        actor_mark_delete(func_80800330_chdiggerbossshell(arg0));
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_808001EC_chdiggerbossshell(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    pos[1] += 50.0f;
    func_800BBCB8(pos, NULL, 1.4f, 1, _fxgenlist_entrypoint_2());
    _subaddieaudioquick_entrypoint_2(arg0, pos, D_808005F0_chdiggerbossshell);
    func_800E1610(0, 20.0f, 0.9f, arg0->position);
    func_80018820(0, 2.0f, 0.25f);
    pos[1] += 50.0f;
    func_808002CC_chdiggerbossshell(pos);
    actor_disableCollision(arg0);
    func_80101FDC(arg0, 2);
    actor_queueSpawnCall(arg0, 0);
}

void func_808002CC_chdiggerbossshell(f32 pos[3])
{
    s32 light;

    light = light_createNew();
    light_setPosition(light, pos);
    light_setColors(light, D_80800600_chdiggerbossshell);
    func_800C8E54(light, 600.0f, 1000.0f);
    _chlightfader_entrypoint_1(light, 1.4f, 5);
}

Actor* func_80800330_chdiggerbossshell(Actor* arg0)
{
    f32 angle;
    s32 i;
    Actor* child;
    f32 pos[3];

    angle = func_8010CD28(arg0) + arg0->unk54;
    ml_vec3f_copy(pos, arg0->position);
    if (pos[1] < 7500.0f)
    {
        pos[1] = 7500.0f;
    }
    pos[1] += 60.0f;
    for (i = 0; i < 4; i++)
    {
        child = func_80108528(PROP_4F4_HAG_1_SHELL_PIECE, pos, (s32)angle, &arg0);
        func_80102FDC(child, arg0->scale);
        func_80103140(child, (u16)(i + 0x905), 0);
        BOSSSHELL_DATA(child)->unkC = BOSSSHELL_DATA(arg0)->unkC;
        angle = ml_normalizeAngle_f(angle + 90.0f);
    }
    return arg0;
}

void func_8080044C_chdiggerbossshell(Actor* arg0)
{
    arg0->unk58 = 1.75f;
}

void func_8080045C_chdiggerbossshell(Actor* arg0)
{
    if (arg0->unk70_10 == 1)
    {
        if (func_8010B990(arg0, 0x400005) & 0x20)
        {
            func_80800504_chdiggerbossshell(arg0);
        }
        if (timer_reachedZero(&arg0->unk58))
        {
            _subaddiefade_entrypoint_3(arg0);
        }
    }
}

s32 func_808004C8_chdiggerbossshell(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
    case EVENT_40_ACTOR_KILLED:
        func_80800504_chdiggerbossshell(arg0);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800504_chdiggerbossshell(Actor* arg0)
{
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 3, D_8080060C_chdiggerbossshell);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}
