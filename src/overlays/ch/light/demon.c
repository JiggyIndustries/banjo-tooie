#include "ch/light/demon.h"

typedef struct {
    u8 pad0[0x10];
    s32 light;
} LightDemonData;

#define LIGHTDEMON_DATA(a) ((LightDemonData*)(a)->actorData)

void func_8080000C_chlightdemon(Actor* arg0);
void func_8080003C_chlightdemon(Actor* arg0);
s32 func_80800060_chlightdemon(Actor* arg0, s32 arg1, s32 arg2);
void func_808000D8_chlightdemon(Actor* arg0);

ActorAnimation D_80800130_chlightdemon[2] = {{0.0f, 0, 0}, {0.6f, ASSET_113_ANIM_LIGHT_DEMON_MOVE, 0}};
ActorData D_80800140_chlightdemon = {MARKER_19E_WW_LIGHT_DEMON, PROP_12D_WW_LIGHT_DEMON, ASSET_6BE_MODEL_WW_LIGHT_DEMON, 1, D_80800130_chlightdemon, func_80102EC0, func_8080000C_chlightdemon,
    actor_draw, 0, 0, 0.0f, 0, 0, {{2, 5376}}, NULL, NULL, 0, 0, func_8080003C_chlightdemon,
    actor_new, {{-32768, 1026}}, func_80800060_chlightdemon, NULL};
s32 D_80800188_chlightdemon[3] = {0xFF, 0xFF, 0x40};
f32 D_80800194_chlightdemon[2] = {5e+02f, 1.75e+03f};
ActorData D_8080019C_chlightdemon = {MARKER_158_GENERIC, PROP_1E0_WW_HAUNTED_CAVERN_WALL_HURT_CONTROLLER, 0, 1, NULL, func_808000D8_chlightdemon, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    9730}}, NULL, NULL};

ActorData* chlightdemon_entrypoint_0(void)
{
    return &D_80800140_chlightdemon;
}

void func_8080000C_chlightdemon(Actor* arg0) {
    func_80105834(arg0);
    light_setPosition(LIGHTDEMON_DATA(arg0)->light, arg0->position);
}

void func_8080003C_chlightdemon(Actor* arg0) {
    func_80105A9C(arg0, 650.0f);
}

s32 func_80800060_chlightdemon(Actor* arg0, s32 arg1, s32 arg2) {
    s32 light;

    if (arg1 == EVENT_95_ACTOR_SPAWNED) {
        LIGHTDEMON_DATA(arg0)->light = light = light_createNew();
        func_800C8D4C(light, D_80800194_chlightdemon);
        light_setPosition(LIGHTDEMON_DATA(arg0)->light, arg0->position);
        light_setColors(LIGHTDEMON_DATA(arg0)->light, D_80800188_chlightdemon);
        return 1;
    }
    return 0;
}

void func_808000D8_chlightdemon(Actor* arg0) {
    s32 index = character_getActiveIndex();

    if (func_800F581C(index) & 0x08000000) {
        func_800F796C(index, 3);
    }
}

ActorData* chlightdemon_entrypoint_1(void)
{
    return &D_8080019C_chlightdemon;
}
