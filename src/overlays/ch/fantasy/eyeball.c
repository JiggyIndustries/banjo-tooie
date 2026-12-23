#include "common.h"
#include "ch/newfreezy.h"
#include "ch/skeletonexplode.h"
#include "core1/trig.h"
#include "core2/1E7E9A0.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/anim/boneoverride.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "core2/rand.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddieskeleton.h"
#include "su/deflect.h"
#include "su/baddielink.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ ActorMarker *unk1C;
} FantasyEyeballData;

#define FANTASYEYEBALL_DATA(a) ((FantasyEyeballData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} FantasyEyeballData2;

#define FANTASYEYEBALL2_DATA(a) ((FantasyEyeballData2 *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} FantasyEyeballData3;

#define FANTASYEYEBALL3_DATA(a) ((FantasyEyeballData3 *) (a)->actorData)

extern CollisionTri *func_800BF340(f32 *, f32 *, f32 *, s32, f32);
extern void func_8010D12C(s32, f32 *, f32, s32);
void func_80801740_chfantasyeyeball(Actor *actor, f32 out_pos[3]);
void func_80801BC4_chfantasyeyeball(Actor *actor, f32 *hit_pos);
void func_80800950_chfantasyeyeball(Actor *actor, s32 state);
void func_808010B0_chfantasyeyeball(Actor *actor, f32 *elevation, f32 *yaw);
void func_80801290_chfantasyeyeball(Actor *param_0, f32 param_1, s32 param_2);
void func_808013F8_chfantasyeyeball(Actor *actor);
s32 func_808017B4_chfantasyeyeball(Actor *actor);
void func_80801378_chfantasyeyeball(Actor *actor);
void func_80801314_chfantasyeyeball(Actor *actor);
void func_808011D0_chfantasyeyeball(Actor *param_0, f32 param_1, f32 param_2, f32 param_3);
f32 func_808016B4_chfantasyeyeball(Actor *actor);
s32 func_80800FEC_chfantasyeyeball(Actor *actor);
void func_80800F78_chfantasyeyeball(Actor *from, Actor *to);

void func_808000D8_chfantasyeyeball(Actor *actor);
void func_80800000_chfantasyeyeball(Actor *actor);
s32 func_80800B68_chfantasyeyeball(Actor *actor, s32 event, s32 param);
void func_8080182C_chfantasyeyeball(Actor *actor);
s32 func_80801A50_chfantasyeyeball(Actor *actor, s32 event, s32 param);

ActorAnimation D_80801E30_chfantasyeyeball[13] = {
    {0.0f, 0, 0},
    {0.86f, ASSET_393_ANIM_EYEBALLUS_JIGGIUM_PLANT_IDLE, 73},
    {1.067f, ASSET_396_ANIM_EYEBALLUS_JIGGIUM_PLANT_ALERT, 74},
    {0.86f, ASSET_397_ANIM_EYEBALLUS_JIGGIUM_PLANT_ALERT_IDLE, 73},
    {0.9f, ASSET_39A_ANIM_EYEBALLUS_JIGGIUM_PLANT_ALERT_EXIT, 74},
    {0.9f, ASSET_398_ANIM_EYEBALLUS_JIGGIUM_PLANT_ATTACK, 74},
    {0.86f, ASSET_393_ANIM_EYEBALLUS_JIGGIUM_PLANT_IDLE, 74},
    {1.208f, ASSET_395_ANIM_EYEBALLUS_JIGGIUM_PLANT_DIE, 74},
    {1.208f, ASSET_395_ANIM_EYEBALLUS_JIGGIUM_PLANT_DIE, 134},
    {1.208f, ASSET_395_ANIM_EYEBALLUS_JIGGIUM_PLANT_DIE, 134},
    {1.208f, ASSET_399_ANIM_EYEBALLUS_JIGGIUM_PLANT_ALERT_DIE, 74},
    {1.208f, ASSET_399_ANIM_EYEBALLUS_JIGGIUM_PLANT_ALERT_DIE, 134},
    {1.208f, ASSET_399_ANIM_EYEBALLUS_JIGGIUM_PLANT_ALERT_DIE, 134},
};
FreezyConfig D_80801E98_chfantasyeyeball[7] = {
    {43, 2.0f, 1, 18},
    {18, 2.0f, 1, 3},
    {44, 3.8f, 0, 42},
    {80, 2.0f, 2, 82},
    {85, 2.0f, 2, 87},
    {75, 2.0f, 2, 77},
    {70, 2.0f, 2, 72},
};
s16 D_80801EEC_chfantasyeyeball[30] = {
    22, 5510, 14, 50, 100, 45, 400, 600, 27, -800, -600, 36, 64, 76, 21, 0, 192, 43, 256, 512, 39,
    0, -400, 0, 400, 49, -50, -100, 794, 0
};
ActorData D_80801F28_chfantasyeyeball = {MARKER_10F_EYEBALLUS_JIGGIUM_PLANT, PROP_482_EYEBALLUS_JIGGIUM_PLANT, ASSET_893_MODEL_EYEBALLUS_JIGGIUM_PLANT, 1, D_80801E30_chfantasyeyeball, func_808000D8_chfantasyeyeball,
    func_80105834, actor_drawWithPreDrawEvent, 0x1B58, 0, 0.0f, 0, 0, {{130, 608}}, NULL, func_80108ED0,
    8, 0, func_80800000_chfantasyeyeball, actor_new, {{-31742, 28676}}, func_80800B68_chfantasyeyeball,
    NULL};
