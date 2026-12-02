#include "ch/egg/splode.h"


typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    s32 unk10;
} EggSplodeData;

f32 func_80800548_cheggsplode(s32);
void func_808006F0_cheggsplode(Actor* arg0);
void func_80800778_cheggsplode(Actor* arg0, s32 arg1);

typedef struct {
    s32 owner;
    s16 kind;
    s16 unk_6;
    f32 time;
    f32 max_radius;
    s32 light;
} EggSplodeLocal;

void func_8080000C_cheggsplode(Actor *actor, MarkerId unk_0);
s32 func_808007D4_cheggsplode(Actor *arg0, s32 arg1);
void cheggsplode_update(Actor* arg0);
void func_8080041C_cheggsplode(Actor* arg0);
s32 func_808002A8_cheggsplode(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800820_cheggsplode[36] = {
    1808, 29, ASSET_9D6_SPRITE_EXPLOSION, 21, 2, 153, 22, 4096, 30, 50, 50, 14, 110, 120, 38, 0, 0, -100, 0, 0, 100, 25,
    1, 1, 34, 153, 204, 409, 512, 42, 10, 10, 128, 140, 15, 0
};
s16 D_80800868_cheggsplode[36] = {
    1296, 29, ASSET_9D6_SPRITE_EXPLOSION, 21, 2, 153, 22, 4096, 30, 50, 50, 14, 30, 60, 38, 0, 0, -100, 0, 0, 100, 25, 0,
    0, 34, 153, 204, 512, 716, 42, 8, 8, 102, 102, 15, 0
};
s16 D_808008B0_cheggsplode[24] = {
    272, 29, ASSET_9D6_SPRITE_EXPLOSION, 21, 2, 204, 22, 4096, 30, 50, 50, 25, 0, 0, 34, 204, 204, 896, 896, 43, 89, 89,
    282, 0
};
s16 D_808008E0_cheggsplode[80] = {
    1040, 29, ASSET_9DC_SPRITE_SMOKE_2, 44, -40, 50, -40, 40, 100, 40, 21, 20, 102, 32, -8537, 29038, 34, 256, 384, 512,
    768, 22, 4096, 24, 0, 3, 0, 0, 43, 716, 972, 33, 0, 0, 0, 10, -100, 40, 0, -100, 40, 0, 282, 33,
    0, 0, 90, 10, 100, 40, 0, 100, 40, 0, 282, 33, 0, 0, 180, 10, 0, 40, -100, 0, 40, -100, 282, 33,
    0, 0, 270, 10, 0, 40, 100, 0, 40, 100, 282, 0
};
s16 D_80800980_cheggsplode[10] = {19, SFX_413_EXPLOSION_1, 24, 13, 243, 268, 1, 1000, 5000, 0};
ActorData D_80800994_cheggsplode = {MARKER_16A_EGGSPLODE, PROP_2B2_EGGSPLODE, 0, 1, NULL, cheggsplode_update, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x14, 0, func_8080041C_cheggsplode, actor_new,
    {{-32768, 1538}}, func_808002A8_cheggsplode, NULL};
s32 D_808009DC_cheggsplode[3] = {0xFF, 0xC0, 0x40};
s16 D_808009E8_cheggsplode[36] = {
    275, 22, 5120, 21, 0, 204, 4, 204, 7, 1, 43, 153, 204, 34, 256, 256, 102, 153, 14, 10, 20, 45,
    1200, 1400, 27, -1000, -1200, 39, 200, 200, 400, 400, 0, 0, 0, 0
};

ActorData* cheggsplode_entrypoint_0(void)
{
    return &D_80800994_cheggsplode;
}

// Grows the blast over ~0.45 s and damages actors and players in range.
void func_8080000C_cheggsplode(Actor *actor, MarkerId unk_0)
{
    f32 radius;
    f32 prev_time;
    f32 progress;
    EggSplodeLocal *data;
    s32 owner;
    s32 unk_1;
    s32 player;

    // Matching: needed for the match.
    data = actor_getAdditionalMem(*(Actor **) &actor, 0);
    prev_time = data->time;
    data->time += time_getDelta();
    progress = data->time * 2.2222223f;
    // Smoke and fire particles, once at 0.12 s.
    if (0.12f < data->time && prev_time < 0.12f) {
        func_800BABB8(0, actor->position, 0, 1.0f, D_80800820_cheggsplode);
        func_800BABB8(0, actor->position, 0, 1.0f, D_80800868_cheggsplode);
        if (!game_isMultiplayer()) {
            func_800BABB8(0, actor->position, 0, 1.0f, D_808008E0_cheggsplode);
        }
    }
    if (1.0f < progress) {
        progress = 1.0f;
        actor->unk70_10 = 5;
    }
    radius = (data->max_radius - 50.0f) * progress + 50.0f;
    if (data->unk_6 == 0 && character_existsAtIndex(data->owner) && func_8010CC10(actor->position, radius)) {
        owner = data->owner;
        unk_1 = _gcegg_entrypoint_7(data->kind);
        func_8010CCE0();
        for (player = func_8010CCEC(); player != -1; player = func_8010CCEC()) {
            if (func_808007D4_cheggsplode(actor, player)) {
                func_800F7A7C(player, owner, unk_1, 5, actor->position);
                func_80800778_cheggsplode(actor, player);
            }
        }
    }
    if (data->unk_6 == 0) {
        func_800CB840(7, (s32) actor);
        func_80109C4C(actor->position, radius, 2, 0, 0, actor->unk0, unk_0);
        func_800CB870();
    }
    if (data->light != 0) {
        func_800C8E54(data->light, 1.5f * radius, 3.5f * radius);
    }
}

s32 func_808002A8_cheggsplode(Actor* arg0, s32 arg1, s32 arg2)
{
    EggSplodeData* sp1C;
    s32 temp_v0;

    sp1C = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    switch (arg1)
    {
    case EVENT_9F_PLAYER_DIED:
    {
        if (game_isMultiplayer() == 0)
        {
            sp1C->unk6 = 1;
        }
        return 1;
    }
    case EVENT_95_ACTOR_SPAWNED:
    {
        if (func_800BF8E4() > 0)
        {
            temp_v0 = light_createNew();
            sp1C->unk10 = temp_v0;
            light_setColors(temp_v0, D_808009DC_cheggsplode);
            light_setPosition(sp1C->unk10, arg0->position);
        }
        return 1;
    }
    }
    return 0;

}

// func_8080035C_cheggsplode
void cheggsplode_update(Actor* arg0)
{
    EggSplodeData* data;

    data = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10)
    {
    case 2:
    case 3:
        func_8080000C_cheggsplode(arg0, MARKER_26F_GRENADE_EGG);
        break;
    case 4:
        func_8080000C_cheggsplode(arg0, MARKER_270_CLOCKWORK_EGG);
        break;
    case 5:
        if (data->unk10 != 0)
        {
            data->unk10 = _chlightfader_entrypoint_1(data->unk10, 1.0f, 2);
        }
        actor_mark_delete(arg0);
        break;
    }
}

