#include "common.h"
#include "core2/abilityprogress.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/anim/animationfile.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/theme.h"
#include "core2/rand.h"
#include "ca/pod.h"
#include "ch/introtext.h"
#include "ch/switch.h"
#include "core1/init.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/modelbin.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/asset.h"
#include "core2/vec3farray.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "db/morph.h"
#include "fx/ripple.h"
#include "gc/goto.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} LakemonsterData;

#define LAKEMONSTER_DATA(a) ((LakemonsterData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x10];
    /* 0x1C */ f32 unk1C;
} LakemonsterData2;

#define LAKEMONSTER2_DATA(a) ((LakemonsterData2 *) (a)->actorData)

typedef struct {
    u8 pad_0[0xC];
    f32 local_0[3];
    u8 pad_1[0x26];
    u8 local_1;
    u8 local_2;
} LakeMonsterEffectState;
typedef struct {
    s32 local_0;
    s32 local_1;
} LakeMonsterEffectBones;
extern void func_8008F9C4(f32 *, f32);
extern void _chlakemonster_entrypoint_1(Emitter *, f32 *);
#ifdef AVOID_UB
#define func_801015D0_raw actor_predrawMethod
#else
// actor_predrawMethod, declared void for this file's calls.
void func_801015D0_raw(Actor *);
#endif
typedef struct {
    f32 local_0[5];
} LakeMonsterEventRange;
typedef struct {
    f32 local_0[2];
} LakeMonsterEventPair;
typedef struct {
    /* 0x00 */ f32 local_0[3];
    /* 0x0C */ f32 local_1[3];
    /* 0x18 */ f32 local_2;
    /* 0x1C */ f32 local_3;
    /* 0x20 */ f32 local_4;
    /* 0x24 */ f32 local_5;
    /* 0x28 */ f32 local_6;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ u8 pad30[0xC];
    /* 0x3C */ u8 unk3C;
    /* 0x3D */ u8 local_7;
    /* 0x3E */ u8 local_8;
    /* 0x3F */ u8 local_9;
} LakeMonsterLocal;
typedef struct {
    f32 local_0[3];
} LakeMonsterAnimationPoints;
void func_80801494_chlakemonster(Actor *actor, s32 state);

void func_80800C88_chlakemonster(Actor *actor);
void func_80800064_chlakemonster(Actor *actor);
void func_80800000_chlakemonster(Actor *actor);
s32 func_808016B0_chlakemonster(Actor *actor, s32 event_id, s32 event_data);
void func_80801A60_chlakemonster(Actor *actor);
void func_808018AC_chlakemonster(Actor *arg0);
void func_80801834_chlakemonster(Actor *actor);
s32 func_80801E60_chlakemonster(Actor *actor, s32 event_id, s32 param_2);
void func_80801EE4_chlakemonster(Actor *arg0);
void func_80801EA8_chlakemonster(Actor *actor);
s32 func_80801EEC_chlakemonster(Actor *actor, s32 event_id, s32 param_2);

ActorAnimation D_80801FF0_chlakemonster[8] = {
    {0.0f, 0, 0},
    {51.0f, ASSET_169_ANIM_CHOMPASAURUS_IDLE, 68},
    {17.0f, ASSET_169_ANIM_CHOMPASAURUS_IDLE, 66},
    {7.7f, ASSET_1FD_ANIM_CHOMPASAURUS_SPIT_OUT, 66},
    {2.4f, ASSET_1FE_ANIM_CHOMPASAURUS_SWALLOW, 66},
    {7.7f, ASSET_1FD_ANIM_CHOMPASAURUS_SPIT_OUT, 132},
    {51.0f, ASSET_169_ANIM_CHOMPASAURUS_IDLE, 68},
    {17.0f, ASSET_169_ANIM_CHOMPASAURUS_IDLE, 2},
};
s16 D_80802030_chlakemonster[10] = {19, SFX_54F_CHOMPASAURUS_UNKNOWN, 13, 243, 256, 24, 1, 2500, 5000, 0};
s16 D_80802044_chlakemonster[10] = {19, SFX_54E_UNKNOWN, 13, 243, 256, 24, 1, 2500, 5000, 0};
s16 D_80802058_chlakemonster[18] = {19, SFX_551_UNKNOWN, 13, 204, 230, 24, 1, 2500, 5000, 0, 19, SFX_4EF_UNKNOWN, 24, 1, 2500, 5000, 0, 0};
s16 D_8080207C_chlakemonster[8] = {19, SFX_554_CHOMPASAURUS_SWALLOW, 24, 1, 2500, 5000, 0, 0};
s16 D_8080208C_chlakemonster[12] = {19, SFX_550_CHOMPASAURUS_BREATHE, 13, 217, 243, 22, 16000, 1, 2500, 5000, 0, 0};
s16 D_808020A4_chlakemonster[12] = {19, SFX_550_CHOMPASAURUS_BREATHE, 13, 271, 296, 22, 16000, 1, 2500, 5000, 0, 0};
s16 D_808020BC_chlakemonster[12] = {19, SFX_3ED_BUBBLE_POP, 13, 102, 128, 22, 12000, 1, 2500, 5000, 0, 0};
f32 D_808020D4_chlakemonster[3] = {0.0f, -1.9e+03f, 0.0f};
s16 D_808020E0_chlakemonster[20] = {29, ASSET_9F3_MODEL_WATER_DROP, 32, -1, -332, 27, -3500, -3500, 7, 1, 21, 0, 204, 43, 128, 256, 22, 4096, 0, 0};
s16 D_80802108_chlakemonster[18] = {29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, -32766, 34, 128, 128, 1408, 1920, 21, 51, 128, 43, 25, 64, 0, 0};
s16 D_8080212C_chlakemonster[18] = {29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, -32766, 34, 0, 0, 460, 640, 21, 0, 128, 43, 409, 512, 0, 0};
s16 D_80802150_chlakemonster[18] = {29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, -32766, 34, 0, 0, 204, 384, 21, 0, 76, 43, 409, 512, 0, 0};
LakeMonsterEffectBones D_80802174_chlakemonster[8] = {0x4, 0x9, 0x9, 0xB, 0xB, 0xA, 0xA, 0x5,
                                                      0x5, 0x7, 0x7, 0x8, 0x8, 0x6, 0x6, 0x4};
