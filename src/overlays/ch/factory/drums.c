#include "common.h"
#include "ch/newfreezy.h"
#include "core1/init.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/gc/bound.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/actorrespawn.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "core2/rand.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefind.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} FactoryDrumsData;

#define FACTORYDRUMS_DATA(a) ((FactoryDrumsData *) (a)->actorData)

void func_80800CD0_chfactorydrums(Actor *drum, s32 state);

void chfactorydrums_update(Actor *drum);
void func_808003A8_chfactorydrums(Actor *actor);
s32 chfactorydrums_eventHandler(Actor *drum, s32 msg, s32 msg_arg);

Unk80107388Entry D_80800FE0_chfactorydrums[5] = {{1, 0}, {8, 0}, {8, 0}, {7, 0}, {9, 0}};
ActorAnimation D_80800FF4_chfactorydrums[10] = {
    {0.0f, 0, 0},
    {0.467f, ASSET_2AC_ANIM_GI_DRUM_REST, 68},
    {0.467f, ASSET_2AC_ANIM_GI_DRUM_REST, 66},
    {0.287f, ASSET_2A7_ANIM_GI_DRUM_WALK, 1},
    {0.467f, ASSET_2AC_ANIM_GI_DRUM_REST, 146},
    {0.66f, ASSET_2AB_ANIM_GI_DRUM_ATTACK, 66},
    {0.66f, ASSET_2AB_ANIM_GI_DRUM_ATTACK, 66},
    {0.66f, ASSET_2AB_ANIM_GI_DRUM_ATTACK, 98},
    {0.467f, ASSET_2AC_ANIM_GI_DRUM_REST, 68},
    {0.467f, ASSET_2AC_ANIM_GI_DRUM_REST, 68},
};
FreezyConfig D_80801044_chfactorydrums[5] = {
    {3, 2.4f, 1, 1},
    {1, 2.4f, 1, 18},
    {10, 1.5f, 2, 3},
    {24, 1.5f, 2, 3},
    {42, 1.2f, 2, 108},
};
s16 D_80801080_chfactorydrums[6] = {19, SFX_4DC_SIZZLING_NOISE, 22, 14000, 0, 0};
Vec3f D_8080108C_chfactorydrums = {0.0f, 0.5f, -1.0f};
s16 D_80801098_chfactorydrums[12] = {19, SFX_4D5_UNKNOWN, 22, 16000, 13, 204, 230, 1, 200, 6000, 0, 0};
Vec2f D_808010B0_chfactorydrums[6] = {{0.0f, 0.2f}, {0.15f, 1.0f}, {0.35f, 0.8f},
                                      {0.5f, 0.2f}, {0.65f, 1.0f}, {0.85f, 0.8f}};