void func_8080041C_cheggsplode(Actor* arg0)
{
    EggSplodeData* data;
    s32 player;

    data = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    player = data->unk0;
    if (!character_existsAtIndex(player))
    {
        player = character_getActiveIndex();
    }
    data->unk8 = 0.0f;
    func_800E1610(0, 20.0f, 0.6f, arg0->position);
    func_800187B4(character_getControllerIndex(player), 0.85f, 0.45f, 0.6f);
    arg0->position[1] += 60.0f;
    func_800BABB8(0, arg0->position, NULL, 1.0f, D_808008B0_cheggsplode);
    if (data->unk4 != 5)
    {
        func_808006F0_cheggsplode(arg0);
    }
    func_8010D930(6, -1, arg0->position, D_80800980_cheggsplode);
    data->unk10 = 0;
    if (character_existsAtIndex(player))
    {
        func_80800778_cheggsplode(arg0, player);
    }
}

f32 func_80800548_cheggsplode(s32 arg0)
{
    if (character_existsAtIndex(arg0))
    {
        return func_800F693C(arg0) ? 250.0f : 190.0f;
    }
    return 190.0f;
}

void cheggsplode_entrypoint_1(Actor **arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    EggSplodeData* temp_v0_2;

    temp_v0 = spawn_child_actor(PROP_2B2_EGGSPLODE, arg0);
    temp_v0_2 = (EggSplodeData*)actor_getAdditionalMem(temp_v0, 0);
    temp_v0_2->unk6 = 0;
    temp_v0_2->unk4 = arg2;
    temp_v0_2->unk0 = arg1;
    if (arg2 != 4)
    {
        if (arg2 == 6)
        {
            temp_v0->unk70_10 = 3;
            temp_v0_2->unkC = 350.0f;
        }
    }
    else
    {
        temp_v0->unk70_10 = 2;
        temp_v0_2->unkC = func_80800548_cheggsplode(arg1);
    }
}

void cheggsplode_entrypoint_2(f32 arg0[3], f32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Actor* sp1C;
    EggSplodeData* temp_v0_2;

    sp1C = actor_spawnWithYaw_f32(PROP_2B2_EGGSPLODE, arg0, arg1);
    temp_v0_2 = (EggSplodeData*)actor_getAdditionalMem(sp1C, 0);
    temp_v0_2->unk0 = arg2;
    temp_v0_2->unk4 = arg3;
    temp_v0_2->unk6 = (arg4 == 0);
    if (arg3 == 5)
    {
        sp1C->unk70_10 = 4;
        temp_v0_2->unkC = func_80800548_cheggsplode(arg2);
    }
}

void func_808006F0_cheggsplode(Actor* arg0)
{
    u16 id;
    Emitter *particle;

    particle = func_800B53A4(6);
    id = (arg0->unk70_10 == 3) ? ASSET_875_MODEL_PARTICLE_UNKNOWN : ASSET_9B1_MODEL_EGG_EXPLOSION_PIECE;
    func_800BA670(particle, id);
    func_800BABB8(particle, arg0->position, arg0->position, 0.25f, D_808009E8_cheggsplode);
    func_800BA22C(particle, 6);
}

void func_80800778_cheggsplode(Actor* arg0, s32 arg1)
{
    if (game_isMultiplayer() == 0 && character_existsAtIndex(arg1) && func_800F6CC8(arg1))
    {
        ((EggSplodeData*)actor_getAdditionalMem(arg0, 0))->unk6 = 1;
    }
}

s32 func_808007D4_cheggsplode(Actor *arg0, s32 arg1)
{
    if (func_800F6478(arg1) == 0)
    {
        return 0;
    }
    return 1;
}
