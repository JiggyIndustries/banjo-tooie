#include "ch/bad/beehive.h"
#include "ch/newfreezy.h"
#include "core2/actorrespawn.h"

#define BADBEEHIVE_DATA(arg0) ((BadBeehiveActorData*)(arg0->actorData))

void func_808008F8_chbadbeehive(Actor* arg0, s32 state);
s32 func_80800990_chbadbeehive(Actor* arg0);

extern u8 D_8012762C;

void chbadbeehive_update(Actor* arg0);
void func_808008F0_chbadbeehive(Actor *arg0);
void func_808000EC_chbadbeehive(Actor* arg0);
s32 chbadbeehive_eventHandler(Actor* arg0, s32 msg, s32 arg2);

Unk80107388Entry D_80800A70_chbadbeehive[5] = {{1, 0}, {4, 0}, {4, 0}, {5, 0}, {6, 0}};
ActorAnimation D_80800A84_chbadbeehive[7] = {
    {0.0f, 0, 0},
    {0.65f, ASSET_54_ANIM_BEEHIVE_IDLE, 1},
    {1.5f, ASSET_1C7_ANIM_BEEHIVE_CHASE, 0x401},
    {1.5f, ASSET_1C7_ANIM_BEEHIVE_CHASE, 1},
    {1.5f, ASSET_1C7_ANIM_BEEHIVE_CHASE, 0},
    {0.0f, 0, 0},
    {0.65f, ASSET_54_ANIM_BEEHIVE_IDLE, 1},
};
FreezyConfig D_80800ABC_chbadbeehive[4] = {
    {3, 3.0f, 0, 42},
    {42, 2.8f, 0, 43},
    {43, 2.6f, 0, 44},
    {44, 2.4f, 0, 45},
};
s16 D_80800AEC_chbadbeehive[8] = {19, SFX_404_BANJO_LANDING_04, 13, 243, 268, 22, 28000, 0};
s16 D_80800AFC_chbadbeehive[8] = {19, SFX_40B_WOOD_BREAKING_1, 10, 256, 22, 28000, 0, 0};
s16 D_80800B0C_chbadbeehive[8] = {19, SFX_407_EGGSHELL_BREAKING, 10, 256, 22, 28000, 0, 0};
ActorData D_80800B1C_chbadbeehive = {
    MARKER_22F_BAD_BEEHIVE, PROP_19A_BAD_BEEHIVE, ASSET_615_MODEL_BEEHIVE, 1, D_80800A84_chbadbeehive, chbadbeehive_update, func_80105834,
    actor_drawWithPreDrawEvent, 0x7D0, 0, 2.0f, 0, 0, {{516, -31959}}, func_808008F0_chbadbeehive, func_80108ED0,
    28, 0, func_808000EC_chbadbeehive, actor_new, {{-32718, 20509}}, chbadbeehive_eventHandler,
    D_80800A70_chbadbeehive
};
f32 D_80800B64_chbadbeehive[4] = {0.45f, 0.55f, 0.6f, -1.0f};
f32 D_80800B74_chbadbeehive[7] = {0.45f, 0.55f, 0.6f, 0.9f, 0.95f, 0.0f, -1.0f};
Vec2f D_80800B90_chbadbeehive[9] = {
    {0.0f, 0.3f}, {0.05f, 0.6f}, {0.25f, 1.2f}, {0.4f, 0.6f}, {0.48f, 0.3f}, {0.52f, 0.6f}, {0.75f, 1.2f}, {0.95f, 0.6f},
    {1.0f, 0.3f}
};
Vec3f D_80800BD8_chbadbeehive = {{2.1f, -0.004f, 0.4f}};
s16 D_80800BE4_chbadbeehive[38] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 22, 568, 21, 19, 102, 32, -1286, -1416, 30, 10, 20, 44, 0, 20, 0, 0, 50, 0, 43, 307,
    358, 34, 512, 640, 1024, 1152, 24, 0, 0, 128, 128, 0, 0, 0, 0, 0
};

ActorData* chbadbeehive_entrypoint_0(void)
{
    return &D_80800B1C_chbadbeehive;
}