Vec3f D_808010E0_chfactorydrums = {1.1f, -0.0014f, 0.35f};
s16 D_808010EC_chfactorydrums[36] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 22, 4096, 43, 384, 768, 34, 128, 256, 1280, 2560, 21, 51, 76, 25, 0, 7, 44, -40, 50,
    -40, 40, 150, 40, 32, -1, -176, 10, -40, 0, -40, 40, 200, 40, 0
};
s16 D_80801134_chfactorydrums[36] = {
    29, ASSET_9D0_SPRITE_GI_TOXIC_CLOUD, 22, 4096, 43, 384, 768, 34, 128, 256, 1280, 2560, 21, 51, 76, 25, 0, 7, 44, -40, 50,
    -40, 40, 150, 40, 32, 240, 848, 10, -40, 0, -40, 40, 200, 40, 0
};
s16 D_8080117C_chfactorydrums[30] = {
    20, 22, 5126, 43, 512, 768, 45, 600, 800, 27, -3000, -2500, 35, 256, 49, -20, -5, 11, 25, 25,
    50, 0, 21, 0, 179, 4, 140, 7, 4, 0
};
s16 D_808011B8_chfactorydrums[10] = {19, SFX_4C8_BREAK, 22, 24000, 1, 200, 6000, 10, 332, 0};
s16 D_808011CC_chfactorydrums[30] = {
    29, ASSET_9D0_SPRITE_GI_TOXIC_CLOUD, 22, 4096, 43, 384, 512, 34, 128, 256, 1280, 2560, 21, 0, 76, 25, 0, 7, 44, -40, 50,
    -40, 40, 150, 40, 32, 240, 848, 0, 0
};
s16 D_80801208_chfactorydrums[36] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 22, 4096, 43, 384, 768, 34, 128, 256, 1280, 2560, 21, 51, 76, 25, 0, 7, 44, -40, 50,
    -40, 40, 150, 40, 32, -1, -176, 10, -40, 0, -40, 40, 200, 40, 0
};
f32 D_80801250_chfactorydrums[3] = {0.0f, 250.0f, 0.0f};
ActorData D_8080125C_chfactorydrums = {
    MARKER_115_GI_DRUMS, PROP_3F0_GI_DRUMS, ASSET_7CF_MODEL_GI_DRUM_1, 1, D_80800FF4_chfactorydrums, chfactorydrums_update, func_80105834,
    actor_draw, 0xBB8, 0, 1.5f, 0, 0, {{17285, 545}}, NULL, func_80108ED0, 12, 0,
    func_808003A8_chfactorydrums, actor_new, {{-32766, 21533}}, chfactorydrums_eventHandler,
    D_80800FE0_chfactorydrums
};

// Returns nonzero while the zone has fewer active drums than the cap allows.
s32 func_80800000_chfactorydrums(Actor *drum)
{
    s32 count;
    Actor *actors[9];
    s32 found;
    s32 i;

    count = 0;
    found = _subaddiefind_entrypoint_4(PROP_3FF_GI_TOXIC_CLOUD, actors, 10);
    for (i = 0; i < found; i++) {
        if (func_800CC338(actors[i]->position, drum->unk70_25 - 1,
                          drum->unk70_4 - 1)) {
            count++;
        }
    }
    found = _subaddiefind_entrypoint_4(PROP_3F0_GI_DRUMS, actors, 10);
    for (i = 0; i < found; i++) {
        if (actors[i]->unk70_10 == 5 &&
            func_800CC338(actors[i]->position, drum->unk70_25 - 1,
                          drum->unk70_4 - 1)) {
            count++;
        }
    }
    return count < (s32) drum->unk74_7 - 0x32;
}

// Returns 1 if no other active drum is on the same side of the player (dot product test).
s32 func_80800130_chfactorydrums(Actor *drum)
{
    Actor *drums[10];
    s32 found;
    s32 i;
    s32 result;
    f32 player_pos[3];
    f32 drum_vec[3];
    f32 other_vec[3];
    result = 1;
    found = _subaddiefind_entrypoint_4(PROP_3F0_GI_DRUMS, drums, 10);
    for (i = 0; i < found; i++) {
        if ((drums[i]->unk70_10 == 3 || drums[i]->unk70_10 == 5) &&
            drum != drums[i]) {
            character_getCoords(character_getActiveIndex(), player_pos);
            ml_vec3f_copy(other_vec, drums[i]->position);
            ml_vec3f_copy(drum_vec, drum->position);
            ml_vec3f_subtract(other_vec, player_pos);
            ml_vec3f_subtract(drum_vec, player_pos);
            ml_vec3f_normalizeMagnitude(other_vec);
            ml_vec3f_normalizeMagnitude(drum_vec);
            result &= ((other_vec[0] * drum_vec[0] + other_vec[1] * drum_vec[1]) +
                        other_vec[2] * drum_vec[2]) <= 0.0f;
            if (result == 0)
                return 0;
        }
    }
    return result;
}

