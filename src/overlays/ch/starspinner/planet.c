#include "ch/starspinner/planet.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} StarspinnerPlanetData;

#define STARSPINNERPLANET_DATA(a) ((StarspinnerPlanetData *) (a)->actorData)

void func_80800018_chstarspinnerplanet(Actor* arg0);
void func_808000E4_chstarspinnerplanet(Actor* arg0);
void func_80800170_chstarspinnerplanet(Actor* arg0);
void func_808001E8_chstarspinnerplanet(Actor* arg0);

ActorData D_80800260_chstarspinnerplanet = {MARKER_1AF_WW_STAR_SPINNER_PLANET_1, PROP_334_WW_STAR_SPINNER_PLANET_1, ASSET_777_MODEL_WW_STAR_SPINNER_PLANET_1, 1, NULL, func_80800018_chstarspinnerplanet, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{12416, 19456}}, NULL, NULL, 0, 0, func_808000E4_chstarspinnerplanet,
    actor_new, {{-32760, 1026}}, NULL, NULL};
ActorData D_808002A8_chstarspinnerplanet = {MARKER_1B6_WW_STAR_SPINNER_PLANET_2, PROP_335_WW_STAR_SPINNER_PLANET_2, ASSET_778_MODEL_WW_STAR_SPINNER_PLANET_2, 1, NULL, func_80800170_chstarspinnerplanet, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{12416, 19456}}, NULL, NULL, 0, 0, func_808001E8_chstarspinnerplanet,
    actor_new, {{-32760, 1026}}, NULL, NULL};
s16 D_808002F0_chstarspinnerplanet[16] = {19, SFX_4CB_UNKNOWN, 22, 30000, 1, 1500, 4000, 10, 102, 0, 0, 0, 0, 0, 0, 0};

ActorData* chstarspinnerplanet_entrypoint_0(void)
{
    return &D_80800260_chstarspinnerplanet;
}
ActorData* chstarspinnerplanet_entrypoint_1(void)
{
    return &D_808002A8_chstarspinnerplanet;
}

/* flag 0 is set while the star spinner is powered; actorData[4]/[5] are the X/Y turn speeds */
void func_80800018_chstarspinnerplanet(Actor* arg0)
{
    f32 dt;

    if (flag_getValue(WW_STAR_SPINNER_SPECIFIC_FLAG_0_POWERED)) {
        dt = time_getDelta();
        STARSPINNERPLANET_DATA(arg0)->unk14 = func_800F15F8(STARSPINNERPLANET_DATA(arg0)->unk14, 20.0f, 0.5f);
        STARSPINNERPLANET_DATA(arg0)->unk10 = func_800F15F8(STARSPINNERPLANET_DATA(arg0)->unk10, 40.0f, 0.8f);
        arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + ((f32*)arg0->actorData)[5] * dt);
        arg0->rotation[0] = ml_normalizeAngle_f(arg0->rotation[0] + ((f32*)arg0->actorData)[4] * dt);
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, flag_getValue(WW_STAR_SPINNER_SPECIFIC_FLAG_0_POWERED), D_808002F0_chstarspinnerplanet);
}

void func_808000E4_chstarspinnerplanet(Actor* arg0)
{
    if (flag_getValue(FLAG_0EA_MUMBO_MAGIC_POWER_STAR_SPINNER) || _glcutDll_entrypoint_20()) {
        flag_setValueTrue(WW_STAR_SPINNER_SPECIFIC_FLAG_0_POWERED);
    }
    func_80108A30(0x335, arg0->position, 0.0f, 0x32);
    if (map_getCurrent() != MAP_E6_WW_STAR_SPINNER) {
        func_8010A624(arg0);
    }
    _subaddiefade_entrypoint_12(arg0, 0xA0, 0xA0, 0xA0);
}

void func_80800170_chstarspinnerplanet(Actor* arg0)
{
    f32 dt;

    if (flag_getValue(WW_STAR_SPINNER_SPECIFIC_FLAG_0_POWERED)) {
        dt = time_getDelta();
        STARSPINNERPLANET_DATA(arg0)->unk14 = func_800F15F8(STARSPINNERPLANET_DATA(arg0)->unk14, 25.0f, 0.6f);
        arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] - STARSPINNERPLANET_DATA(arg0)->unk14 * dt);
    }
}

void func_808001E8_chstarspinnerplanet(Actor* arg0)
{
    if (flag_getValue(FLAG_0EA_MUMBO_MAGIC_POWER_STAR_SPINNER) || _glcutDll_entrypoint_20()) {
        flag_setValueTrue(WW_STAR_SPINNER_SPECIFIC_FLAG_0_POWERED);
    }
    if (map_getCurrent() != MAP_E6_WW_STAR_SPINNER) {
        func_8010A624(arg0);
    }
    _subaddiefade_entrypoint_12(arg0, 0xA0, 0xA0, 0xA0);
}