s16 D_80801F70_chfantasyeyeball[32] = {
    27, -600, -500, 22, 4096, 14, 30, 30, 36, 64, 76, 21, 0, 192, 43, 76, 76, 39, 0, -400, 0, 400,
    47, 76, 38, 0, 0, 38, 0, 40, 282, 0
};
s16 D_80801FB0_chfantasyeyeball[8] = {19, SFX_65C_EYEBALLUS_JIGGIUM_PLANT_SEED_LOOP, 22, 25000, 10, 256, 0, 0};
s16 D_80801FC0_chfantasyeyeball[36] = {
    784, 22, 5510, 14, 30, 30, 45, 400, 600, 27, -800, -600, 36, 64, 76, 21, 0, 192, 43, 128, 256,
    39, 0, -400, 0, 400, 47, 76, 38, 0, 0, 38, 0, 40, 0, 0
};
ActorData D_80802008_chfantasyeyeball = {MARKER_110_EYEBALLUS_JIGGIUM_PLANT_SEED, PROP_483_EYEBALLUS_JIGGIUM_PLANT_SEED, ASSET_894_MODEL_EYEBALLUS_JIGGIUM_PLANT_SEED, 1, NULL, func_8080182C_chfantasyeyeball, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{128, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32736, 0}}, func_80801A50_chfantasyeyeball, NULL};

void func_80800000_chfantasyeyeball(Actor *actor)
{
    if (collectable_isCollected(JIGGY_4C_CCL_EYEBALLUS_JIGGIUM_PLANTS, TYPE_1_JIGGY)) {
        actor_mark_delete(actor);
        return;
    }
    if (!(actor->unk74_7 - 0x32) && !collectable_isCollected(JIGGY_4C_CCL_EYEBALLUS_JIGGIUM_PLANTS, TYPE_1_JIGGY)) {
        actor->unk64_20 = 1;
    } else {
        actor->unk64_20 = 0;
    }
    func_808010B0_chfantasyeyeball(actor, &FANTASYEYEBALL_DATA(actor)->unk8,
                                   &FANTASYEYEBALL_DATA(actor)->unk10);
    func_808010B0_chfantasyeyeball(actor, &FANTASYEYEBALL_DATA(actor)->unk0,
                                   &FANTASYEYEBALL_DATA(actor)->unk4);
    actor->unk64_19 = 0;
    _subaddielink_entrypoint_0(actor_getAdditionalMem(actor, 0));
    FANTASYEYEBALL_DATA(actor)->unk18 = 0.0f;
}