// Wake-up check: after a random 3-5 s timer, switch to state 5 if the zone cap allows it.
void func_808002B8_chfactorydrums(Actor *drum)
{
    if (drum->unk64_29) {
        if (globalTimer_getTimeMasked(7) && drum->unk74_7 != 0x32) {
            if (func_80800000_chfactorydrums(drum) && _subaddiejoy_entrypoint_6(drum, 1)) {
                func_80102424(drum, 5);
            }
        }
    } else if (timer_reachedZero_dupe(&drum->unk58) && globalTimer_getTimeMasked(7)) {
        if (drum->unk74_7 != 0x32 && func_80800000_chfactorydrums(drum)) {
            func_80102424(drum, 5);
        }
        drum->unk58 = rand_fBounded(3.0f, 5.0f);
    }
}

void func_808003A8_chfactorydrums(Actor *actor)
{
    RouteResult *route;
    route = actor_getAdditionalMem(actor, 0);
    _subaddierouteDll_entrypoint_3(actor, route, actor->position);
}

// func_808003DC_chfactorydrums
void chfactorydrums_update(Actor *drum)
{
    extern Vec3f D_8080108C_chfactorydrums;
    extern s16 D_80801080_chfactorydrums[6];
    extern s16 D_80801098_chfactorydrums[12];
    extern Vec2f D_808010B0_chfactorydrums[];
    extern Vec3f D_808010E0_chfactorydrums;
    extern s16 D_808010EC_chfactorydrums[36];
    extern s16 D_80801134_chfactorydrums[36];
    extern s16 D_8080117C_chfactorydrums[30];
    extern s16 D_808011B8_chfactorydrums[10];
    extern void _chfactorydrums_entrypoint_0(Emitter *, f32 *);
    extern void _chfactorydrums_entrypoint_1(Emitter *, f32 *);

    Vec3f dir;
    f32 value;
    RouteResult *ptr;
    Emitter *fx_0;
    Emitter *fx_1;
    Emitter *fx_2;
    f32 unk_0;
    s32 moving;

    if (drum->unk70_10 != 7) {
        func_8010C93C(drum, drum->position, 0.5f);
    }

    if (drum->unk78_2) {
        return;
    }

    switch (drum->unk70_10) {
        case 1:
            if (drum->unk64_29) {
                value = _subaddiejoy_entrypoint_3(drum);

                if (value >= 0.1f) {
                    func_80800CD0_chfactorydrums(drum, 2);
                }

                func_808002B8_chfactorydrums(drum);
                return;
            }

            if (timer_reachedZero_dupe(&drum->unk58) && func_8010C500(drum) &&
                func_80800130_chfactorydrums(drum)) {
                func_80800CD0_chfactorydrums(drum, 2);
            }
            break;

        case 2:
            _subaddieaudioquick_entrypoint_3(drum, drum->position,
                                             D_80801098_chfactorydrums, 0.5f);

            if (func_80101DDC(drum)) {
                func_80800CD0_chfactorydrums(drum, 3);

                drum->unk58 = rand_fBounded(3.0f, 5.0f);
            }

            if (drum->unk64_29) {
                _subaddiejoy_entrypoint_3(drum);

                func_80102BAC(drum, 1.5f, 1.0f, 20.0f);
            }
            break;

        case 3:
            dir = D_8080108C_chfactorydrums;

            if (func_80101E4C(drum, dir.f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.0f, 1.1f) * 1023.0f) << 21) + 0xFA000 + SFX_45A_METALLIC_THUD,
                              drum->position, 0x4B000FA);
            }

            if (drum->unk64_29) {
                value = _subaddiejoy_entrypoint_3(drum);

                func_80102BAC(drum, 1.5f, 1.0f, 20.0f);

                // Possessed: the stick drives the speed.
                FACTORYDRUMS_DATA(drum)->unkC = value * 600.0f;

                func_8010BA80(drum, 0x201015, 0x20);

                unk_0 = ml_mapRange_f(FACTORYDRUMS_DATA(drum)->unkC, 500.0f, 600.0f,
                                        0.467000008f, 0.350250006f);

                func_80101CDC(drum, unk_0);
                func_808002B8_chfactorydrums(drum);
                return;
            }

            ptr = actor_getAdditionalMem(drum, 0);

            if (_subaddierouteDll_entrypoint_4(drum)) {
                if (func_8010C500(drum) && func_80800130_chfactorydrums(drum)) {
                    drum->unk54 = func_8010CD50(drum, character_getActiveIndex());
                } else {
                    func_80800CD0_chfactorydrums(drum, 4);
                }

                _subaddierouteDll_entrypoint_7(drum, ptr, drum->rotation[1],
                                               drum->unk54, 200.0f, 0x4802);

                drum->unk6C_0 = ptr->flags;
            }

            FACTORYDRUMS_DATA(drum)->unkC =
                func_800F15F8(FACTORYDRUMS_DATA(drum)->unkC,
                              drum->unk50, time_getDelta() * 500.0f);

            _subaddierouteDll_entrypoint_5(drum, ptr, drum->unk6C_0, 0.3f, 1.0f, 200.0f);

            unk_0 = func_800F3780(func_80101F24(drum), D_808010B0_chfactorydrums, 6);

            func_8010C3A8(drum, 0x305425, unk_0);

            func_801026CC(drum, D_808010E0_chfactorydrums, FACTORYDRUMS_DATA(drum)->unkC);

            func_808002B8_chfactorydrums(drum);
            break;

        case 4:
            _subaddieaudioquick_entrypoint_3(drum, drum->position,
                                             D_80801098_chfactorydrums, 0.5f);

            if (func_80101DDC(drum)) {
                if (drum->unk78_2) {
                    return;
                }

                drum->unk58 = 1.5f;
                func_80800CD0_chfactorydrums(drum, 1);
            }
            break;

        case 5:
            moving = func_80101F24(drum) > 0.3f && func_80101F24(drum) < 1.0f;
            _subaddieaudioloop_entrypoint_4(drum, drum->position, moving,
                                            D_80801080_chfactorydrums);

            value = func_80101F24(drum);

            value = ml_map_f(value, 0.3f, 1.0f, 0.0f, 1.0f);

            value = ml_mapNormal_f(value, 1.2f, 0.9f);

            _subaddieaudioloop_entrypoint_0(drum, value);

            if (func_80101E14(drum, 0.5f)) {
                actor_queueSpawnCall(drum, 0);
                return;
            }

            if (func_80101DDC(drum)) {
                _subaddieaudioloop_entrypoint_2(drum);

                if (drum->unk64_29) {
                    func_80800CD0_chfactorydrums(drum, 3);
                    return;
                }

                if (func_8010C500(drum)) {
                    func_80800CD0_chfactorydrums(drum, 3);
                } else {
                    func_80800CD0_chfactorydrums(drum, 4);
                }
            }
            break;

        case 6:

            fx_0 = func_800B53A4(2);
            fx_1 = func_800B53A4(2);
            fx_2 = func_800B53A4(6);

            func_800BABB8(fx_0, drum->position, drum->position, 1.0f, D_8080117C_chfactorydrums);

            func_800BA670(fx_0, ASSET_88C_MODEL_GI_DRUM_PART_2);
            func_800BA4D0(fx_0, (s16) (drum->position[1] + 35.0f));
            func_800BA22C(fx_0, 2);

            func_800BABB8(fx_1, drum->position, drum->position, 1.0f, D_8080117C_chfactorydrums);

            func_800BA670(fx_1, ASSET_88D_MODEL_GI_DRUM_PART_3);
            func_800BA4D0(fx_1, (s16) (drum->position[1] + 35.0f));
            func_800BA22C(fx_1, 2);

            func_800BABB8(fx_2, drum->position, drum->position, 1.0f, D_8080117C_chfactorydrums);

            func_800BA670(fx_2, ASSET_88B_MODEL_GI_DRUM_PART_1);

            func_800BA544(fx_2, drum->unk74_7 != 0x32 ? _chfactorydrums_entrypoint_0
                                                            : _chfactorydrums_entrypoint_1);

            func_800BA4D0(fx_2, (s16) (drum->position[1] + 35.0f));
            func_800BA22C(fx_2, 6);

            _subaddieaudioquick_entrypoint_2(drum, drum->position, D_808011B8_chfactorydrums);

            if (drum->unk74_7 != 0x32) {
                if (func_80800000_chfactorydrums(drum)) {
                    actor_queueSpawnCall(drum, 0);
                }

                func_800BBCB8(drum->position, 0, drum->scale, 3, D_80801134_chfactorydrums);
            } else {
                func_800BBCB8(drum->position, 0, drum->scale, 3, D_808010EC_chfactorydrums);
            }

            func_80800CD0_chfactorydrums(drum, 7);

        case 9:
            break;
    }
}