LakeMonsterEventRange D_808021B4_chlakemonster = {{0.059f, 0.41f, 0.78f, 0.94f, -1.0f}};
LakeMonsterEventPair D_808021C8_chlakemonster = {{0.24f, -1.0f}};
LakeMonsterEventRange D_808021D0_chlakemonster = {{0.61f, 0.67f, 0.697f, 0.75f, -1.0f}};
LakeMonsterEventPair D_808021E4_chlakemonster = {{0.023f, -1.0f}};
LakeMonsterAnimationPoints D_808021EC_chlakemonster = {{0.55f, 0.75f, -1.0f}};
f32 D_808021F8_chlakemonster[3] = {0.0f, -1900.0f, 0.0f};
ActorData D_80802204_chlakemonster = {MARKER_2E5_CHOMPASAURUS, PROP_300_CHOMPASAURUS, ASSET_6D5_MODEL_CHOMPASAURUS, 1, D_80801FF0_chlakemonster, func_80800C88_chlakemonster, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{8, 1132}}, func_80800064_chlakemonster, NULL,
    0, 0, func_80800000_chlakemonster, actor_new, {{-32640, 2}}, func_808016B0_chlakemonster,
    NULL};
s16 D_8080224C_chlakemonster[40] = {
    29, ASSET_9D9_SPRITE_BUBBLE, 22, 4, 27, 150, 150, 7, 1, 21, 0, 204, 32, -1, -257, 47, 64, 64, 0, 0, 25, 0, 51, 43,
    128, 192, 34, 12, 25, 38, 89, 44, -40, 400, -40, 40, 500, 40, 0, 0
};
s16 D_8080229C_chlakemonster[22] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 42, 0, 25, 384, 384, 21, 51, 179, 22, 512, 32, -15164, -160, 34, 128, 192, 384, 640,
    0, 0
};
s16 D_808022C8_chlakemonster[12] = {518, 19, SFX_3EC_CCW_DOOR_OPENING, 10, 37, 22, 0, 1, 2500, 5000, 0, 0};
ActorData D_808022E0_chlakemonster = {MARKER_2E6_TDL_INSIDE_MOUNTAIN_LAKE_PLATFORM, PROP_301_TDL_INSIDE_MOUNTAIN_LAKE_PLATFORM, ASSET_74B_MODEL_TDL_INSIDE_MOUNTAIN_LAKE_PLATFORM, 1, NULL, func_80801A60_chlakemonster, func_80105834, actor_draw,
    0x1770, 0, 0.0f, 0, 0, {{0, 3072}}, func_808018AC_chlakemonster, NULL, 0, 0,
    func_80801834_chlakemonster, actor_new, {{-32760, 1026}}, func_80801E60_chlakemonster,
    NULL};
ActorData D_80802328_chlakemonster = {MARKER_2E7_TDL_LAKE_PLATFORM_SWITCH, PROP_370_TDL_LAKE_PLATFORM_SWITCH, ASSET_94B_MODEL_TDL_LAKE_PLATFORM_SWITCH, 1, D_8011A298, _chswitch_entrypoint_13, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, func_80801EE4_chlakemonster, _chswitch_entrypoint_0,
    0, 0, func_80801EA8_chlakemonster, actor_new, {{-32760, 3072}}, func_80801EEC_chlakemonster,
    NULL};