// Eyeball plant: per-frame state machine.
void func_808000D8_chfantasyeyeball(Actor *actor)
{
    extern s16 D_80801EEC_chfantasyeyeball[30];

    f32 eye_pos[3];
    s32 i;
    Emitter *particle;
    Actor *result;
    Actor *link;
    f32 blend;
    s32 next_state;
    u16 sfx_pitch;

    _sudeflect_entrypoint_0(actor->position, actor->scale * 456.0f,
                            actor->scale * 224.0f, 0xE);

    if (actor->unk78_2) {
        return;
    }

    switch (actor->unk70_10) {
        case 1:
            if (func_8010C9B0(actor->position, 0x1388) && func_800F6720(character_getActiveIndex())) {
                func_80800950_chfantasyeyeball(actor, 2);
            }
            break;

        case 2:
            if (func_80101DDC(actor)) {
                func_80800950_chfantasyeyeball(actor, 3);
            }

            if (!flag_getValue(FLAG2_6EC_CCL_EYEBALLUS_JIGGIUM_PLANT_ALERT_CUTSCENE)) {
                timer_reachedZero_dupe(&actor->unk58);

                blend = ml_map_f(actor->unk58, 2.707999945f, 0.0f,
                                        1.0f, 0.0f);

                func_808011D0_chfantasyeyeball(actor, FANTASYEYEBALL_DATA(actor)->unk8,
                                               FANTASYEYEBALL_DATA(actor)->unk10, blend);
            }

            if (func_80101E14(actor, 0.4f)) {
                sfx_playFadeShorthand(0x8CBB5800 + SFX_41E_KABOING, actor->position, 0x1B5801F4);
            } else if (func_80101E14(actor, 0.0f)) {
                sfx_playFadeShorthand(0x7FFB5800 + SFX_41D_PULLING_NOISE, actor->position, 0x1B5801F4);
            }
            break;

        case 3:
            if (!flag_getValue(FLAG2_6EC_CCL_EYEBALLUS_JIGGIUM_PLANT_ALERT_CUTSCENE)) {
                if (!timer_reachedZero_dupe(&actor->unk58) || actor->unk64_19) {
                    blend = ml_map_f(actor->unk58, 2.707999945f, 0.0f,
                                            1.0f, 0.0f);

                    func_808011D0_chfantasyeyeball(actor, FANTASYEYEBALL_DATA(actor)->unk8,
                                                   FANTASYEYEBALL_DATA(actor)->unk10, blend);
                } else {
                    func_80801314_chfantasyeyeball(actor);
                    flag_setValueTrue(FLAG2_6EC_CCL_EYEBALLUS_JIGGIUM_PLANT_ALERT_CUTSCENE);
                }
            } else if (func_8010C9B0(actor->position, 0x1388)) {
                if (!func_800F6720(character_getActiveIndex())) {
                    func_80800950_chfantasyeyeball(actor, 4);
                } else if (timer_reachedZero_dupe(&FANTASYEYEBALL_DATA(actor)->unkC) &&
                           func_808017B4_chfantasyeyeball(actor)) {
                    func_80800950_chfantasyeyeball(actor, 5);
                }
            }
            break;

        case 4:
            if (func_80101DDC(actor)) {
                func_80800950_chfantasyeyeball(actor, 1);
            }
            break;

        case 5:
            if (func_80101E14(actor, 0.55f)) {
                sfx_pitch = (u16) (u32) (rand_fBounded(1.15f, 1.25f) * 1023.0f);

                sfx_playFadeShorthand((sfx_pitch << 21) + 0x1B5800 + SFX_63D_UNKNOWN, actor->position, 0x1B5801F4);

                actor_queueSpawnCall(actor, 1);
            } else if (func_80101DDC(actor)) {
                func_80800950_chfantasyeyeball(actor, 3);
            }
            break;

        case 7:
        case 10:
            if (func_80101DDC(actor)) {
                if (actor->unk64_20) {
                    if (FANTASYEYEBALL_DATA(actor)->unk1C != 0) {
                        if (actor->unk70_10 == 7) {
                            next_state = 8;
                        } else {
                            next_state = 0xB;
                        }

                        func_80800950_chfantasyeyeball(actor, next_state);
                    } else {
                        link = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0));

                        actor_enableCollision(link);

                        if (actor->unk70_10 == 7) {
                            next_state = 9;
                        } else {
                            next_state = 0xC;
                        }

                        func_80800950_chfantasyeyeball(actor, next_state);
                    }
                } else {
                    if (actor->unk70_10 == 7) {
                        next_state = 9;
                    } else {
                        next_state = 0xC;
                    }

                    func_80800950_chfantasyeyeball(actor, next_state);
                }
            }

            if (actor->unk64_20) {
                timer_reachedZero_dupe(&actor->unk58);

                blend = ml_map_f(actor->unk58, 2.707999945f, 0.0f,
                                        1.0f, 0.0f);

                func_808011D0_chfantasyeyeball(actor, FANTASYEYEBALL_DATA(actor)->unk8,
                                               FANTASYEYEBALL_DATA(actor)->unk10, blend);
            }

            if (func_80101E14(actor, 0.35f)) {
                func_80801740_chfantasyeyeball(actor, eye_pos);


                for (i = 0; i < 8; i++) {
                    particle = func_800B53A4(3);

                    func_800BA3FC(particle, i + 0x9DF);

                    func_800BABB8(particle, eye_pos, eye_pos, 3.0f, D_80801EEC_chfantasyeyeball);

                }

                sfx_playFadeShorthand(0xBFDB5800 + SFX_413_EXPLOSION_1, actor->position, 0x1B5801F4);

                actor_queueSpawnCall(actor, 2);
            }
            break;

        case 8:
        case 11:
            result = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0));

            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80800950_chfantasyeyeball(actor, actor->unk70_10 == 8 ? 9 : 0xC);
            } else {
                blend = ml_map_f(actor->unk58, 2.707999945f, 0.0f,
                                        1.0f, 0.0f);

                func_808011D0_chfantasyeyeball(actor, FANTASYEYEBALL_DATA(actor)->unk8,
                                               FANTASYEYEBALL_DATA(actor)->unk10, blend);
            }

            blend = ml_map_f(actor->unk58, 1.5f, 0.0f, 255.0f, 0.0f);

            _subaddiefade_entrypoint_1(result, (s32) blend);
            break;

        case 6:
            link = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0));

            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80801314_chfantasyeyeball(actor);
                func_80800950_chfantasyeyeball(actor, 1);
            }

            blend = ml_map_f(actor->unk58, 1.5f, 0.0f, 0.0f, 1.0f);

            _subaddiefade_entrypoint_1(link, (s32) (blend * 255.0f));

            func_808011D0_chfantasyeyeball(actor, FANTASYEYEBALL_DATA(actor)->unk0,
                                           FANTASYEYEBALL_DATA(actor)->unk4, blend);
            break;

        case 9:
        case 12:
            if (actor->unk64_20) {
                timer_reachedZero_dupe(&actor->unk58);
                timer_reachedZero_dupe(&FANTASYEYEBALL_DATA(actor)->unk14);

                if (!actor->unk64_19) {
                    func_80801314_chfantasyeyeball(actor);
                    comusic_playTrack(0x18);
                    actorMarker_mark_delete(actor->unk0);
                    return;
                }

                blend = ml_map_f(actor->unk58, 2.707999945f, 0.0f,
                                        1.0f, 0.0f);

                func_808011D0_chfantasyeyeball(actor, FANTASYEYEBALL_DATA(actor)->unk8,
                                               FANTASYEYEBALL_DATA(actor)->unk10, blend);
            } else if (timer_reachedZero_dupe(&FANTASYEYEBALL_DATA(actor)->unk14)) {
                actorMarker_mark_delete(actor->unk0);
            }

            blend = ml_map_f(FANTASYEYEBALL_DATA(actor)->unk14, 1.5f, 0.0f, 255.0f, 0.0f);

            actor->alpha = (u32) blend;
    }

    func_808013F8_chfantasyeyeball(actor);

    func_8010C93C(actor, actor->position, 0.75f);

    if (actor->unk70_10 != 9 && actor->unk70_10 != 0xC && actor->unk64_20) {
        func_80801378_chfantasyeyeball(actor);
    }
}

