#include "common.h"
#include "core1/trig.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorrespawn.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/actorplayer.h"
#include "core2/rand.h"
#include "su/baddieaudioloop.h"
#include "su/baddiejoy.h"
#include "su/baddieskeleton.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} LavaHandData;

#define LAVAHAND_DATA(a) ((LavaHandData *) (a)->actorData)

void func_80800FB4_chlavahand(Actor *actor, GraphicsBuffers *gfx);
void func_808011BC_chlavahand(Actor *skeleton, GraphicsBuffers *gfx, ModelBin *model, s32 bone_index,
                              f32 scale, s32 alpha, s32 unk_6);
void func_80800A30_chlavahand(Actor *actor);
void func_80800910_chlavahand(Actor *actor);

void func_80800124_chlavahand(Actor *actor);
void func_80800D8C_chlavahand(Actor *actor, GraphicsBuffers *position);
void func_80800000_chlavahand(Actor *actor);
s32 func_80800AAC_chlavahand(Actor *actor, s32 event, s32 event_data);
void func_80800E0C_chlavahand(Actor *this);

ActorAnimation D_808012C0_chlavahand[10] = {
    {0.0f, 0, 0},
    {2.2f, ASSET_423_ANIM_HOTHAND_ATTACK, 68},
    {2.2f, ASSET_423_ANIM_HOTHAND_ATTACK, 66},
    {2.2f, ASSET_4B4_ANIM_HOTHAND_3_APPEAR, 66},
    {1.2f, ASSET_424_ANIM_HOTHAND_DIE, 66},
    {1.2f, ASSET_4B5_ANIM_HOTHAND_3_DIE, 66},
    {1.2f, ASSET_424_ANIM_HOTHAND_DIE, 132},
    {1.2f, ASSET_4B5_ANIM_HOTHAND_3_DIE, 132},
    {1.2f, ASSET_424_ANIM_HOTHAND_DIE, 132},
    {2.2f, ASSET_423_ANIM_HOTHAND_ATTACK, 68},
};
Unk80107388Entry D_80801310_chlavahand[5] = {{1, 0}, {6, 0}, {6, 3}, {8, 0}, {9, 0}};
s16 D_80801324_chlavahand[6] = {19, SFX_483_FIRE_CRACKING, 10, 256, 0, 0};
s16 D_80801330_chlavahand[56] = {
    272, 29, ASSET_9DC_SPRITE_SMOKE_2, 24, 0, 19, SFX_600_DRAGON_BROTHER_ATTACK, 2560, 27, 450, 600, 32, -27026, 23240, 34, 51, 51, 512, 768, 21,
    102, 115, 42, 256, 256, 512, 640, 22, 4112, 282, 272, 29, ASSET_927_MODEL_HOTHAND_FLAME_1, 27, 450, 600, 32, -27026, 23295,
    34, 256, 512, 0, 0, 21, 25, 25, 43, 256, 384, 7, 1, 22, 4112, 282, 0
};
s32 D_808013A0_chlavahand[12] = {0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
                                 0x30, 0x31, 0x32, 0x33, 0x34, 0x35};
ActorData D_808013D0_chlavahand = {
    MARKER_109_HFP_LAVA_HAND, PROP_3E9_HFP_LAVA_HAND, ASSET_925_MODEL_HOTHAND_2, 1, D_808012C0_chlavahand, func_80800124_chlavahand, func_80105834,
    func_80800D8C_chlavahand, 0x5DC, 0, 0.0f, 0, 0, {{2, 104}}, NULL, func_80108ED0, 0, 0,
    func_80800000_chlavahand, actor_new, {{-32736, 1025}}, func_80800AAC_chlavahand,
    D_80801310_chlavahand
};
ActorData D_80801418_chlavahand = {MARKER_158_GENERIC, PROP_400_HFP_LAVA_HAND_FLAME, ASSET_927_MODEL_HOTHAND_FLAME_1, 1, NULL, func_80800E0C_chlavahand, func_80105834, func_8010A730,
    0x5DC, 0, 0.0f, 0, 0, {{2, 4100}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 2}}, NULL, NULL};

// Lava hand (Hailfire Peaks): rises from the lava near the player, swipes, burns, sinks when hit by an egg.
void func_80800000_chlavahand(Actor *actor)
{
    actor->unk64_24 = 1;
    actor->unk64_16 = 0;
    actor->unk54 = actor->scale;
}