// Chompa: lurk/leap/swallow state machine, warp into its belly, splash particles.
void func_80800000_chlakemonster(Actor *actor)
{
    ml_vec3f_assign_value(actor->position, 0.0f, -3050.0f, 0.0f);
    if (_glcutDll_entrypoint_20()) {
        func_80801494_chlakemonster(actor, 7);
    } else {
        func_80801494_chlakemonster(actor, 1);
    }
}

void func_80800064_chlakemonster(Actor *actor)
{
    actor_reallocAdditionalMem(actor, 0, 0);
    func_800FDC28(0);
}

void func_80800090_chlakemonster(Actor *actor, f32 *from, f32 *to, s32 count)
{
    Emitter *emitter;
    f32 value;

    emitter = func_800B53A4(count);
    value = actor->scale;
    func_800BA7C4(emitter, value * 0.02f, value * 0.15f);
    value = actor->scale;
    func_800BA7FC(emitter, value * 0.05f, value * 0.1f);
    value = actor->rotation[1];
    func_800BA994(emitter, -45, (s16) (s32) (value - 25.0f), 25, -25, (s32) (value + 25.0f),
                  75);
    func_800BABB8(emitter, actor->position, 0, 1.0f, D_808020E0_chlakemonster);
    func_800BA1D0(emitter, from, to, count);
}

void func_808001C0_chlakemonster(Actor *actor)
{
    // Matching: unused local needed for the match.
    s32 pad0;
    Emitter *emitter;
    f32 pos[3];
    LakeMonsterLocal *state;
    state = actor_getAdditionalMem(actor, 0);
    emitter = func_800B53A4(2);
    ml_vec3f_copy(pos, LAKEMONSTER_DATA(actor)->unk10);
    ml_translateAngleDist_3D(pos, state->local_4, state->local_3 - 30.0f, 150.0f);
    // Matching: `0x20 * 0` is needed for the match.
    func_800BABB8(emitter, pos, 0x20 * 0, 1.0f, D_80802108_chlakemonster);
    func_800BA994(emitter, (s16) (s32) (state->local_4 - 10.0f),
                  (s16) (s32) (state->local_3 - 10.0f),
                  (s16) (s32) (actor->scale * 150.0f), (s32) (state->local_4 + 10.0f),
                  (s32) (state->local_3 + 10.0f), (s32) (actor->scale * 300.0f));
    func_800BA22C(emitter, 2);
}

void func_808002FC_chlakemonster(Actor *actor)
{
    Emitter *emitter;
    LakeMonsterLocal *state;

    emitter = func_800B53A4(6);
    state = actor_getAdditionalMem(actor, 0);
    func_800BABB8(emitter, LAKEMONSTER_DATA(actor)->unk10, NULL, 1.0f, D_8080212C_chlakemonster);
    func_800BA994(emitter, (s16) (state->local_4 - 10.0f), (s16) (state->local_3 - 10.0f),
                  (s16) (actor->scale * 100.0f), (s32) (state->local_4 + 10.0f),
                  (s32) (state->local_3 + 10.0f), (s32) (actor->scale * 200.0f));
    func_800BA22C(emitter, 6);
}

void func_80800404_chlakemonster(Actor *actor)
{
    f32 pos[3];
    Emitter *emitter;
    LakeMonsterLocal *state;
    emitter = func_800B53A4(3);
    state = actor_getAdditionalMem(actor, 0);
    func_800DBEFC(actor->unk0->unk4, 0xC, pos);
    func_800BABB8(emitter, pos, 0, 1.0f, D_80802150_chlakemonster);
    func_800BA994(emitter, (s16) (state->local_4 - 5.0f - 15.0f), (s16) (state->local_3 - 5.0f - 25.0f),
                  (s16) (actor->scale * 50.0f), (s32) (state->local_4 + 5.0f - 15.0f),
                  (s32) (state->local_3 + 5.0f - 25.0f), (s32) (actor->scale * 100.0f));
    func_800BA22C(emitter, 3);
    emitter = func_800B53A4(3);
    func_800DBEFC(actor->unk0->unk4, 0xD, pos);
    func_800BABB8(emitter, pos, 0, 1.0f, D_80802150_chlakemonster);
    func_800BA994(emitter, (s16) (state->local_4 - 5.0f - 15.0f), (s16) (state->local_3 - 5.0f + 25.0f),
                  (s16) (actor->scale * 50.0f), (s32) (state->local_4 + 5.0f - 15.0f),
                  (s32) (state->local_3 + 5.0f + 25.0f), (s32) (actor->scale * 100.0f));
    func_800BA22C(emitter, 3);
}

void func_8080064C_chlakemonster(Actor *actor)
{
    LakeMonsterEffectState *state;
    f32 start[3];
    f32 end[3];
    s32 index;

    state = actor_getAdditionalMem(actor, 0);
    index = rand_iBounded(4, 7);
    func_800DBEFC(actor->unk0->unk4, D_80802174_chlakemonster[index].local_0, start);
    func_800DBEFC(actor->unk0->unk4, D_80802174_chlakemonster[index].local_1, end);
    if (state->local_2) {
        ml_vec3f_add(start, state->local_0);
        ml_vec3f_add(end, state->local_0);
    }
    func_80800090_chlakemonster(actor, start, end, rand_iBounded(1, 3) + state->local_1);
}