// Enter a new state.
void func_80800950_chfantasyeyeball(Actor *actor, s32 state)
{
    ActorMarker *partner_id;

    switch (state) {
        case 2:
            if (!flag_getValue(FLAG2_6EC_CCL_EYEBALLUS_JIGGIUM_PLANT_ALERT_CUTSCENE)) {
                func_80801290_chfantasyeyeball(actor, 4.0f, 0);
            }
            if (!flag_getValue(FLAG2_6D4_DIALOG_CCL_EYEBALLUS_JIGGIUM_PLANT_PLAYER_IN_AIR)) {
                flag_setValueTrue(FLAG2_6D4_DIALOG_CCL_EYEBALLUS_JIGGIUM_PLANT_PLAYER_IN_AIR);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_141A_DIALOG_EYEBALLUS_JIGGIUM_PLANT_PLAYER_IN_AIR, 0xF, actor->position, ZOOMBOX_SPRITE_22_GRUNTY);
            }
            break;
        case 3:
            FANTASYEYEBALL_DATA(actor)->unkC = func_808016B4_chfantasyeyeball(actor);
            break;
        case 7:
        case 10:
            if (actor->unk64_20 && !flag_getValue(FLAG2_6D5_DIALOG_CCL_EYEBALLUS_JIGGIUM_PLANT_HIT)) {
                flag_setValueTrue(FLAG2_6D5_DIALOG_CCL_EYEBALLUS_JIGGIUM_PLANT_HIT);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_141B_DIALOG_EYEBALLUS_JIGGIUM_PLANT_HIT, 0xF, actor->position, ZOOMBOX_SPRITE_22_GRUNTY);
            }
            sfx_playFadeShorthand(0xB31B5800 + SFX_5B8_UNKNOWN, actor->position, 0x1B5801F4);
            if (actor->unk64_20) {
                func_80800FEC_chfantasyeyeball(actor);
                func_80801290_chfantasyeyeball(actor, 2.708f, 0);
            }
            break;
        case 8:
        case 11:
            func_800C3F48(0x4CBB5800 + SFX_4EE_DISAPPEAR);
            break;
        case 6:
            func_800C3F48(0x4CBB5800 + SFX_4ED_APPEAR);
            _subaddieDll_entrypoint_4(actor, 1);
            func_80801290_chfantasyeyeball(actor, 1.5f, 1);
            break;
        case 9:
        case 12:
            if (actor->unk64_20) {
                partner_id = FANTASYEYEBALL_DATA(actor)->unk1C;
                if (partner_id) {
                    func_80800F78_chfantasyeyeball(actor, actorList_getFromMarker(partner_id));
                } else if (!flag_getValue(FLAG2_6BD_DIALOG_CCL_EYEBALLUS_JIGGIUM_PLANTS_ALL_KILLED)) {
                    flag_setValueTrue(FLAG2_6BD_DIALOG_CCL_EYEBALLUS_JIGGIUM_PLANTS_ALL_KILLED);
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_141C_DIALOG_EYEBALLUS_JIGGIUM_PLANTS_ALL_KILLED, 0xF, actor->position,
                                                  ZOOMBOX_SPRITE_22_GRUNTY);
                }
            }
            actor->unk64_19 = 0;
            FANTASYEYEBALL_DATA(actor)->unk14 = 1.5f;
    }
    func_80102424(actor, state);
}