void func_80800024_chlavahand(Actor *actor)
{
    f32 player_pos[3];
    f32 side;

    actor->unk7A_14 = 1;
    character_getCoords(character_getActiveIndex(), player_pos);
    side = func_800F1F0C(actor->position, player_pos, actor->rotation[1]);
    if (side >= -90.0f && side <= 0.0f) {
        func_80103140(actor, ASSET_925_MODEL_HOTHAND_2, actor->unk0->unk16);
        func_80102424(actor, 2);
    } else if (side <= 90.0f && side > 0.0f) {
        func_80103140(actor, ASSET_92C_MODEL_HOTHAND_3, actor->unk0->unk16);
        func_80102424(actor, 3);
    }
    actor_enableCollision(actor);
}

void func_80800124_chlavahand(Actor *actor)
{
    extern s16 D_80801324_chlavahand[6];

    f32 anim_progress;
    s32 distance;
    f32 progress;
    s32 state;
    f32 fade;
    f32 factor;
    s32 next_state;

    switch (actor->unk70_10) {
        case 1:
            if (actor->unk64_29) {
                if (_subaddiejoy_entrypoint_6(actor, 1)) {
                    func_80800024_chlavahand(actor);
                }
            } else if (timer_reachedZero_dupe(&actor->unk58)) {
                if (func_8010C9FC(actor->position, (s32) ((f32) actor->unk74_7 * 10.0f), 200,
                                  -200)) {
                    func_80800024_chlavahand(actor);
                }
            }

            actor->scale = 0.1f;
            break;

        case 2:
        case 3:
            anim_progress = func_80101F24(actor);
            distance = func_8010C754(actor);

            if (anim_progress <= 0.09f) {
                actor->scale =
                    ml_map_f(anim_progress, 0.0f, 0.09f, 0.1f, actor->unk54);
            } else if (anim_progress >= 0.80f) {
                actor->scale =
                    ml_map_f(anim_progress, 0.80f, 1.0f, actor->unk54, 0.1f);
            } else {
                actor->scale = actor->unk54;
            }

            _subaddieaudioloop_entrypoint_4(actor, actor->position, distance < 1000,
                                            D_80801324_chlavahand);

            factor = ml_map_f((f32) distance, 1000.0f, 0.0f, 0.8f, 1.2f);

            _subaddieaudioloop_entrypoint_0(actor, factor);

            factor = ml_sin_deg(func_80101F24(actor) * 180.0f);

            _subaddieaudioloop_entrypoint_1(actor, (s32) (factor * 16000.0f));

            if (func_80101E14(actor, 0.2f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) +
                                  0x1B5800 + SFX_601_UNKNOWN,
                              actor->position, 0x04B000FA);
            } else if (func_80101E14(actor, 0.52f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.15f, 1.25f) * 1023.0f) << 21) +
                                  0x1B5800 + SFX_601_UNKNOWN,
                              actor->position, 0x04B000FA);
            } else if (func_80101DDC(actor)) {
                if (actor->unk64_29) {
                    actor->unk58 = 1.0f;
                } else {
                    actor->unk58 = 2.0f;
                }

                func_80102424(actor, 1);
                _subaddieaudioloop_entrypoint_2(actor);
            }

            LAVAHAND_DATA(actor)->unk14 = actor->scale * 150.0f;

            LAVAHAND_DATA(actor)->unk18 = actor->scale * 300.0f;
            break;

        case 4:
        case 5:
            progress = func_80101F24(actor);

            if (rand_f() < 0.1f) {
                func_80800A30_chlavahand(actor);
            }

            _subaddieaudioloop_entrypoint_4(actor, actor->position, 1,
                                            D_80801324_chlavahand);

            factor = ml_mapNormal_f(progress, 0.8f, 1.2f);

            _subaddieaudioloop_entrypoint_0(actor, factor);

            _subaddieaudioloop_entrypoint_1(actor, (s32) (progress * 16000.0f));

            actor->scale = func_800F15F8(
                actor->scale, actor->unk54, 0.1f);

            if (func_80101E14(actor, 0.02f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.4f, 1.5f) * 1023.0f) << 21) + 0x1D4800 + SFX_605_DRAGON_BROTHER_DIE,
                              actor->position, 0x04B000FA);
            } else if (func_80101E14(actor, 0.7f)) {
                sfx_playFadeShorthand(0x665F4000 + SFX_601_UNKNOWN, actor->position, 0x04B000FA);
            }

            if (func_80101DDC(actor)) {
                state = actor->unk70_10;

                func_8010A800(actor, 2);
                func_80107070(actor, 2);

                if (state == 4) {
                    next_state = 6;
                } else {
                    next_state = 7;
                }

                func_80102424(actor, next_state);
                break;
            }

            factor = 1.0f + progress;

            LAVAHAND_DATA(actor)->unk14 =
                actor->unk54 * 150.0f * factor;

            LAVAHAND_DATA(actor)->unk18 =
                actor->unk54 * 300.0f * factor;
            break;

        case 6:
        case 7:
            fade = (f32) actor->alpha / 255.0f;

            _subaddieaudioloop_entrypoint_4(actor, actor->position, 1,
                                            D_80801324_chlavahand);

            factor = ml_mapNormal_f(fade, 0.8f, 1.2f);

            _subaddieaudioloop_entrypoint_0(actor, factor);

            _subaddieaudioloop_entrypoint_1(actor, (s32) (fade * 16000.0f));

            if (rand_f() < fade) {
                func_80800A30_chlavahand(actor);
            }

            LAVAHAND_DATA(actor)->unk14 =
                (actor->unk54 * 150.0f * 2.0f) * fade;

            LAVAHAND_DATA(actor)->unk18 =
                (actor->unk54 * 300.0f * 2.0f) * fade;
            break;

        case 8:
            if (actor->unk5F != 0) {
                _subaddieaudioloop_entrypoint_2(actor);
            }

        case 9:
            break;
    }

    func_80800910_chlavahand(actor);
}