void func_80800724_chlakemonster(Actor *actor)
{
    ModelBin *base;
    s16 text_id;
    LakeMonsterLocal *state;

    base = actor_getModel(actor->unk0);
    text_id = 0;
    state = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 2:
            text_id = ASSET_1F2_ANIM_CHOMPASAURUS_IDLE_MORPH;
            break;
        case 3:
            text_id = ASSET_1F3_ANIM_CHOMPASAURUS_SPIT_OUT_MORPH;
            break;
        case 4:
            text_id = ASSET_1F4_ANIM_CHOMPASAURUS_SWALLOW_MORPH;
            break;
    }
    if (text_id) {
        func_800E02F8(asset_load(text_id), func_80101F24(actor), 0, 0x2A, 0x2D,
                      &state->unk2C);
    }
    _dbmorph_entrypoint_3(modelbin_getMorph(base), func_80103CB8(actor, base),
                          modelbin_getVtxList(base), 1, &state->unk2C);
}

void func_80800838_chlakemonster(Actor *actor)
{
    ModelBin *base;
    DbMorph *unk_0;
    VertexList *morph;
    VertexList *unk_1;

    base = actor_getModel(actor->unk0);
    unk_0 = modelbin_getMorph(base);
    morph = func_80103CB8(actor, base);
    unk_1 = modelbin_getVtxList(base);
    func_80800724_chlakemonster(actor);
    func_801015D0_raw(actor);
    morph->dirty = 1;
    if (func_800AE0E8(actor->unk0->unk10)) {
        _dbmorph_entrypoint_4(unk_0, morph, unk_1, 1,
                              func_800AE080(actor->unk0->unk10));
    }
}

void func_808008E8_chlakemonster(Actor *actor)
{
    LakeMonsterLocal *state;
    state = actor_getAdditionalMem(actor, 0);
    if (state->local_5 <= 0.0f) {
        _subaddieaudioquick_entrypoint_2(actor, LAKEMONSTER_DATA(actor)->unk10,
                                         D_80802030_chlakemonster);
        state->local_5 = 2.5f;
    } else {
        state->local_5 -= time_getDelta();
    }
}

void func_80800968_chlakemonster(Actor *actor)
{
    LakeMonsterLocal *state;

    state = actor_getAdditionalMem(actor, 0);
    if (state->local_6 <= 0.0f) {
        _subaddieaudioquick_entrypoint_2(actor, LAKEMONSTER_DATA(actor)->unk10,
                                         D_80802044_chlakemonster);
        state->local_6 = 1.5f;
    }
}

// Swallows the player and warps into Chompa's belly.
void func_808009CC_chlakemonster(void)
{
    func_800F7C9C(character_getActiveIndex(), 0x95, 0x116, 0xA);
    _gcgoto_entrypoint_1(0x123, 1);
    flag_setValueTrue(FLAG2_6E8_TDL_CHOMPASAURUS_PLAYER_SWALLOWED);
}

void func_80800A14_chlakemonster(Actor *actor, s32 param_1, s32 do_effect)
{
    LakeMonsterLocal *state;
    LakeMonsterEventRange range_0;
    LakeMonsterEventPair pair_0;
    LakeMonsterEventRange range_1;
    LakeMonsterEventPair pair_1;
    f32 anim_time;
    state = actor_getAdditionalMem(actor, 0);
    if (do_effect) {
        func_8080064C_chlakemonster(actor);
    }
    if (actor->unk7C_12) {
        range_0 = *&D_808021B4_chlakemonster;
        pair_0 = *&D_808021C8_chlakemonster;
        range_1 = *&D_808021D0_chlakemonster;
        pair_1 = *&D_808021E4_chlakemonster;
        anim_time = func_80101F24(actor);
        if (func_80101E4C(actor, range_1.local_0)) {
            _subaddieaudioquick_entrypoint_2(actor, LAKEMONSTER_DATA(actor)->unk10,
                                             D_80802058_chlakemonster);
            state->local_2 = 0.85f;
        } else if (func_80101E4C(actor, pair_0.local_0)) {
            func_808008E8_chlakemonster(actor);
            func_808001C0_chlakemonster(actor);
        } else if (func_80101E4C(actor, range_0.local_0)) {
            func_80800968_chlakemonster(actor);
        } else if (!func_80101E4C(actor, pair_1.local_0)) {
            if (func_80101E14(actor, 0.965f)) {
                _subaddieaudioquick_entrypoint_2(actor, LAKEMONSTER_DATA(actor)->unk10,
                                                 D_8080207C_chlakemonster);
                func_80018820(0, 2.0f, 0.25f);
                if (param_1) {
                    event_sendToActorsOfType(PROP_501_CHOMPAS_LUNCH, EVENT_BC_CHOMPAS_LUNCH_EATEN, 0);
                } else {
                    state->local_7 = 1;
                    func_8009086C(0);
                }
            } else if (func_80101DDC(actor) && param_1 == 0) {
                func_808009CC_chlakemonster();
            }
        }
        if (anim_time > 0.24f && anim_time < 0.31f && globalTimer_getTimeMasked(0xF)) {
            func_808001C0_chlakemonster(actor);
        }
    }
}