void chfactorydrums_entrypoint_0(Emitter *param_0, f32 *param_1)
{
    func_800BBCB8(param_1, 0, 1.0f, 1, D_808011CC_chfactorydrums);
}

void chfactorydrums_entrypoint_1(Emitter *param_0, f32 *param_1)
{
    func_800BBCB8(param_1, 0, 1.0f, 1, D_80801208_chfactorydrums);
}

// Per-state setup, then switches the actor to the new state.
void func_80800CD0_chfactorydrums(Actor *drum, s32 state)
{
    switch (state) {
        case 1:
            actor_enableCollision(drum);
            drum->unk64_16 = 1;
            drum->unk58 = rand_fBounded(0.5f, 2.0f);
            FACTORYDRUMS_DATA(drum)->unkC = 0.0f;
            break;
        case 3:
            func_80101CDC(drum, 0.467f);
            FACTORYDRUMS_DATA(drum)->unkC = 0.0f;
            drum->unk50 = 500.0f;
            break;
        case 7:
            func_80107070(drum, 3);
    }
    func_80102424(drum, state);
}

// func_80800D90_chfactorydrums
s32 chfactorydrums_eventHandler(Actor *drum, s32 msg, s32 msg_arg)
{
    Actor *spawned;

    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
        case EVENT_3F_ACTOR_HIT:
            // Hit.
            if (!drum->unk64_29 &&
                !drum->unk78_2) {
                func_80800CD0_chfactorydrums(drum, 4);
            }
            if (drum->unk70_10 != 4) {
                sfx_playFadeShorthand(0x7FEFA000 + SFX_417_HITTING_AN_ENEMY_3, drum->position, 0x04B000FA);
            }
            return 1;
        case EVENT_40_ACTOR_KILLED:
            // Break apart.
            func_80800CD0_chfactorydrums(drum, 6);
            return 1;
        case EVENT_01_EVIL_SPIRIT_POSSESS:
            // Possess.
            func_80800CD0_chfactorydrums(drum, 2);
            return 1;
        case EVENT_02_EVIL_SPIRIT_RELEASE:
            // Release.
            func_80800CD0_chfactorydrums(drum, 8);
            return 1;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            // Deferred message from the attack animation: spawn actor 0x3FF.
            spawned = func_80108528(PROP_3FF_GI_TOXIC_CLOUD, drum->position, 0, &drum);
            spawned->position[1] += func_80103EF4(drum);
            return 1;
        case EVENT_38_GET_FREEZY_CONFIG:
            event_setPointer(D_80801044_chfactorydrums);
            return 5;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(drum);
            if (drum->unk74_7 == 0x32) {
                func_80103140(drum, ASSET_7D0_MODEL_GI_DRUM_2, drum->unk0->unk16);
            }
            func_80800CD0_chfactorydrums(drum, 1);
            return 1;
        case EVENT_97_EVIL_SPIRIT_ATTACH_POINT:
            // Attach point.
            event_setVec3(D_80801250_chfactorydrums);
            return 1;
        default:
            return 0;
    }
}

ActorData* chfactorydrums_entrypoint_2(void)
{
    return &D_8080125C_chfactorydrums;
}