f32 func_8080000C_chbadbeehive(void)
{
    switch (D_8012762C) {
        case LEVEL_13_SPIRAL_MOUNTAIN:
            return 420.0f;
        case LEVEL_10_MAYAHEM_TEMPLE:
            return 440.0f;
        case LEVEL_F_GLITTER_GULCH_MINE:
            return 460.0f;
        case LEVEL_12_WITCHYWORLD:
            return 480.0f;
        case LEVEL_14_JOLLY_ROGERS_LAGOON:
            return 500.0f;
        case LEVEL_15_TERRYDACTYLAND:
            return 550.0f;
        case LEVEL_16_GRUNTY_INDUSTRIES:
            return 600.0f;
        case LEVEL_17_HAILFIRE_PEAKS:
            return 650.0f;
        case LEVEL_18_CLOUD_CUCKOOLAND:
            return 700.0f;
        case LEVEL_19_CAULDRON_KEEP:
            return 630.0f;
        case LEVEL_1A_ISLE_O_HAGS:
            return 700.0f;
    }
    return 0.0f;
}

void func_808000EC_chbadbeehive(Actor* arg0)
{
    BadBeehiveRoute* route;

    route = actor_getAdditionalMem(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, &route->unk0, arg0->position);
    BADBEEHIVE_DATA(arg0)->unkC = 0.0f;
    BADBEEHIVE_DATA(arg0)->unk14 = 0.0f;
    ml_vec3f_copy(route->home, arg0->position);
    BADBEEHIVE_DATA(arg0)->unk18 = func_8080000C_chbadbeehive();
}

void func_80800158_chbadbeehive(Actor* arg0)
{
    s32 play;

    play = FALSE;
    switch (func_801022E4(arg0)) {
        case 0x1C7:
            if (func_80101E14(arg0, 0.48f) || func_80101E14(arg0, 0.98f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AEC_chbadbeehive);
            }
            if (func_80101E4C(arg0, D_80800B74_chbadbeehive)) {
                play = TRUE;
            }
            break;

        case 0x54:
            if (func_80101E4C(arg0, D_80800B64_chbadbeehive)) {
                play = TRUE;
            }
            break;
    }
    if (play) {
        sfxSource_triggerCallbackByIndex(arg0->unk5F);
        sfxsource_setSfxId(arg0->unk5F, SFX_447_BEEHIVE_CLONK);
        sfxsource_setVolume(arg0->unk5F, 12000);
        sfxsource_setPitch(arg0->unk5F, func_80101F24(arg0) + 0.5f);
        sfxsource_set_position(arg0->unk5F, arg0->position);
        sfxsource_set_fade_distances(arg0->unk5F, 300.0f, 1500.0f);
        sfxSource_setunk43_7ByIndex(arg0->unk5F, 3);
        func_800C3BDC(arg0->unk5F);
    }
}