void func_80800910_chlavahand(Actor *actor)
{
    f32 light_pos[3];
    s32 light;
    actor->unk64_16 = (s32) actor->unk70_10 >= 2 && (s32) actor->unk70_10 <= 7;
    light = LAVAHAND_DATA(actor)->unk10;
    if (light && !actor->unk64_16) {
        func_800C8B84(light);
        LAVAHAND_DATA(actor)->unk10 = 0;
        light = 0;
    } else if (!light && actor->unk64_16) {
        LAVAHAND_DATA(actor)->unk10 = light_createNew();
        light_setPosition(LAVAHAND_DATA(actor)->unk10, actor->position);
        func_800C8FB0(LAVAHAND_DATA(actor)->unk10, 0xFF, 0xE1, 0xF);
        func_800C8F64(LAVAHAND_DATA(actor)->unk10, 1);
        func_800C8E54(LAVAHAND_DATA(actor)->unk10, LAVAHAND_DATA(actor)->unk14,
                      LAVAHAND_DATA(actor)->unk18);
        func_800C8FE0(LAVAHAND_DATA(actor)->unk10, 1);
        light = LAVAHAND_DATA(actor)->unk10;
    }
    if (light) {
        _subaddieskeleton_entrypoint_0(actor, 0x2D, light_pos);
        light_setPosition(LAVAHAND_DATA(actor)->unk10, light_pos);
        func_800C8E54(LAVAHAND_DATA(actor)->unk10, LAVAHAND_DATA(actor)->unk14,
                      LAVAHAND_DATA(actor)->unk18);
    }
}

void func_80800A30_chlavahand(Actor *actor)
{
    f32 pos[3];
    // BUG: rand_iBounded(0, 0xD) can return 12, one past the table. The N64 reads the ActorData after it, which
    // names no bone, so no puff spawns.
#ifdef AVOID_UB
    s32 index;

    if (actor->unk7C_12 && (index = rand_iBounded(0, 0xD)) < ARRLEN(D_808013A0_chlavahand)
        && _subaddieskeleton_entrypoint_0(actor, D_808013A0_chlavahand[index], pos)) {
#else
    if (actor->unk7C_12 && _subaddieskeleton_entrypoint_0(
                                 actor, D_808013A0_chlavahand[rand_iBounded(0, 0xD)], pos)) {
#endif
        func_800BABB8(0, pos, NULL, actor->scale, D_80801330_chlavahand);
    }
}

s32 func_80800AAC_chlavahand(Actor *actor, s32 event, s32 event_data)
{
    Actor *child;
    f32 offset[3];
    f32 height;

    switch (event) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            child = func_80108528(PROP_400_HFP_LAVA_HAND_FLAME, actor->position, 0, &actor);
            func_80103140(child, ASSET_927_MODEL_HOTHAND_FLAME_1, 0);
            child->unk3C = actor->unk0;
            actor->unk3C = child->unk0;
            child->unk50s = actor->unk0->unk12_1;
            child = func_80108528(PROP_400_HFP_LAVA_HAND_FLAME, actor->position, 0, &actor);
            func_80103140(child, ASSET_926_MODEL_HOTHAND_FLAME_2, 0);
            child->unk3C = actor->unk0;
            child->unk50s = actor->unk0->unk12_1;
            child->unk7C = actor->unk7C;
            return 1;
        case EVENT_40_ACTOR_KILLED:
            if ((s32) actor->unk70_10 == 2) {
                func_80102424(actor, 4);
            } else if (actor->unk70_10 == 3) {
                func_80102424(actor, 5);
            }
            actor->unk7A_14 = 2;
            actor_disableCollision(actor);
            return 1;
        case EVENT_01_EVIL_SPIRIT_POSSESS:
            func_80102424(actor, 1);
            return 1;
        case EVENT_02_EVIL_SPIRIT_RELEASE:
            actor->unk58 = 2.0f;
            func_80102424(actor, 1);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            actor_queueSpawnCall(actor, 0);
            actor->unk7C = (u32) ((actor->unk74_7 * 10.0f) * 1.2f);
            return 1;
        case EVENT_97_EVIL_SPIRIT_ATTACH_POINT:
            height = (1.0f / actor->scale) * 200.0f;
            ml_vec3f_getVecFromYaw(offset, actor->rotation[1], height);
            offset[1] += height;
            event_setVec3(offset);
            return 1;
        default:
            return 0;
    }
}

