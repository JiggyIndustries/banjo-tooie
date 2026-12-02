#include "common.h"
#include "ca/pod.h"
#include "core2/model/modelbin.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/anim/animtexturecache.h"
#include "core2/vec3farray.h"
#include "core2/meshtween.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/rand.h"
#include "db/morph.h"
#include "id/world.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/deflect.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} FireGenData;

#define FIREGEN_DATA(a) ((FireGenData *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ f32 unk18;
} FireGenData2;

#define FIREGEN2_DATA(a) ((FireGenData2 *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ f32 unk18;
} FireGenData3;

#define FIREGEN3_DATA(a) ((FireGenData3 *) (a)->actorData)

extern f32 func_80101D0C(Actor *);
void func_80800978_chfiregen(Actor *actor, Unk80132ED0 *attacker);
void func_80800B4C_chfiregen(Actor *actor, s32 param_1);
void func_808008F4_chfiregen(Actor *actor, s32 state);

void func_808000EC_chfiregen(Actor *actor);
void func_80800A78_chfiregen(Actor *actor);
s32 func_80800000_chfiregen(Actor *actor, s32 message, s32 data);
void func_80800C44_chfiregen(Actor *actor);
void func_80800E54_chfiregen(Actor *actor);
void func_80800EB8_chfiregen(Actor *actor);
void func_8080110C_chfiregen(Actor *actor);
void func_808012F8_chfiregen(Actor *arg0);
void func_80801300_chfiregen(Actor *actor);

s16 D_80801570_chfiregen[8] = {19, SFX_4B5_MOTOR_RUCKUS, 13, 230, 281, 24, 0, 0};
s16 D_80801580_chfiregen[10] = {0x206, 0x13, SFX_4B4_GENERATOR_RUNNING, 0x16, 0x61A8, 0x1, 0x1F4, 0x1388, 0x0, 0x0};
ActorAnimation D_80801594_chfiregen[4] = {{0.0f, 0, 0}, {10000000.0f, ASSET_1D8_ANIM_GENERATOR_CAVERN_TORCH_BURN, 0}, {0.4f, ASSET_1D8_ANIM_GENERATOR_CAVERN_TORCH_BURN, 0}, {0.6f, ASSET_1D8_ANIM_GENERATOR_CAVERN_TORCH_BURN, 0}};
ActorData D_808015B4_chfiregen = {MARKER_244_GGM_GENERATOR_CAVERN_TORCH, PROP_1AA_GGM_GENERATOR_CAVERN_TORCH_1, ASSET_66C_MODEL_GGM_GENERATOR_CAVERN_TORCH, 1, D_80801594_chfiregen, func_808000EC_chfiregen, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{136, 68}}, NULL, func_80108ED0, 0, 0, func_80800A78_chfiregen,
    actor_new, {{0, 0}}, func_80800000_chfiregen, NULL};
ActorData D_808015FC_chfiregen = {MARKER_244_GGM_GENERATOR_CAVERN_TORCH, PROP_1AC_GGM_GENERATOR_CAVERN_TORCH_2, ASSET_66C_MODEL_GGM_GENERATOR_CAVERN_TORCH, 1, D_80801594_chfiregen, func_808000EC_chfiregen, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{136, 68}}, NULL, func_80108ED0, 0, 0, func_80800A78_chfiregen,
    actor_new, {{0, 0}}, func_80800000_chfiregen, NULL};
ActorData D_80801644_chfiregen = {MARKER_244_GGM_GENERATOR_CAVERN_TORCH, PROP_1AE_GGM_GENERATOR_CAVERN_TORCH_3, ASSET_66C_MODEL_GGM_GENERATOR_CAVERN_TORCH, 1, D_80801594_chfiregen, func_808000EC_chfiregen, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{136, 68}}, NULL, func_80108ED0, 0, 0, func_80800A78_chfiregen,
    actor_new, {{0, 0}}, func_80800000_chfiregen, NULL};