// Actor event handler.
s32 func_80800B68_chfantasyeyeball(Actor *actor, s32 event, s32 param)
{
    Actor *jiggy;
    Actor *seed;
    f32 angles[2];
    f32 spawn_pos[3];
    f32 dist;
    f32 burst_pos[3];
    Actor *burst_actor;

    switch (event) {
        case EVENT_3F_ACTOR_HIT:
            switch (actor->unk70_10) {
                case 1:
                case 2:
                case 4:
                case 6:
                    func_80800950_chfantasyeyeball(actor, 7);
                    break;
                case 3:
                case 5:
                    func_80800950_chfantasyeyeball(actor, 0xA);
            }
            if (!collectable_isCollected(JIGGY_4C_CCL_EYEBALLUS_JIGGIUM_PLANTS, TYPE_1_JIGGY)) {
                comusic_playTrack(0xE);
            }
            return 1;
        case EVENT_40_ACTOR_KILLED:
            if (FANTASYEYEBALL_DATA(actor)->unk18 <= 0.0f &&
                !actor->unk78_2) {
                sfx_playFadeShorthand(0x3FEFA000 + SFX_49D_SHAKING_MOUTH, actor->position, 0x04B000FA);
            }
            FANTASYEYEBALL_DATA(actor)->unk18 = 2.0f;
            return 1;
        case EVENT_38_GET_FREEZY_CONFIG:
            event_setPointer(D_80801E98_chfantasyeyeball);
            return 7;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (param) {
                case 0:
                    if (!collectable_isCollected(JIGGY_4C_CCL_EYEBALLUS_JIGGIUM_PLANTS, TYPE_1_JIGGY) && !collectable_isSpawned(JIGGY_4C_CCL_EYEBALLUS_JIGGIUM_PLANTS, TYPE_1_JIGGY)) {
                        jiggy = actorList_getFromMarker(func_800D10D4(JIGGY_4C_CCL_EYEBALLUS_JIGGIUM_PLANTS, TYPE_1_JIGGY, actor->position, 3, 0));
                        _subaddielink_entrypoint_1(actor_getAdditionalMem(actor, 0), jiggy->unk0);
                        jiggy->unk74_5 = 0;
                        actor_disableCollision(jiggy);
                    }
                    return 1;
                case 1:
                    func_80801740_chfantasyeyeball(actor, spawn_pos);
                    seed = func_80108528(PROP_483_EYEBALLUS_JIGGIUM_PLANT_SEED, spawn_pos, 0, &actor);
                    character_getCoords(character_getActiveIndex(), spawn_pos);
                    spawn_pos[1] += 40.0f;
                    seed->unk58 = ml_vec3f_distance(seed->position, spawn_pos) / 1200.0f;
                    func_8010D12C(character_getActiveIndex(), spawn_pos, seed->unk58, 0);
                    dist = ml_vec3f_distance(seed->position, spawn_pos);
                    seed->unk58 = dist / 1200.0f;
                    FANTASYEYEBALL3_DATA(seed)->unk1C =
                        ml_map_f(dist, 500.0f, 5000.0f, 100.0f, 600.0f);
                    func_800F18FC(seed->position, spawn_pos, angles);
                    func_800EEBF0(FANTASYEYEBALL3_DATA(seed)->unk10, angles, 1200.0f);
                    return 1;
                case 2:
                    func_80801740_chfantasyeyeball(actor, burst_pos);
                    burst_actor = func_80108528(PROP_483_EYEBALLUS_JIGGIUM_PLANT_SEED, burst_pos, 0, &actor);
                    burst_actor->scale = 3.0f;
                    _chskeletonexplode_entrypoint_7(burst_actor, burst_actor->position);
                    return 1;
            }
            return 0;
        case EVENT_0F_SKELETON_EXPLODE_CREATED:
            burst_actor = actorList_getFromMarker(event_getPointer());
            _chskeletonexplode_entrypoint_3(burst_actor, 3, 2);
            _chskeletonexplode_entrypoint_4(burst_actor, 6);
            return 1;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            modelRender_setAppendageVisibility(3, 1);
            return 1;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            if (((s16 *) &param)[0] == ASSET_141A_DIALOG_EYEBALLUS_JIGGIUM_PLANT_PLAYER_IN_AIR || ((s16 *) &param)[0] == ASSET_141B_DIALOG_EYEBALLUS_JIGGIUM_PLANT_HIT ||
                ((s16 *) &param)[0] == ASSET_141C_DIALOG_EYEBALLUS_JIGGIUM_PLANTS_ALL_KILLED) {
                actor->unk64_19 = 0;
            }
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            if (!_subaddielink_entrypoint_3(actor_getAdditionalMem(actor, 0)) && !collectable_isCollected(JIGGY_4C_CCL_EYEBALLUS_JIGGIUM_PLANTS, TYPE_1_JIGGY) &&
                actor->unk64_20) {
                actor_queueSpawnCall(actor, 0);
            }
            return 1;
    }
    return 0;
}