void func_80800C88_chlakemonster(Actor *actor)
{
    extern LakeMonsterAnimationPoints D_808021EC_chlakemonster;
    extern f32 D_808021F8_chlakemonster[3];
    extern s16 D_8080208C_chlakemonster[12];
    extern s16 D_808020A4_chlakemonster[12];

    LakeMonsterLocal *state;
    s32 splash;

    state = actor_getAdditionalMem(actor, 0);
    splash = 0;

    if (state != 0) {
        if (actor->unk7C_12) {
            f32 vec_a[3];
            f32 vec_b[3];
            f32 vec_c[3];
            f32 vec_d[3];
            func_800DBEFC(actor->unk0->unk4, 8, vec_a);

            func_800DBEFC(actor->unk0->unk4, 0xB, vec_b);

            if (ml_vec3f_distance_sq(vec_a, vec_b) > 12000.0f) {
                if (state->local_8 == 0) {
                    state->local_8 = 10;
                }

                splash = 1;
            }

            func_800DBEFC(actor->unk0->unk4, 5, LAKEMONSTER_DATA(actor)->unk10);

            func_800DBEFC(actor->unk0->unk4, 4, vec_c);

            ml_vec3f_add(LAKEMONSTER_DATA(actor)->unk10, vec_c);

            ml_vec3f_apply_scale(LAKEMONSTER_DATA(actor)->unk10, 0.5f);

            if (state->local_9 != 0) {
                ml_getdiff_vec3f(state->local_1, LAKEMONSTER_DATA(actor)->unk10, state->local_0);

                ml_vec3f_copy(state->local_0, LAKEMONSTER_DATA(actor)->unk10);

                ml_vec3f_apply_scale(state->local_1, 2.0f);

                ml_vec3f_add(LAKEMONSTER_DATA(actor)->unk10, state->local_1);
            } else {
                ml_vec3f_copy(state->local_0, LAKEMONSTER_DATA(actor)->unk10);

                state->local_9 = 1;
            }

            func_800DBEFC(actor->unk0->unk4, 0xB, vec_c);

            func_800DBEFC(actor->unk0->unk4, 8, vec_d);

            ml_vec3f_add(vec_c, vec_d);
            ml_vec3f_apply_scale(vec_c, 0.5f);

            state->local_3 = func_800F1DF4(LAKEMONSTER_DATA(actor)->unk10, vec_c);

            state->local_4 = -func_800F1828(LAKEMONSTER_DATA(actor)->unk10, vec_c);
        }

        if (state->local_8 > 0) {
            state->local_8--;
        }
    }

    switch (actor->unk70_10) {
        case 1: {
            s32 next_state;
            s32 is_ready;
            s32 has_ability;
            if (func_8010CAC0(D_808020D4_chlakemonster, 0xBE)) {
                if (activePlayer_isStable()) {
                    next_state = 6;

                    is_ready = activePlayer_getTransformationBit() == 1;
                    has_ability = ability_getValue(ABILITY_15_BREEGULL_BLASTER);
                    if (is_ready && has_ability) {
                        if (!flag_getValue(FLAG_1B9_DIALOG_TDL_CHOMPASAURUS_INTRO)) {
                            _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 2, 1, 0);

                            flag_setValueTrue(FLAG_1B9_DIALOG_TDL_CHOMPASAURUS_INTRO);
                            next_state = 2;
                        } else {
                            next_state = 4;
                        }
                    }

                    func_80801494_chlakemonster(actor, next_state);
                }
            }
            break;
        }
        case 2:
            if (func_80090298()) {
                func_80090840(LAKEMONSTER_DATA(actor)->unk10);
            }

            func_80800A14_chlakemonster(actor, 0, splash);

            if (actor->unk7C_12 && state->local_7 != 0) {
                func_800907C0(LAKEMONSTER_DATA(actor)->unk10);
            }
            break;

        case 3: {
            LakeMonsterAnimationPoints points;
            f32 offset[3];

            points = D_808021EC_chlakemonster;

            if (splash != 0) {
                func_8080064C_chlakemonster(actor);
            }

            if (func_80101E14(actor, 0.4f)) {
                func_808008E8_chlakemonster(actor);
                func_808001C0_chlakemonster(actor);
            } else if (func_80101E4C(actor, points.local_0)) {
                func_80800968_chlakemonster(actor);
                func_808001C0_chlakemonster(actor);
            }

            if (func_80101DDC(actor)) {
                func_80801494_chlakemonster(actor, 5);
            }

            if (actor->unk7C_12 && state->local_7 != 0) {
                ml_vec3f_copy(offset, LAKEMONSTER_DATA(actor)->unk10);

                offset[1] -= 275.0f;

                func_800906B0(offset);

                if (func_80101E14(actor, 0.4f)) {
                    func_80090708(0);
                    func_80090590(0x2F, D_808021F8_chlakemonster);
                    func_8009086C(1);

                    state->local_7 = 0;
                }
            }
            break;
        }
        case 4:
            if (func_80090298()) {
                func_80090840(LAKEMONSTER_DATA(actor)->unk10);
            }

            if (splash != 0) {
                func_8080064C_chlakemonster(actor);
            }

            if (func_80101E14(actor, 0.07f)) {
                func_80800968_chlakemonster(actor);
            } else if (func_80101E14(actor, 0.8f)) {
                _subaddieaudioquick_entrypoint_2(actor, LAKEMONSTER_DATA(actor)->unk10,
                                                 D_8080207C_chlakemonster);

                state->local_7 = 1;

                func_8009086C(0);
            } else if (func_80101E14(actor, 0.7f)) {
                func_808008E8_chlakemonster(actor);
            } else if (func_80101DDC(actor)) {
                func_808009CC_chlakemonster();
            }

            if (actor->unk7C_12 && state->local_7 != 0) {
                func_800907C0(LAKEMONSTER_DATA(actor)->unk10);
            }
            break;

        case 5:
            if (!func_8010CB84(D_808020D4_chlakemonster, 0xC8)) {
                func_80801494_chlakemonster(actor, 1);
            }

            break;

        case 7:
            func_80800A14_chlakemonster(actor, 1, splash);
    }

    if (state != 0) {
        if (state->local_5 > 0.0f) {
            state->local_5 -= time_getDelta();
        }

        if (state->local_6 > 0.0f) {
            state->local_6 -= time_getDelta();
        }

        if (actor->unk7C_12) {
            f32 dt;
            f32 anim_time;
            s32 play_step;

            dt = time_getDelta();
            anim_time = func_80101F24(actor);

            if (state->local_5 <= 0.0f && state->local_6 <= 0.0f) {
                play_step = 0;

                switch (func_801022E4(actor)) {
                    case 0x169:
                        if (anim_time < 0.61f || anim_time > 0.77f) {
                            play_step = 1;
                        }
                        break;

                    case 0x1FD:
                    case 0x1FE:
                        play_step = 1;
                }

                if (play_step != 0) {
                    if (state->local_2 > 0.0f) {
                        state->local_2 -= dt;
                    } else {
                        state->local_2 = 2.5f;

                        if (actor->unk64_19) {
                            _subaddieaudioquick_entrypoint_2(
                                actor, LAKEMONSTER_DATA(actor)->unk10, D_8080208C_chlakemonster);

                            if (splash != 0) {
                                func_808002FC_chlakemonster(actor);
                            } else {
                                func_80800404_chlakemonster(actor);
                            }

                            actor->unk64_19 = 0;
                        } else {
                            _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                             D_808020A4_chlakemonster);

                            actor->unk64_19 = 1;
                        }
                    }
                }
            }
        }
    }
}