// func_80800298_chbadbeehive
void chbadbeehive_update(Actor* arg0)
{
    BadBeehiveRoute* route;
    f32 speed;
    f32 joy;

    route = actor_getAdditionalMem(arg0, 0);
    speed = func_800F3780(func_80101F24(arg0), D_80800B90_chbadbeehive, 9);
    if (arg0->unk7A_2) {
        return;
    }
    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk64_29) {
                if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) > 0.1f) {
                    func_808008F8_chbadbeehive(arg0, 2);
                }
            } else if (func_80800990_chbadbeehive(arg0)) {
                func_808008F8_chbadbeehive(arg0, 2);
            }
            break;

        case 2:
            func_801026CC(arg0, D_80800BD8_chbadbeehive, BADBEEHIVE_DATA(arg0)->unkC);
            func_8010D254(BADBEEHIVE_DATA(arg0)->target);
            if (arg0->unk64_29) {
                joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                BADBEEHIVE_DATA(arg0)->unkC = BADBEEHIVE_DATA(arg0)->unk14;
                func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
                func_8010C3A8(arg0, 0x205015, joy * speed);
                if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) == 0.0f) {
                    func_808008F8_chbadbeehive(arg0, 1);
                }
            } else {
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    arg0->unk54 = func_80102D78(arg0, BADBEEHIVE_DATA(arg0)->target);
                    _subaddierouteDll_entrypoint_7(arg0, &route->unk0, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                    route->unkC = route->unk0.flags;
                }
                _subaddierouteDll_entrypoint_5(arg0, &route->unk0, route->unkC, 0.15f, 8.0f, 200.0f);
                BADBEEHIVE_DATA(arg0)->unkC = func_800F15F8(BADBEEHIVE_DATA(arg0)->unkC, BADBEEHIVE_DATA(arg0)->unk14, time_getDelta() * 400.0f);
                func_8010C3A8(arg0, 0x305115, speed);
                if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                    && (!func_8010C9B0(arg0->position, 1000) || !func_8010C500(arg0))) {
                    func_808008F8_chbadbeehive(arg0, 3);
                }
            }
            break;

        case 3:
            func_801026CC(arg0, D_80800BD8_chbadbeehive, BADBEEHIVE_DATA(arg0)->unkC);
            if (func_80800990_chbadbeehive(arg0)) {
                func_808008F8_chbadbeehive(arg0, 2);
            }
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                arg0->unk54 = func_80102D78(arg0, BADBEEHIVE_DATA(arg0)->target);
                _subaddierouteDll_entrypoint_7(arg0, &route->unk0, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                route->unkC = route->unk0.flags;
            }
            _subaddierouteDll_entrypoint_5(arg0, &route->unk0, route->unkC, 0.15f, 8.0f, 200.0f);
            BADBEEHIVE_DATA(arg0)->unkC = func_800F15F8(BADBEEHIVE_DATA(arg0)->unkC, BADBEEHIVE_DATA(arg0)->unk14, time_getDelta() * 400.0f);
            func_8010C3A8(arg0, 0x305115, speed);
            if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)
                && position_isWithinRangeOf(arg0->position, 100.0f, route->home)) {
                func_808008F8_chbadbeehive(arg0, 1);
            }
            break;
    }
    if ((s32)arg0->unk70_10 < 4) {
        func_8010C908(arg0, arg0->position);
    }
    func_80800158_chbadbeehive(arg0);
}

// func_8080070C_chbadbeehive
s32 chbadbeehive_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];
    Actor* other;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            arg0->unk5F = sfxsource_createSfxsourceAndReturnIndex();
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case EVENT_40_ACTOR_KILLED:
            ml_vec3s_to_vec3f(pos, &((Unk80132ED0 *) arg2)->unk0->unk4);
            pos[1] = arg0->position[1];
            _chexploder_entrypoint_3(arg0, pos, 0x20);
            break;

        case EVENT_90_EXPLODER_CREATED:
            other = actorList_getFromMarker(event_getPointer());
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AFC_chbadbeehive);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800B0C_chbadbeehive);
            func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_80800BE4_chbadbeehive);
            if (!func_80107070(arg0, 3)) {
                actor_mark_delete(arg0);
            }
            _chexploder_entrypoint_15(other, 2, 1.0f);
            _chexploder_entrypoint_9(other, 3, 2);
            break;

        case EVENT_01_EVIL_SPIRIT_POSSESS:
            func_808008F8_chbadbeehive(arg0, 2);
            break;

        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                if (!func_80107070(arg0, 1)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            } else {
                func_808008F8_chbadbeehive(arg0, 3);
            }
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            modelRender_setAppendageVisibility(3, 2);
            break;

        case EVENT_38_GET_FREEZY_CONFIG:
            event_setPointer(D_80800ABC_chbadbeehive);
            return 4;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808008F0_chbadbeehive(Actor *arg0)
{
}

void func_808008F8_chbadbeehive(Actor* arg0, s32 state)
{
    BadBeehiveRoute* route;

    route = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            break;

        case 2:
            BADBEEHIVE_DATA(arg0)->unk14 = BADBEEHIVE_DATA(arg0)->unk18;
            break;

        case 3:
            ml_vec3f_copy(BADBEEHIVE_DATA(arg0)->target, route->home);
            BADBEEHIVE_DATA(arg0)->unk14 *= 0.5f;
            break;
    }
}

s32 func_80800990_chbadbeehive(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return FALSE;
    }
    if (_subaddierouteDll_entrypoint_4(arg0)) {
        if (func_8010C9B0(arg0->position, 1000) && _suchase_entrypoint_1(arg0) && func_8010C500(arg0)) {
            return TRUE;
        }
    }
    return FALSE;
}