void func_80800F78_chfantasyeyeball(Actor *from, Actor *to)
{
    Actor *to_copy;
    BaddieLink *from_link;
    from->unk64_20 = 0;
    to_copy = to;
    to->unk64_20 = 1;
    func_80800950_chfantasyeyeball(to, 6);
    from_link = actor_getAdditionalMem(from, 0);
    _subaddielink_entrypoint_5(from_link, actor_getAdditionalMem(to, 0));
}

// Find the lowest-keyed other plant that is still alive.
s32 func_80800FEC_chfantasyeyeball(Actor *actor)
{
    Actor *plants[15];
    s32 count;
    s32 best;
    s32 best_key;
    s32 i;
    s32 key;

    count = _subaddiefind_entrypoint_4(PROP_482_EYEBALLUS_JIGGIUM_PLANT, plants, 15);
    best = -1;
    best_key = 255;
    for (i = 0; i < count; i++) {
        if ((s32) plants[i]->unk70_10 < 7 && actor != plants[i]) {
            key = plants[i]->unk74_7;
            if (key < best_key) {
                best = i;
                best_key = key;
            }
        }
    }
    if (best == -1) {
        FANTASYEYEBALL_DATA(actor)->unk1C = 0;
        return 0;
    }
    FANTASYEYEBALL_DATA(actor)->unk1C = plants[best]->unk0;
    return 1;
}

void func_808010B0_chfantasyeyeball(Actor *actor, f32 *elevation, f32 *yaw)
{
    f32 hit[3];
    f32 start_yaw;
    f32 cam_pos[3];
    f32 end_yaw;
    start_yaw = rand_f() * 360.0f;
    *elevation = rand_f() * 20.0f + 20;
    end_yaw = start_yaw + 360.0f;
    *yaw = start_yaw;
    while (*yaw < end_yaw) {
        func_800EEC30(cam_pos, *elevation, *yaw, 2500.0f);
        ml_vec3f_add(cam_pos, actor->position);
        if (!mapModel_intersectLine(actor->position, cam_pos, hit, 0))
            break;
        *yaw += 30.0f;
    }
}

void func_808011D0_chfantasyeyeball(Actor *actor, f32 pitch, f32 yaw, f32 blend)
{
    f32 cam_rot[3];
    f32 cam_pos[3];
    f32 target[3];

    func_800EEC30(cam_pos, pitch, yaw, 500.0f * blend + 2000.0f);
    ml_vec3f_add(cam_pos, actor->position);
    ml_vec3f_assign_value(target, actor->position[0], actor->position[1] + actor->scale * 224.0f,
                  actor->position[2]);
    func_800A516C(cam_rot, target, cam_pos);
    viewport_setPositionAndRotation(cam_pos, cam_rot);
}

void func_80801290_chfantasyeyeball(Actor *actor, f32 unk_1, s32 skip_lock)
{
    _subaddieDll_entrypoint_4(actor, 1);
    actor->unk58 = 2.708f;
    actor->unk64_19 = 1;
    if (skip_lock == 0) {
        func_800F7B9C(character_getActiveIndex(), 0x6B);
        func_800A50B0(1);
        func_800F82D4(character_getActiveIndex(), 2);
    }
}

void func_80801314_chfantasyeyeball(Actor *actor)
{
    func_800F82D4(character_getActiveIndex(), 0);
    _subaddieDll_entrypoint_4(actor, 0);
    func_800F7B9C(character_getActiveIndex(), 0x6C);
    func_800A50B0(2);
    actor->unk64_19 = 0;
}