void func_808013E8_chlakemonster(Actor *actor)
{
    func_8008F8B0();
    func_8008F964(D_808020D4_chlakemonster);
    func_8008F8D8(0);
    func_8008F938(1);
    func_8008F904(&actor_sendGotoDone, actor->unk0);
    func_8008F9C4(D_808020D4_chlakemonster, 0.75f);
}

void func_80801448_chlakemonster(Actor *actor, s32 text_id, s32 flags)
{
    flags |= 7;
    _subaddiedialog_entrypoint_11(actor->unk0, text_id, flags, actor->position, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
    actor->unk74_30 = 1;
}

void func_80801494_chlakemonster(Actor *actor, s32 state)
{
    LakeMonsterLocal *data;
    data = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 1:
            actor_reallocAdditionalMem(actor, 0, 0x40);
            data = actor_getAdditionalMem(actor, 0);
            data->unk3C = 0;
            data->local_7 = 0;
            data->local_8 = 0;
            data->local_2 = 0.0f;
            func_80090658(1);
            actor->unk64_16 = 1;
            break;

        case 2:
            func_800FDC28(0);
    }

    func_80102424(actor, state);
    switch (state) {
        case 7:
            func_80101EE4(actor, 0.35f);
            return;

        case 1:
            actor->unk64_16 = 0;
            func_80090658(0);
            actor_reallocAdditionalMem(actor, 0, 0);
            return;

        case 2:
            func_808013E8_chlakemonster(actor);
            func_800FDC28(1);
            _capod_entrypoint_13(actor->unk0, 0, 6, 0x20);
            return;

        case 3:
            _capod_entrypoint_13(actor->unk0, 0, 8, 0x10);
            func_800F7B9C(character_getActiveIndex(), 0x96);
            data->local_7 = 1;
            func_8009086C(0);
            func_80090658(0);
            func_80090708(2);
            return;

        case 4:
            func_808013E8_chlakemonster(actor);
            _capod_entrypoint_13(actor->unk0, 0, 0xa, 0x20);
            return;

        case 5:
            actor->unk64_16 = 0;
            return;

        case 6:
            func_80090658(0);
            actor->unk64_16 = 0;
            if (ability_getValue(ABILITY_15_BREEGULL_BLASTER) == 0) {
                func_80801448_chlakemonster(actor, ASSET_1819_DIALOG_CHOMPASAURUS_NEED_BREEGULL_BLASTER, 0);
                return;
            }
            func_80801448_chlakemonster(actor, ASSET_180E_DIALOG_CHOMPASAURUS_NEED_BOTH, 0);

        case 0:
            return;
    }
}