ActorData D_8080168C_chfiregen = {MARKER_244_GGM_GENERATOR_CAVERN_TORCH, PROP_1B0_GGM_GENERATOR_CAVERN_TORCH_4, ASSET_66C_MODEL_GGM_GENERATOR_CAVERN_TORCH, 1, D_80801594_chfiregen, func_808000EC_chfiregen, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{136, 68}}, NULL, func_80108ED0, 0, 0, func_80800A78_chfiregen,
    actor_new, {{0, 0}}, func_80800000_chfiregen, NULL};
ActorData D_808016D4_chfiregen = {MARKER_244_GGM_GENERATOR_CAVERN_TORCH, PROP_1B2_GGM_GENERATOR_CAVERN_TORCH_5, ASSET_66C_MODEL_GGM_GENERATOR_CAVERN_TORCH, 1, D_80801594_chfiregen, func_808000EC_chfiregen, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{136, 68}}, NULL, func_80108ED0, 0, 0, func_80800A78_chfiregen,
    actor_new, {{0, 0}}, func_80800000_chfiregen, NULL};
ActorData D_8080171C_chfiregen = {MARKER_244_GGM_GENERATOR_CAVERN_TORCH, PROP_1B4_GGM_GENERATOR_CAVERN_TORCH_6, ASSET_66C_MODEL_GGM_GENERATOR_CAVERN_TORCH, 1, D_80801594_chfiregen, func_808000EC_chfiregen, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{136, 68}}, NULL, func_80108ED0, 0, 0, func_80800A78_chfiregen,
    actor_new, {{0, 0}}, func_80800000_chfiregen, NULL};