void func_80800D8C_chlavahand(Actor *actor, GraphicsBuffers *position)
{
    s32 state;

    actor_draw(actor, position);
    if (actor->unk3C && actor->unk7C_12) {
        state = actor->unk70_10;
        if (state >= 2 && state < 8) {
            func_80800FB4_chlavahand(actorList_getFromMarker(actor->unk3C), position);
        }
    }
}

ActorData* chlavahand_entrypoint_0(void)
{
    return &D_808013D0_chlavahand;
}
// Flame child: scales and fades with its parent hand.
void func_80800E0C_chlavahand(Actor *this)
{
    Actor *parent;
    f32 t;

    if (this->unk50s == this->unk3C->unk12_1) {
        parent = actorList_getFromMarker(this->unk3C);
        if (!parent->unk78_2 && 0.2f < parent->scale) {
            switch (parent->unk70_10) {
                case 2:
                case 3:
                    this->scale =
                        ml_sin_deg(func_80101F24(this) * 180.0f) * parent->scale + parent->scale;
                    this->alpha = 0xFF;
                    break;
                case 4:
                case 5:
                    t = func_80101F24(parent);
                    if (t < 0.99f) {
                        this->scale = ml_map_f(t, 0.0f, 1.0f, 1.0f, 2.0f) * parent->scale;
                    }
                    this->alpha = 0xFF;
                    break;
                case 6:
                case 7:
                    this->scale = ml_map_f((u32) parent->alpha, 255.0f, 0.0f, 2.0f, 0.0f) *
                                  parent->scale;
                    this->alpha = parent->alpha;
                    break;
                default:
                    return;
            }
            this->unk64_16 = 1;
        }
    } else {
        actorMarker_mark_delete(this->unk0);
    }
}

void func_80800FB4_chlavahand(Actor *actor, GraphicsBuffers *gfx)
{
    ModelBin *model;
    Actor *skeleton;

    model = asset_load(actor->unk0->unk14);
    skeleton = actorList_getFromMarker(actor->unk3C);
    actor_predrawMethod(actor);
    if (actor->unk0->unk14 == ASSET_927_MODEL_HOTHAND_FLAME_1) {
        func_808011BC_chlavahand(skeleton, gfx, model,0x2A, actor->scale,
                                 actor->alpha, actor->unk7A_14);
        func_808011BC_chlavahand(skeleton, gfx, model,0x2C, actor->scale,
                                 actor->alpha, actor->unk7A_14);
        func_808011BC_chlavahand(skeleton, gfx, model,0x2D, actor->scale,
                                 actor->alpha, actor->unk7A_14);
        func_808011BC_chlavahand(skeleton, gfx, model,0x2F, actor->scale,
                                 actor->alpha, actor->unk7A_14);
        func_808011BC_chlavahand(skeleton, gfx, model,0x30, actor->scale,
                                 actor->alpha, actor->unk7A_14);
        func_808011BC_chlavahand(skeleton, gfx, model,0x32, actor->scale,
                                 actor->alpha, actor->unk7A_14);
    } else {
        func_808011BC_chlavahand(skeleton, gfx, model,0x33, actor->scale,
                                 actor->alpha, actor->unk7A_14);
        func_808011BC_chlavahand(skeleton, gfx, model,0x35, actor->scale,
                                 actor->alpha, actor->unk7A_14);
    }
    actor->unk7C_12 = 1;
}

void func_808011BC_chlavahand(Actor *skeleton, GraphicsBuffers *gfx, ModelBin *model, s32 bone_index,
                              f32 scale, s32 alpha, s32 unk_6)
{
    f32 bone_pos[3];

    _subaddieskeleton_entrypoint_0(skeleton, bone_index, bone_pos);
    modelRender_setAlpha(alpha);
    modelRender_setDepthMode(0x2);
    modelRender_draw(gfx, bone_pos, 0, scale, 0, model);
}

ActorData* chlavahand_entrypoint_1(void)
{
    return &D_80801418_chlavahand;
}