s32 func_808016B0_chlakemonster(Actor *actor, s32 event_id, s32 event_data)
{
    switch (event_id) {
        case EVENT_32_PLAYER_GOTO_DONE:
            func_80090708(2);
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            actor->unk74_30 = 0;
            if (*(s16 *) &event_data == ASSET_180E_DIALOG_CHOMPASAURUS_NEED_BOTH)
                func_80801494_chlakemonster(actor, 5);
            break;
        case EVENT_49_MAP_LOADED:
            if (flag_getAndSetValue(FLAG2_6E8_TDL_CHOMPASAURUS_PLAYER_SWALLOWED, 0))
                func_80801494_chlakemonster(actor, 3);
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_80800838_chlakemonster(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chlakemonster_entrypoint_0(void)
{
    return &D_80802204_chlakemonster;
}
// Platform rising from the lake (bubbles, ripples, loop sound) and the switch that raises it.
void func_80801790_chlakemonster(Actor *actor, s32 new_state)
{
    u32 cur_state;

    func_80101FDC(actor, new_state);
    cur_state = actor->unk70_10;
    switch (cur_state) {
        case 1:
            actor->position[1] = -1000.0f;
            return;
        case 3:
            actor->unk7C_14 = 0;
            actor->position[1] = 0.0f;
            return;
        case 2:
            _capod_entrypoint_13(actor->unk0, 0, 0, 0x10);
            LAKEMONSTER2_DATA(actor)->unk1C = 0.0f;
            actor->unk50 = 50.0f;
    }
}

void func_80801834_chlakemonster(Actor *actor)
{
    ml_vec3f_copy(LAKEMONSTER2_DATA(actor)->unk0, actor->position);
    ml_vec3f_assign_value(actor->position, 0.0f, 0.0f, 0.0f);
    if (flag_getValue(FLAG_187_TDL_INSIDE_MOUNTAIN_LAKE_PLATFORM_RAISED)) {
        func_80801790_chlakemonster(actor, 3);
    } else {
        func_80801790_chlakemonster(actor, 1);
    }
}

void func_808018AC_chlakemonster(Actor *arg0) 
{
}
void chlakemonster_entrypoint_1(Emitter *param_0, f32 *param_1)
{
    _fxripple_entrypoint_0(0, param_1);
}

void chlakemonster_entrypoint_2(f32 *from, f32 *to, f32 param_2, f32 param_3)
{
    Emitter *emitter;

    emitter = func_800B53A4(6);
    func_800BA568(emitter, (s16) param_3);
    func_800BA544(emitter, _chlakemonster_entrypoint_1);
    if (rand_percentChance(0.5f)) {
        to[0] -= 100.0f;
        from[0] -= 100.0f;
    } else {
        to[0] += 100.0f;
        from[0] += 100.0f;
    }
    func_800BABB8(emitter, to, NULL, 1.0f, D_8080224C_chlakemonster);
    func_800BA1D0(emitter, from, to, 6);
}

void chlakemonster_entrypoint_3(f32 *from, f32 *to, f32 param_2, f32 param_3)
{
    Emitter *emitter;

    emitter = func_800B53A4(3);
    to[1] = to[1] + 200.0f;
    from[1] = from[1] + 200.0f;
    func_800BABB8(emitter, to, 0, 1.0f, D_8080229C_chlakemonster);
    func_800BA1D0(emitter, from, to, 3);
}

void func_80801A60_chlakemonster(Actor *actor)
{
    f32 pos_a[3];
    f32 pos_b[3];

    switch (actor->unk70_10) {
        case 1:
            return;
        case 2:
            if (actor->position[1] >= 0.0f) {
                func_80801790_chlakemonster(actor, 3);
                return;
            }
            actor->position[1] = time_getDelta() * actor->unk50 + actor->position[1];
            actor->unk50 = actor->unk50 + 5.0f;
            if (globalTimer_getTimeMasked(1)) {
                pos_a[1] = actor->position[1] + -3050.0f;
                pos_b[1] = pos_a[1];
                switch (rand_iBounded(0, 3)) {
                    case 0:
                        pos_a[0] = 30.0f;
                        pos_a[2] = 735.0f;
                        pos_b[0] = 504.0f;
                        pos_b[2] = 1423.0f;
                        chlakemonster_entrypoint_2(pos_a, pos_b, 50.0f, -3050.0f);
                        chlakemonster_entrypoint_3(pos_a, pos_b, 50.0f, -3050.0f);
                        break;
                    case 1:
                        pos_b[0] = 504.0f;
                        pos_b[2] = 1423.0f;
                        pos_a[0] = -194.0f;
                        pos_a[2] = 2263.0f;
                        chlakemonster_entrypoint_2(pos_a, pos_b, 50.0f, -3050.0f);
                        chlakemonster_entrypoint_3(pos_a, pos_b, 50.0f, -3050.0f);
                        break;
                    case 2:
                        pos_a[0] = -194.0f;
                        pos_a[2] = 2263.0f;
                        pos_b[0] = 4.0f;
                        pos_b[2] = 3081.0f;
                        chlakemonster_entrypoint_2(pos_a, pos_b, 50.0f, -3050.0f);
                        chlakemonster_entrypoint_3(pos_a, pos_b, 50.0f, -3050.0f);
                }
                if (actor->unk58 <= 0.0f) {
                    _subaddieaudioquick_entrypoint_2(actor, pos_b, D_808020BC_chlakemonster);
                    actor->unk58 = rand_fBounded(1.0f, 2.0f) * 0.15f;
                } else {
                    actor->unk58 = actor->unk58 - time_getDelta();
                }
            }
            if (actor->unk5F == 0) {
                actor->unk5F = sfxsource_runCommandList(0, actor->position, D_808022C8_chlakemonster);
                return;
            }
            if (actor->position[1] < -750.0f) {
                LAKEMONSTER2_DATA(actor)->unk1C =
                    ml_map_f(actor->position[1], -1000.0f, -850.0f, 0.0f, 32000.0f);
            }
            actor->unk54 = ml_map_f(actor->position[1], -1000.0f, 0.0f, 0.05f, 1.0f);
            sfxsource_setVolume(actor->unk5F, (s32) LAKEMONSTER2_DATA(actor)->unk1C);
            sfxsource_setPitch(actor->unk5F, actor->unk54);
            sfxsource_runCommandList(actor->unk5F, LAKEMONSTER2_DATA(actor)->unk0, 0);
            return;
        case 3:
            if (actor->unk5F == 0) {
                return;
            }
            if (LAKEMONSTER2_DATA(actor)->unk1C > 500.0f) {
                LAKEMONSTER2_DATA(actor)->unk1C = LAKEMONSTER2_DATA(actor)->unk1C * 0.7f;
                if (0.05f < actor->unk54) {
                    actor->unk54 = actor->unk54 * 0.7f;
                }
                sfxsource_setVolume(actor->unk5F, (s32) LAKEMONSTER2_DATA(actor)->unk1C);
                sfxsource_setPitch(actor->unk5F, actor->unk54);
                sfxsource_runCommandList(actor->unk5F, LAKEMONSTER2_DATA(actor)->unk0, 0);
                return;
            }
            sfxsource_freeSfxsourceByIndex(actor->unk5F);
            actor->unk5F = 0;
    }
}

s32 func_80801E60_chlakemonster(Actor *actor, s32 event_id, s32 param_2)
{
    if (event_id == EVENT_07_ACTIVATE) {
        func_80801790_chlakemonster(actor, 2);
    } else {
        return 0;
    }
    return 1;
}

ActorData* chlakemonster_entrypoint_4(void)
{
    return &D_808022E0_chlakemonster;
}
void func_80801EA8_chlakemonster(Actor *actor)
{
    _chswitch_entrypoint_14(actor, FLAG_187_TDL_INSIDE_MOUNTAIN_LAKE_PLATFORM_RAISED);
    if (flag_getValue(FLAG_187_TDL_INSIDE_MOUNTAIN_LAKE_PLATFORM_RAISED))
        actor_disableCollision(actor);
}

void func_80801EE4_chlakemonster(Actor *arg0) 
{
}
s32 func_80801EEC_chlakemonster(Actor *actor, s32 event_id, s32 param_2)
{
    if (event_id == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_301_TDL_INSIDE_MOUNTAIN_LAKE_PLATFORM, EVENT_07_ACTIVATE, 0);
        actor_disableCollision(actor);
        goto func_80801EEC_chlakemonster_end;
    }
    return 0;
func_80801EEC_chlakemonster_end:
    return 1;
}

ActorData* chlakemonster_entrypoint_5(void)
{
    return &D_80802328_chlakemonster;
}