void func_80801378_chfantasyeyeball(Actor *actor)
{
    Actor *linked;
    if (!collectable_isCollected(JIGGY_4C_CCL_EYEBALLUS_JIGGIUM_PLANTS, TYPE_1_JIGGY) && actor->unk7C_12) {
        linked = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0));
        if (linked) {
            func_80801740_chfantasyeyeball(actor, linked->position);
            linked->position[1] -= 48.0f;
            func_8010C964(linked);
        }
    }
}

void func_808013F8_chfantasyeyeball(Actor *actor)
{
    Unkfunc_800E0960_1 *bone;
    f32 eye_pos[3];
    f32 player_pos[3];
    f32 angles[2];
    f32 dt;
    f32 wilt;

    bone = func_8010262C(actor->unk0, 3);
    if (bone) {
        dt = time_getDelta();
        if ((s32) actor->unk70_10 < 7) {
            character_getCoords(character_getActiveIndex(), player_pos);
            func_80801740_chfantasyeyeball(actor, eye_pos);
            func_800F18FC(eye_pos, player_pos, angles);
            if (angles[0] < 310.0f && angles[0] > 180.0f) {
                angles[0] = 320.0f;
            }
            if (actor->unk70_10 == 1 || actor->unk70_10 == 4) {
                angles[0] = ml_normalizeAngle_f(80.0f - angles[0]);
            } else {
                angles[0] = ml_normalizeAngle_f(45.0f - angles[0]);
            }
            angles[1] = ml_normalizeAngle_f(angles[1] - actor->rotation[1]);
            actor->unk54 =
                func_800F1FF0(actor->unk54, angles[1], 0.75f, dt * 2.0f, 90.0f * dt);
            actor->unk50 =
                func_800F1FF0(actor->unk50, angles[0], 0.75f, dt * 2.0f, 90.0f * dt);
            func_800E0ACC(bone);
            func_800E0AF0(bone, 1.0f);
            func_800E0AFC(bone, 0x2C, -1.0f, actor->unk50, 0.0f, 0.0f);
            func_800E0AFC(bone, 1, -1.0f, 0.0f, actor->unk54, 0.0f);
            if (!timer_reachedZero_dupe(&FANTASYEYEBALL_DATA(actor)->unk18)) {
                wilt = ml_map_f(FANTASYEYEBALL_DATA(actor)->unk18, 2.0f, 0.0f, 1.0f, 0.0f);
                func_800E0B8C(bone, 1, -1.0f,
                              ml_sin_deg(1800.0f * wilt) * 0.25f * wilt + 1.0f,
                              ml_sin_deg(2520.0f * wilt) * 0.25f * wilt + 1.0f,
                              ml_sin_deg(1080.0f * wilt) * 0.25f * wilt + 1.0f);
            }
        }
    }
}

// Half a unit per plant still alive.
f32 func_808016B4_chfantasyeyeball(Actor *actor)
{
    Actor *plants[10];
    s32 alive = 0;
    s32 i;
    for (i = _subaddiefind_entrypoint_4(PROP_482_EYEBALLUS_JIGGIUM_PLANT, plants, 10) - 1; i >= 0; i--) {
        if ((s32) plants[i]->unk70_10 < 7)
            alive++;
    }
    return alive * 0.5f;
}

void func_80801740_chfantasyeyeball(Actor *actor, f32 out_pos[3])
{
    if (actor->unk7C_12) {
        _subaddieskeleton_entrypoint_1(actor, 4, out_pos);
    } else {
        ml_vec3f_copy(out_pos, actor->position);
        out_pos[1] += actor->scale * 224.0f;
    }
}

s32 func_808017B4_chfantasyeyeball(Actor *actor)
{
    f32 dist;

    dist = (f32) func_8010C754(actor);

    if ((dist > 5000.0f) || (dist < 500.0f)) {
        return 0;
    }

    return func_8010D248();
}