s32 D_80801764_chfiregen[2][3] = {{255, 255, 255}, {100, 40, 0}};
f32 D_8080177C_chfiregen[2] = {100.0f, 300.0f};
s16 D_80801784_chfiregen[28] = {
    25, 1, 6, 8962, 44, 0, 96, 0, 0, 216, 0, 34, 266, 491, 512, 921, 42, 0, 2, 1024, 1792, 21, 76,
    179, 22, 4, 0, 0
};
ActorData D_808017BC_chfiregen = {MARKER_245_GGM_GENERATOR_CAVERN_TORCH_LIGHT, PROP_1AB_GGM_GENERATOR_CAVERN_TORCH_1_LIGHT, 0, 4, NULL, func_80800C44_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_80800E54_chfiregen, NULL, 0, 0, func_80800EB8_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80801804_chfiregen = {MARKER_245_GGM_GENERATOR_CAVERN_TORCH_LIGHT, PROP_1AD_GGM_GENERATOR_CAVERN_TORCH_2_LIGHT, 0, 4, NULL, func_80800C44_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_80800E54_chfiregen, NULL, 0, 0, func_80800EB8_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_8080184C_chfiregen = {MARKER_245_GGM_GENERATOR_CAVERN_TORCH_LIGHT, PROP_1AF_GGM_GENERATOR_CAVERN_TORCH_3_LIGHT, 0, 4, NULL, func_80800C44_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_80800E54_chfiregen, NULL, 0, 0, func_80800EB8_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80801894_chfiregen = {MARKER_245_GGM_GENERATOR_CAVERN_TORCH_LIGHT, PROP_1B1_GGM_GENERATOR_CAVERN_TORCH_4_LIGHT, 0, 4, NULL, func_80800C44_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_80800E54_chfiregen, NULL, 0, 0, func_80800EB8_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_808018DC_chfiregen = {MARKER_245_GGM_GENERATOR_CAVERN_TORCH_LIGHT, PROP_1B3_GGM_GENERATOR_CAVERN_TORCH_5_LIGHT, 0, 4, NULL, func_80800C44_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_80800E54_chfiregen, NULL, 0, 0, func_80800EB8_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80801924_chfiregen = {MARKER_245_GGM_GENERATOR_CAVERN_TORCH_LIGHT, PROP_1B5_GGM_GENERATOR_CAVERN_TORCH_6_LIGHT, 0, 4, NULL, func_80800C44_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_80800E54_chfiregen, NULL, 0, 0, func_80800EB8_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_8080196C_chfiregen = {MARKER_207_GGM_GENERATOR_CAVERN_TORCH_GLOW, PROP_2A7_GGM_GENERATOR_CAVERN_TORCH_1_GLOW, 0, 4, NULL, func_8080110C_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_808012F8_chfiregen, NULL, 0, 0, func_80801300_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_808019B4_chfiregen = {MARKER_207_GGM_GENERATOR_CAVERN_TORCH_GLOW, PROP_2A8_GGM_GENERATOR_CAVERN_TORCH_2_GLOW, 0, 4, NULL, func_8080110C_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_808012F8_chfiregen, NULL, 0, 0, func_80801300_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_808019FC_chfiregen = {MARKER_207_GGM_GENERATOR_CAVERN_TORCH_GLOW, PROP_2A9_GGM_GENERATOR_CAVERN_TORCH_3_GLOW, 0, 4, NULL, func_8080110C_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_808012F8_chfiregen, NULL, 0, 0, func_80801300_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80801A44_chfiregen = {MARKER_207_GGM_GENERATOR_CAVERN_TORCH_GLOW, PROP_2AA_GGM_GENERATOR_CAVERN_TORCH_4_GLOW, 0, 4, NULL, func_8080110C_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_808012F8_chfiregen, NULL, 0, 0, func_80801300_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80801A8C_chfiregen = {MARKER_207_GGM_GENERATOR_CAVERN_TORCH_GLOW, PROP_2AB_GGM_GENERATOR_CAVERN_TORCH_5_GLOW, 0, 4, NULL, func_8080110C_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_808012F8_chfiregen, NULL, 0, 0, func_80801300_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80801AD4_chfiregen = {MARKER_207_GGM_GENERATOR_CAVERN_TORCH_GLOW, PROP_2AC_GGM_GENERATOR_CAVERN_TORCH_6_GLOW, 0, 4, NULL, func_8080110C_chfiregen, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{8, 4}}, func_808012F8_chfiregen, NULL, 0, 0, func_80801300_chfiregen,
    actor_new, {{-32768, 2}}, NULL, NULL};

// Message handler; 0x40 is a hit by an attacker.
s32 func_80800000_chfiregen(Actor *actor, s32 message, s32 data)
{
    u8 unk_0;
    switch (message) {
        case EVENT_1F_ACTOR_PRE_DRAW:
            unk_0 = func_800D731C(actor->unk0->unk14);
            actor_predrawMethod(actor);
            if (unk_0)
                func_800DBE60(unk_0, 0, actor->unk79_4);
            break;
        case EVENT_40_ACTOR_KILLED:
            func_80800978_chfiregen(actor, *(Unk80132ED0 **) &data);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chfiregen_entrypoint_0(void)
{
    return &D_808015B4_chfiregen;
}
ActorData* chfiregen_entrypoint_1(void)
{
    return &D_808015FC_chfiregen;
}
ActorData* chfiregen_entrypoint_2(void)
{
    return &D_80801644_chfiregen;
}
ActorData* chfiregen_entrypoint_3(void)
{
    return &D_8080168C_chfiregen;
}
ActorData* chfiregen_entrypoint_4(void)
{
    return &D_808016D4_chfiregen;
}
ActorData* chfiregen_entrypoint_5(void)
{
    return &D_8080171C_chfiregen;
}
// Torch update: burn timer, flare-ups, smoke and fire sound.
void func_808000EC_chfiregen(Actor *actor)
{
    extern s16 D_80801570_chfiregen[8];
    extern s16 D_80801580_chfiregen[];

    f32 flare_timer;
    f32 dt;
    ModelBin *model;
    VertexList *unk_0;

    dt = func_800D9004();

    _sudeflect_entrypoint_1(actor->position, 80.0f, 0, 75.0f, 10);

    if (actor->unk64_19) {
        FIREGEN_DATA(actor)->unk0 -= dt;

        if (FIREGEN_DATA(actor)->unk0 < 0.0f) {
            FIREGEN_DATA(actor)->unk0 = 0.0;
            actor->unk64_19 = 0;
        }
    } else {
        FIREGEN_DATA(actor)->unk0 += dt;

        if (FIREGEN_DATA(actor)->unk0 > 0.3f) {
            FIREGEN_DATA(actor)->unk0 = 0.3f;
            actor->unk64_19 = 1;
        }
    }

    actor->unk79_4 = (s32) ml_map_f(FIREGEN_DATA(actor)->unk0, 0.0, 0.3f, 0.0f, 4.49f);

    if (dt < actor->unk58) {
        actor->unk58 -= dt;
    } else {
        actor->unk58 = 0.0f;
        FIREGEN_DATA(actor)->unk14 = 0.0f;
    }

    actor->unk6C_0++;

    switch (actor->unk70_10) {
        case 2:
            if (FIREGEN_DATA(actor)->unk18 <= 0.95f) {
                FIREGEN_DATA(actor)->unk18 += 0.05f;
            }

            if (FIREGEN_DATA(actor)->unk1C <= (1.0f - 0.16f)) {
                FIREGEN_DATA(actor)->unk1C += 0.16f;
            }

            actor->unk54 += 0.0075f;

            if (actor->unk54 > (f32) 1.0) {
                actor->unk54 = 1.0;
            }

            if (actor->unk54 < 0.6f) {
                actor->unk54 = 0.6f;
            }

            if (actor->unk5F == 0) {
                actor->unk5F = sfxsource_runCommandList(0, actor->position, D_80801580_chfiregen);
            }

            sfxsource_setPitch(actor->unk5F, actor->unk54);

            sfxsource_runCommandList(actor->unk5F, 0, 0);

            if (actor->unk58 <= 0.0f) {
                _subaddieaudioloop_entrypoint_2(actor);
                func_808008F4_chfiregen(actor, 0);

                actor->unk70_10 = 1;
            }

            if (rand_f() < 0.005f) {
                actor->unk70_10 = 3;

                actor->rotation[0] = 1.0f;

                func_808008F4_chfiregen(actor, 0);
                func_80101CDC(actor, 0.7f);
            }

            if (rand_f() < 0.08f && func_80101E14(actor, 0.1f)) {
                func_80800B4C_chfiregen(actor, 3);

                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80801570_chfiregen);
            }

            if (rand_f() < 0.25f) {
                func_80800B4C_chfiregen(actor, 1);
            }
            break;
        case 1:
            if (FIREGEN_DATA(actor)->unk18 > 0.02f) {
                FIREGEN_DATA(actor)->unk18 -= 0.02f;
            }

            if (FIREGEN_DATA(actor)->unk1C >= 0.16f) {
                FIREGEN_DATA(actor)->unk1C -= 0.16f;
            }

            if (actor->unk58 != 0.0f) {
                func_808008F4_chfiregen(actor, 1);

                actor->unk70_10 = 2;

                func_80101CDC(actor, 0.4f);
                actor->unk54 = 0.6f;
            }

            flare_timer = func_80101D0C(actor);

            if (flare_timer != 10000000.0f) {
                actor->unk54 -= 0.02f;

                if (actor->unk54 < 0.6f) {
                    actor->unk54 = 0.6f;
                }

                if (actor->unk5F == 0) {
                    actor->unk5F = sfxsource_runCommandList(0, actor->position, D_80801580_chfiregen);
                }
                sfxsource_setPitch(actor->unk5F, actor->unk54);

                sfxsource_runCommandList(actor->unk5F, 0, 0);

                flare_timer += rand_fBounded(0.05f, 0.15f);

                if (flare_timer > 4.0f) {
                    func_80800B4C_chfiregen(actor, 3);

                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                     D_80801570_chfiregen);

                    flare_timer = 10000000.0f;

                    _subaddieaudioloop_entrypoint_2(actor);
                }

                func_80101CDC(actor, flare_timer);
            }
            break;
        case 3:
            if (FIREGEN_DATA(actor)->unk18 > 0.02f) {
                FIREGEN_DATA(actor)->unk18 -= 0.02f;
            }

            if (FIREGEN_DATA(actor)->unk1C >= 0.16f) {
                FIREGEN_DATA(actor)->unk1C -= 0.16f;
            }

            if (rand_f() < 0.03f && func_80101E14(actor, 0.1f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80801570_chfiregen);
            }

            if (actor->unk54 < 0.6f) {
                actor->unk54 = 0.6f;
            }

            if (actor->unk5F == 0) {
                actor->unk5F = sfxsource_runCommandList(0, actor->position, D_80801580_chfiregen);

            } else {
                sfxsource_setPitch(actor->unk5F, actor->unk54 - 0.2f);

                sfxsource_runCommandList(actor->unk5F, 0, 0);
            }

            actor->unk70_10 = 2;

            func_808008F4_chfiregen(actor, 1);
    }

    if (actor->rotation[2] != (*(f32 *) &actor->actorData[6]) && (s32) actor->unk50 != -1) {
        if (FIREGEN_DATA(actor)->unkC < 0.0f) {
            actor->rotation[2] = FIREGEN_DATA(actor)->unk18;
            FIREGEN_DATA(actor)->unkC = 0.25f;
        } else {
            FIREGEN_DATA(actor)->unkC -= dt;
        }
    }

    if (FIREGEN_DATA(actor)->unk1C > 0.02f) {
        model = actor_getModel(actor->unk0);

        unk_0 = func_80103CB8(actor, model);

        _dbmorph_entrypoint_3(modelbin_getMorph(model), unk_0, modelbin_getVtxList(model), 1,
                              &FIREGEN_DATA(actor)->unk1C);
    }
}

// Torch actor id -> scratch flag index (0..5).
s32 func_80800824_chfiregen(Actor *actor)
{
    switch (actor->unk6C_9) {
        case PROP_1AA_GGM_GENERATOR_CAVERN_TORCH_1:
            return GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_0_TORCH_1_LIT;
        case PROP_1AC_GGM_GENERATOR_CAVERN_TORCH_2:
            return GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_1_TORCH_2_LIT;
        case PROP_1AE_GGM_GENERATOR_CAVERN_TORCH_3:
            return GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_2_TORCH_3_LIT;
        case PROP_1B0_GGM_GENERATOR_CAVERN_TORCH_4:
            return GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_3_TORCH_4_LIT;
        case PROP_1B2_GGM_GENERATOR_CAVERN_TORCH_5:
            return GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_4_TORCH_5_LIT;
        case PROP_1B4_GGM_GENERATOR_CAVERN_TORCH_6:
            return GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_5_TORCH_6_LIT;
    }
    return 0;
}

// Torch actor id -> cutscene index, -1 if none.
s32 func_80800890_chfiregen(Actor *actor)
{
    switch (actor->unk6C_9) {
        case PROP_1AA_GGM_GENERATOR_CAVERN_TORCH_1:
            return 0;
        case PROP_1AC_GGM_GENERATOR_CAVERN_TORCH_2:
            return 5;
        case PROP_1AE_GGM_GENERATOR_CAVERN_TORCH_3:
            return 8;
        case PROP_1B0_GGM_GENERATOR_CAVERN_TORCH_4:
            return 11;
        case PROP_1B2_GGM_GENERATOR_CAVERN_TORCH_5:
            return 15;
        default:
            return -1;
    }
}

// Sets the torch's flag; the first lighting also plays the camera cutscene (flag 0x678).
void func_808008F4_chfiregen(Actor *actor, s32 state)
{
    s32 cutscene;

    flag_setValue(func_80800824_chfiregen(actor), state);
    if ((state != 0) && (flag_getValue(FLAG2_678_GGM_GENERATOR_CAVERN_TORCH_LIT_CUTSCENE) == 0)) {
        cutscene = func_80800890_chfiregen(actor);
        if (cutscene != -1) {
            flag_setValue(FLAG2_678_GGM_GENERATOR_CAVERN_TORCH_LIT_CUTSCENE, 1);
            _capod_entrypoint_13(actor->unk0, 0, cutscene, 0x10);
        }
    }
}

// Hit: lights the torch if the attacker is class 0x26D; burn time is (id - 50) s, 1.5x when relit quickly.
void func_80800978_chfiregen(Actor *actor, Unk80132ED0 *attacker)
{
    if (attacker->unk24_22 == MARKER_26D_FIRE_EGG) {
        if ((s32) FIREGEN_DATA(actor)->unk14 == 0) {
            actor->unk6C_0 = 0;
        }
        if ((s32) FIREGEN_DATA(actor)->unk14 < 2) {
            FIREGEN_DATA(actor)->unk14 += 1.0f;
            actor->unk58 = (s32) actor->unk74_7 - 50;
        } else if ((s32) FIREGEN_DATA(actor)->unk14 == 2) {
            FIREGEN_DATA(actor)->unk14 += 1.0f;
            if (actor->unk6C_0 < 40) {
                coMusicPlayer_playMusic(14, 0x7FBC);
                actor->unk58 = ((s32) actor->unk74_7 - 50) * 1.5f;
            }
        }
    }
}

void func_80800A78_chfiregen(Actor *actor)
{
    actor->scale = 3.0f;
    actor->unk50 = -1.0f;
    actor->unk64_20 = 0;
    FIREGEN_DATA(actor)->unkC = rand_fBounded(0.0f, 0.25f);
    FIREGEN_DATA(actor)->unk0 = rand_fBounded(0.0f, 1.0f);
    actor->unk64_19 = rand_percentChance(0.5f);
    if (flag_getValue(func_80800824_chfiregen(actor))) {
        actor->unk58 = (s32) actor->unk74_7 - 0x32;
        actor->unk70_10 = 2;
    }
}

// Spawns a smoke particle emitter.
void func_80800B4C_chfiregen(Actor *actor, s32 param_1)
{
    Emitter *emitter;
    f32 pos[3];

    if (actor->unk7C_12) {
        func_800DBEFC(actor->unk0->unk4, 4, pos);
        pos[1] -= 100.0f;
        emitter = func_800B53A4(param_1);
        func_800BA3FC(emitter, rand_percentChance(0.7f) ? ASSET_9DC_SPRITE_SMOKE_2 : ASSET_9CA_SPRITE_SMOKE_3);
        func_800BABB8(emitter, pos, NULL, 1.0f, D_80801784_chfiregen);
        func_800BA22C(emitter, param_1);
    }
}

ActorData* chfiregen_entrypoint_6(void)
{
    return &D_808017BC_chfiregen;
}
ActorData* chfiregen_entrypoint_7(void)
{
    return &D_80801804_chfiregen;
}
ActorData* chfiregen_entrypoint_8(void)
{
    return &D_8080184C_chfiregen;
}
ActorData* chfiregen_entrypoint_9(void)
{
    return &D_80801894_chfiregen;
}
ActorData* chfiregen_entrypoint_10(void)
{
    return &D_808018DC_chfiregen;
}
ActorData* chfiregen_entrypoint_11(void)
{
    return &D_80801924_chfiregen;
}
// Light actor update: fades the dynamic light in or out from the torch flag.
void func_80800C44_chfiregen(Actor *actor)
{
    f32 dt;
    s32 i;
    s32 color[3];

    dt = time_getDelta();
    if (FIREGEN3_DATA(actor)->unkC > 0.0f) {
        FIREGEN3_DATA(actor)->unkC -= dt;
        return;
    }
    if (flag_getValue(actor->unk6C_0)) {
        if (actor->unk70_10 != 3) {
            actor->unk70_10 = 2;
        }
    } else {
        if (actor->unk70_10 != 1) {
            actor->unk70_10 = 4;
        }
    }
    switch (actor->unk70_10) {
        case 2:
            if (FIREGEN3_DATA(actor)->unk18 <= 0.85f) {
                FIREGEN3_DATA(actor)->unk18 += 0.15f;
            } else {
                actor->unk70_10 = 3;
            }
            break;
        case 4:
            if (FIREGEN3_DATA(actor)->unk18 >= 0.08f) {
                FIREGEN3_DATA(actor)->unk18 -= 0.08f;
            } else {
                actor->unk70_10 = 1;
            }
    }
    if (actor->rotation[2] != *(f32 *) &actor->actorData[6]) {
        for (i = 0; i < 3; i++) {
            color[i] =
                (s32) (FIREGEN3_DATA(actor)->unk0[i] * *(f32 *) &actor->actorData[6]);
        }
        light_setColors((s32) actor->unk50, color);
        actor->rotation[2] = FIREGEN3_DATA(actor)->unk18;
        FIREGEN3_DATA(actor)->unkC = 0.15f;
    }
}

void func_80800E54_chfiregen(Actor *actor)
{
    s32 color[3];
    if ((s32) actor->unk50 != -1) {
        ml_vec3f_to_vec3i(color, FIREGEN3_DATA(actor)->unk0);
        light_setColors((s32) actor->unk50, color);
    }
}

// Light actor init: picks the flag index from the actor id and creates the light.
void func_80800EB8_chfiregen(Actor *actor)
{
    s32 light;
    f32 light_color[3];
    s32 color[3];

    FIREGEN3_DATA(actor)->unkC = rand_fBounded(0.0f, 0.15f);
    actor->unk50 = -1.0f;
    switch (actor->unk6C_9) {
        case PROP_1AB_GGM_GENERATOR_CAVERN_TORCH_1_LIGHT:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_0_TORCH_1_LIT;
            break;
        case PROP_1AD_GGM_GENERATOR_CAVERN_TORCH_2_LIGHT:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_1_TORCH_2_LIT;
            break;
        case PROP_1AF_GGM_GENERATOR_CAVERN_TORCH_3_LIGHT:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_2_TORCH_3_LIT;
            break;
        case PROP_1B1_GGM_GENERATOR_CAVERN_TORCH_4_LIGHT:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_3_TORCH_4_LIT;
            break;
        case PROP_1B3_GGM_GENERATOR_CAVERN_TORCH_5_LIGHT:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_4_TORCH_5_LIT;
            break;
        case PROP_1B5_GGM_GENERATOR_CAVERN_TORCH_6_LIGHT:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_5_TORCH_6_LIT;
            break;
    }
    light = func_800C9128(actor->position);
    actor->unk50 = (f32) light;
    func_800C8800(light, light_color);
    ml_vec3f_copy(FIREGEN3_DATA(actor)->unk0, light_color);
    func_800C8900(light, color);
    ml_vec3i_to_vec3f(FIREGEN3_DATA(actor)->unk0, color);
    ml_vec3i_assign_value(color, 0, 0, 0);
    light_setColors((s32) actor->unk50, color);
}

ActorData* chfiregen_entrypoint_12(void)
{
    return &D_8080196C_chfiregen;
}
ActorData* chfiregen_entrypoint_13(void)
{
    return &D_808019B4_chfiregen;
}
ActorData* chfiregen_entrypoint_14(void)
{
    return &D_808019FC_chfiregen;
}
ActorData* chfiregen_entrypoint_15(void)
{
    return &D_80801A44_chfiregen;
}
ActorData* chfiregen_entrypoint_16(void)
{
    return &D_80801A8C_chfiregen;
}
ActorData* chfiregen_entrypoint_17(void)
{
    return &D_80801AD4_chfiregen;
}
// Mesh group animator for this mesh-glow variant.
unkStruct800ECD60 *func_8080105C_chfiregen(Actor *actor)
{
    s32 group_id;

    switch (actor->unk6C_9) {
        case PROP_2AA_GGM_GENERATOR_CAVERN_TORCH_4_GLOW:
            group_id = 0x1AD;
            break;
        case PROP_2AB_GGM_GENERATOR_CAVERN_TORCH_5_GLOW:
            group_id = 0x1AE;
    }
    return _idworld_entrypoint_3(group_id);
}

// Second mesh group animator for this mesh-glow variant.
unkStruct800ECD60 *func_808010B4_chfiregen(Actor *actor)
{
    s32 group_id;

    switch (actor->unk6C_9) {
        case PROP_2AA_GGM_GENERATOR_CAVERN_TORCH_4_GLOW:
            group_id = 0x1B0;
            break;
        case PROP_2AB_GGM_GENERATOR_CAVERN_TORCH_5_GLOW:
            group_id = 0x1B1;
    }
    return _idworld_entrypoint_3(group_id);
}

// Mesh-glow actor update: fades the map-mesh colour groups in or out from the torch flag.
void func_8080110C_chfiregen(Actor *actor)
{
    f32 dt;
    unkStruct800ECD60 *mesh;
    f32 glow[4];

    dt = time_getDelta();
    if (FIREGEN2_DATA(actor)->unkC > 0.0f) {
        FIREGEN2_DATA(actor)->unkC -= dt;
    } else {
        if (flag_getValue(actor->unk6C_0)) {
            if (actor->unk70_10 != 3) {
                actor->unk70_10 = 2;
            }
        } else if (actor->unk70_10 != 1) {
            actor->unk70_10 = 4;
        }
        switch (actor->unk70_10) {
            case 2:
                if (FIREGEN2_DATA(actor)->unk18 <= 0.85f) {
                    FIREGEN2_DATA(actor)->unk18 += 0.15f;
                } else {
                    actor->unk70_10 = 3;
                }
                break;
            case 4:
                if (FIREGEN2_DATA(actor)->unk18 >= 0.08f) {
                    FIREGEN2_DATA(actor)->unk18 -= 0.08f;
                } else {
                    actor->unk70_10 = 1;
                }
        }
        if (actor->rotation[2] != (*(f32 *) &actor->actorData[6])) {
            glow[0] = FIREGEN2_DATA(actor)->unk18;
            glow[1] = FIREGEN2_DATA(actor)->unk18;
            glow[2] = FIREGEN2_DATA(actor)->unk18;
            glow[3] = FIREGEN2_DATA(actor)->unk18;
            mesh = func_8080105C_chfiregen(actor);
            if (mesh) {
                func_800EDDDC(mesh, glow, glow, 5.0f);
            }
            mesh = func_808010B4_chfiregen(actor);
            if (mesh) {
                func_800EDDDC(mesh, glow, glow, 5.0f);
            }
            actor->rotation[2] = FIREGEN2_DATA(actor)->unk18;
            FIREGEN2_DATA(actor)->unkC = 0.15f;
        }
    }
}

void func_808012F8_chfiregen(Actor *arg0) 
{
}
void func_80801300_chfiregen(Actor *actor)
{
    unkStruct800ECD60 *mesh;
    f32 glow[4];

    glow[0] = FIREGEN2_DATA(actor)->unk18;
    glow[1] = FIREGEN2_DATA(actor)->unk18;
    glow[2] = FIREGEN2_DATA(actor)->unk18;
    glow[3] = FIREGEN2_DATA(actor)->unk18;
    FIREGEN2_DATA(actor)->unkC = rand_fBounded(0.0f, 0.15f);
    switch (actor->unk6C_9) {
        case PROP_2A7_GGM_GENERATOR_CAVERN_TORCH_1_GLOW:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_0_TORCH_1_LIT;
            break;
        case PROP_2A8_GGM_GENERATOR_CAVERN_TORCH_2_GLOW:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_1_TORCH_2_LIT;
            break;
        case PROP_2A9_GGM_GENERATOR_CAVERN_TORCH_3_GLOW:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_2_TORCH_3_LIT;
            break;
        case PROP_2AA_GGM_GENERATOR_CAVERN_TORCH_4_GLOW:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_3_TORCH_4_LIT;
            break;
        case PROP_2AB_GGM_GENERATOR_CAVERN_TORCH_5_GLOW:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_4_TORCH_5_LIT;
            break;
        case PROP_2AC_GGM_GENERATOR_CAVERN_TORCH_6_GLOW:
            actor->unk6C_0 = GGM_GENERATOR_CAVERN_SPECIFIC_FLAG_5_TORCH_6_LIT;
            break;
    }
    mesh = func_8080105C_chfiregen(actor);
    if (mesh)
        func_800EDDDC(mesh, glow, glow, 5.0f);
    mesh = func_808010B4_chfiregen(actor);
    if (mesh)
        func_800EDDDC(mesh, glow, glow, 5.0f);
}