ActorData* chfantasyeyeball_entrypoint_0(void)
{
    return &D_80801F28_chfantasyeyeball;
}
// Seed projectile: per-frame update.
void func_8080182C_chfantasyeyeball(Actor *actor)
{
    f32 prev_pos[3];
    f32 hit_normal[3];
    Emitter *particle;

    if (timer_reachedValueInc(&FANTASYEYEBALL2_DATA(actor)->unkC, 5.0f)) {
        func_80801BC4_chfantasyeyeball(actor, NULL);
        return;
    }

    ml_vec3f_copy(prev_pos, actor->position);

    if (FANTASYEYEBALL2_DATA(actor)->unkC <= actor->unk58) {
        ml_vec3f_translate_scale(FANTASYEYEBALL2_DATA(actor)->unk0, FANTASYEYEBALL2_DATA(actor)->unk10, time_getDelta());
        ml_vec3f_assign_value(actor->position, FANTASYEYEBALL2_DATA(actor)->unk0[0],
                              FANTASYEYEBALL2_DATA(actor)->unk0[1] +
                                  FANTASYEYEBALL2_DATA(actor)->unk1C *
                                      ml_sin_deg(ml_map_f(FANTASYEYEBALL2_DATA(actor)->unkC, 0.0f,
                                                             actor->unk58, 0.0f, 180.0f)),
                              FANTASYEYEBALL2_DATA(actor)->unk0[2]);
    } else {
        FANTASYEYEBALL2_DATA(actor)->unk10[1] += -2000.0f * time_getDelta();
        ml_vec3f_translate_scale(actor->position, FANTASYEYEBALL2_DATA(actor)->unk10, time_getDelta());
    }
    if (func_800BF340(prev_pos, actor->position, hit_normal, 0x20020, actor->scale * 33.0f)) {
        ml_getdiff_vec3f(FANTASYEYEBALL2_DATA(actor)->unk0, actor->position, prev_pos);
        func_800EFDE8(FANTASYEYEBALL2_DATA(actor)->unk0, FANTASYEYEBALL2_DATA(actor)->unk0, hit_normal);
        ml_getdiff_vec3f(FANTASYEYEBALL2_DATA(actor)->unk0, actor->position, FANTASYEYEBALL2_DATA(actor)->unk0);
        func_80801BC4_chfantasyeyeball(actor, FANTASYEYEBALL2_DATA(actor)->unk0);
        return;
    }
    _subaddieaudioloop_entrypoint_4(actor, actor->position, 1, D_80801FB0_chfantasyeyeball);
    particle = func_800B53A4(1);
    func_800BA3FC(particle, rand_iBounded(0, 9) + 0x9DF);
    func_800BABB8(particle, actor->position, NULL, 1.0f, D_80801F70_chfantasyeyeball);
    actor->rotation[0] += actor->unk50 * time_getDelta();
    actor->rotation[1] += actor->unk54 * time_getDelta();
}

// Seed projectile: event handler.
s32 func_80801A50_chfantasyeyeball(Actor *actor, s32 event, s32 param)
{
    f32 player_pos[3];
    Actor *burst_actor;
    switch (event) {
        case EVENT_3E_ACTOR_TOUCHED:
            character_getCoords(character_getActiveIndex(), player_pos);
            func_80801BC4_chfantasyeyeball(actor, player_pos);
            return 1;
        case EVENT_3F_ACTOR_HIT:
            if (((ActorMarker *) param)->unk18_16)
                func_80801BC4_chfantasyeyeball(
                    actor, actorList_getFromMarker((*(ActorMarker **) &param))->position);
            else
                func_80801BC4_chfantasyeyeball(actor, NULL);
            return 1;
        case EVENT_0F_SKELETON_EXPLODE_CREATED:
            burst_actor = actorList_getFromMarker(event_getPointer());
            _chskeletonexplode_entrypoint_3(burst_actor, 3, 2);
            _chskeletonexplode_entrypoint_4(burst_actor, 6);
            actorMarker_mark_delete(actor->unk0);
            return 1;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            modelRender_setAppendageVisibility(3, 1);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            actor->unk54 = rand_fBounded(180.0f, 360.0f);
            actor->unk50 = rand_fBounded(180.0f, 360.0f);
            ml_vec3f_copy(FANTASYEYEBALL2_DATA(actor)->unk0, actor->position);
            FANTASYEYEBALL2_DATA(actor)->unkC = 0.0f;
            return 1;
    }
    return 0;
}

// Burst the seed into debris.
void func_80801BC4_chfantasyeyeball(Actor *actor, f32 *hit_pos)
{
    s32 i;
    Emitter *particle;
    f32 *pos = actor->position;

    for (i = 0; i < 8; i++) {
        particle = func_800BABB8(0, pos, hit_pos != NULL ? hit_pos : pos, 1.0f,
                                D_80801FC0_chfantasyeyeball);
        func_800BA3FC(particle, i + 0x9DF);
        func_800BA22C(particle, 3);
    }
    _chskeletonexplode_entrypoint_7(actor, hit_pos != NULL ? hit_pos : pos);
    sfx_playFadeShorthand(0x7FFF4000 + SFX_41F_ORANGE_SPLAT, pos, 0x4B000FA);
}

ActorData* chfantasyeyeball_entrypoint_1(void)
{
    return &D_80802008_chfantasyeyeball;
}
