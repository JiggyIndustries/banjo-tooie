#include "common.h"
#include "core2/flags_bitfield.h"
#include "core2/actoranctrl.h"
#include "core2/actorlist.h"
#include "core2/anctrl.h"
#include "seq/dat.h"
#include "ch/baddiesetup.h"
#include "ch/introtext.h"
#include "ba/activeplayer.h"
#include "core2/gc/dialog.h"
#include "core2/spline.h"
#include "core2/collectable.h"
#include "core2/asset.h"
#include "core2/actor_array.h"
#include "core2/actorspline.h"
#include "core2/nc/camera_nodemanager.h"
#include "gc/cubesearch.h"
#include "gl/spline/funcs.h"
#include "seq/define.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
} SplineCsData;

#define SPLINECS_DATA(a) ((SplineCsData *) (a)->actorData)

#ifdef AVOID_UB
#define _seqdefine_entrypoint_0_raw _seqdefine_entrypoint_0
#else
// _seqdefine_entrypoint_0 returning a word.
s32 _seqdefine_entrypoint_0_raw(s32);
#endif

typedef struct {
    u32 script_id : 8;
    u32 cmd_index : 13;
    s32 path_index : 10;
    u32 unk_0_31 : 1;
    f32 start_time;
    f32 saved_elapsed;
    f32 path_t;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 anim_duration;
    f32 wait_time;
    u32 anim_index : 15;
    u32 pad_0 : 1;
    u32 unk_24_16 : 1;
    u32 unk_24_17 : 1;
    u32 unk_24_18 : 1;
    u32 unk_24_19 : 4;
    u32 target_slot : 3;
    u32 pad_1 : 6;
    u32 unk_28_0 : 3;
    u32 pad_2 : 3;
    u32 wait_counter : 8;
    u32 pad_3 : 2;
    u32 unk_28_16 : 9;
    u32 unk_28_25 : 1;
    u32 unk_28_26 : 6;
    f32 unk_2C;
} SplineScriptState;
extern void _glsplinecs_entrypoint_0(s32, s32, s32);

// Callback for func_800C04C8 (opcode 41).
void glsplinecs_entrypoint_0(s32 unk_0, s32 unk_1, s32 unk_2)
{
    collectable_getCollectedTotal(TYPE_1_JIGGY);
}

void func_8080002C_glsplinecs(GlSplines *ctx, Actor *actor, s32 arg)
{
    GlSplineFollower *state;

    state = (GlSplineFollower *) func_80105494(actor);
    state->unk40_14 = (u32) actor->rotation[1];
    state->unk40_23 = (arg >> 16) & 0x1FF;
    state->unk40_5 = (u32) actor->rotation[0];
    state->unk44_20 = arg & 0x1FF;
    actor->unk54 = state->unk40_14;
    actor->unk50 = state->unk40_5;
}

void func_80800228_glsplinecs(GlSplines *ctx, Actor *actor, s32 end_time, s32 mode, s32 *script)
{
    GlSplineFollower *state;

    state = (GlSplineFollower *) func_80105494(actor);
    state->unk44_29 = mode;
    if (script[0] == 0x10006) {
        state->unk38 = state->unkC;
        state->unk3C = (f32) end_time / 4000000.0f;
        state->unk44_31 = 0;
    } else if (script[0] == 0x10005) {
        state->unk38 = ctx->time;
        state->unk3C = ctx->time + script[state->unk0_11];
        state->unk44_31 = 1;
    }
}

void func_80800310_glsplinecs(GlSplines *ctx, Actor *actor, s32 end_time, s32 unk_0)
{
    GlSplineFollower *state;
    f32 unk_1;
    state = (GlSplineFollower *) func_80105494(actor);
    state->unk30 = state->unk14;
    unk_1 = func_800C7AE4(func_800D7520(state->unk2_1), end_time / 4000000.0f, 1.0f);
    state->unk34 = unk_1 / (unk_0 * 0.25f);
}

AnimCtrl *func_808003A8_glsplinecs(Actor *this)
{
    AnimCtrl *anctrl;
    anctrl = func_80104248(this);
    if (anctrl == NULL) {
        anctrl = func_801042B8(this);
        anctrl_reset(anctrl);
    }
    return anctrl;
}

// Runs the commands of the actor's spline script that are due. Stops at the first command that
// is not due yet, at a wait, or at the end marker.
void glsplinecs_entrypoint_1(GlSplines *ctx, Actor *actor)
{
    SplineScriptState *state;
    s32 *script;
    u8 *base;

    state = (SplineScriptState *) func_80105494(actor);
    base = asset_load(ctx->script_asset);
    script = (s32 *) (ctx->script_offsets[state->script_id - 1] + base);
    if (state->cmd_index == 0) {
        state->cmd_index = 1;
    }
    if (state->wait_time != 0.0f || state->unk_24_19 != 0 || state->unk_28_16 != 0 ||
        state->wait_counter != 0 || state->unk_2C > 0.0f) {
        return;
    }
    // Resuming after a wait: restore the elapsed time.
    if (state->saved_elapsed != 0.0f) {
        if (script[0] == 0x10005) {
            state->start_time = ctx->time - state->saved_elapsed;
        }
        state->saved_elapsed = 0;
    }
    while (
        script[state->cmd_index + 1] != 2 &&
        ((script[0] == 0x10005 &&
          script[state->cmd_index] <= ctx->time - state->start_time) ||
         (script[0] == 0x10006 && script[state->cmd_index] / 4000000.0f <= state->path_t)) &&
        state->wait_time == 0.0f && state->unk_24_19 == 0 && state->unk_28_16 == 0 &&
        state->wait_counter == 0 && !(state->unk_2C > 0.0f)) {
        switch (script[state->cmd_index + 1] >> 16) {
            case 9:
                func_800D7754(actor, script[state->cmd_index + 1] & 0xFFFF);
                break;
            case 7:
                if (!state->unk_24_18 && !state->unk_28_26 && !state->target_slot &&
                    state->unk_24_16) {
                    actor->unk54 = (f32) (script[state->cmd_index + 1] & 0xFFFF);
                }
                break;
            case 8:
                if (!state->unk_24_18 && !state->unk_28_26 && !state->target_slot &&
                    state->unk_24_17) {
                    actor->unk50 = (f32) (script[state->cmd_index + 1] & 0xFFFF);
                }
                break;
            case 14: {
                AnimCtrl *anctrl;
                anctrl = func_808003A8_glsplinecs(actor);
                state->anim_duration = script[state->cmd_index + 2] / 4000000.0f;
                state->anim_index = _seqdat_entrypoint_0(script[state->cmd_index + 1] & 0xFFFF, 0);
                anctrl_setIndex(anctrl, state->anim_index);
                anctrl_setDuration(anctrl, state->anim_duration);
                func_8008B188(anctrl, 1);
                anctrl_start(anctrl);
                func_8008B10C(anctrl, 0.00001f);
                state->cmd_index++;
                break;
            }
            case 15: {
                AnimCtrl *anctrl;
                f32 seconds;
                anctrl = func_808003A8_glsplinecs(actor);
                seconds = script[state->cmd_index + 2] / 4000000.0f;
                func_8008B1C8(anctrl, seconds);
                state->cmd_index++;
                break;
            }
            case 16: {
                AnimCtrl *anctrl;
                anctrl = func_808003A8_glsplinecs(actor);
                anctrl_setPlaybackType(anctrl, 1);
                break;
            }
            case 17: {
                AnimCtrl *anctrl;
                anctrl = func_808003A8_glsplinecs(actor);
                anctrl_setPlaybackType(anctrl, 2);
                break;
            }
            case 48:
                actor->unk64_19 = script[state->cmd_index + 1] & 0xFFFF;
                break;
            case 56:
                func_80105BE0(actor, script[state->cmd_index + 1] & 0xFFFF);
                break;
            case 54:
                actor->unk7A_9 = script[state->cmd_index + 1] & 0xFFFF;
                break;
            case 55:
                actor->unk74_0 =
                    script[state->cmd_index + 1] & 0xFFFF;
                break;
            case 53: {
                f32 value;
                value = 0;
                if (script[state->cmd_index + 1] & 0xFFFF) {
                    value = 5.0f;
                }
                func_8010FD38(func_8008FFE8(), value);
                break;
            }
            case 52:
                flag_setValueTrue(CS_SPECIFIC_FLAG_0_SCENE_FINISHED);
                break;
            case 18:
                state->unk_14 = func_800D7708(state->path_index, state->path_t,
                                                 script[state->cmd_index + 1] & 0xFFFF);
                break;
            // Move the actor to the node with this event id.
            case 21: {
                s32 path;
                f32 t;
                f32 pos[3];
                f32 extra_a;
                f32 extra_b;
                _glsplinefuncs_entrypoint_0(script[state->cmd_index + 1] & 0xFFFF, &path,
                                            &t, pos, state->path_index, &extra_a,
                                            &extra_b);
                state->path_index = path;
                state->path_t = t;
                actor->position[0] = pos[0];
                actor->position[1] = pos[1];
                actor->position[2] = pos[2];
                break;
            }
            case 40: {
                int value;
                int abs_value;
                value = ((script[state->cmd_index + 1] & 0xFFFF) & 0x8000)
                               ? (script[state->cmd_index + 1] & 0xFFFF) | 0xFFFF0000
                               : (script[state->cmd_index + 1] & 0xFFFF);
                abs_value = value >= 0 ? value : -value;
                actor->unk79_0 =
                    value < 0 ? 2 : (value > 0 ? 1 : 0);
                if (abs_value) {
                    SPLINECS_DATA(actor)->unk0 = abs_value * 0.25f;
                } else {
                    SPLINECS_DATA(actor)->unk0 = 0;
                }
                SPLINECS_DATA(actor)->unk4 = 0;
                break;
            }
            case 49:
                _subaddiefade_entrypoint_1(actor, script[state->cmd_index + 1] & 0xFFFF);
                break;
            case 41: {
                func_800C04C8(script[state->cmd_index + 1] & 0xFFFF,
                              (script[state->cmd_index + 2] >> 24) & 0x3F,
                              script[state->cmd_index + 2] & 0xFFFF,
                              (script[state->cmd_index + 2] >> 16) & 0xF,
                              _glsplinecs_entrypoint_0);
                state->cmd_index++;
                break;
            }
            case 27: {
                flag_setValue(
                    _seqdefine_entrypoint_0_raw((script[state->cmd_index + 1] & 0xFFFF) & 0x3FFF),
                    (script[state->cmd_index + 1] & 0xFFFF) & 0x4000 ? 1 : 0);
                break;
            }
            case 34: {
                actorMarker_mark_delete((script[state->cmd_index + 1] & 0xFFFF) == 0
                                  ? actor->unk0
                                  : ctx->actors[(script[state->cmd_index + 1] & 0xFFFF)]);
                break;
            }
            case 35: {
                actorMarker_mark_delete((script[state->cmd_index + 1] & 0xFFFF) == 0
                                  ? actor->unk0
                                  : ctx->actors[(script[state->cmd_index + 1] & 0xFFFF)]);
                func_800A50B0(2);
                break;
            }
            // Spawn a baddie that follows the spline (glsplinefuncs_entrypoint_1).
            case 36:
                _chbaddiesetup_entrypoint_3(_glsplinefuncs_entrypoint_1,
                                            script[state->cmd_index + 1] & 0xFFFF,
                                            script[state->cmd_index + 2], state->path_index);
                state->cmd_index++;
                break;
            // Wait for arg / 4 time units.
            case 19:
                state->wait_time = (script[state->cmd_index + 1] & 0xFFFF) * 0.25f;
                if (script[0] == 0x10005) {
                    state->saved_elapsed = ctx->time - state->start_time;
                }
                break;
            case 20:
                state->unk_24_19 = (script[state->cmd_index + 1] & 0xFFFF) - 0x69;
                if (script[0] == 0x10005) {
                    state->saved_elapsed = ctx->time - state->start_time;
                }
                break;
            case 31:
                state->unk_2C = (f32) (script[state->cmd_index + 1] & 0xFFFF);
                break;
            case 28:
                state->unk_28_16 = (script[state->cmd_index + 1] & 0xFFFF) + 1;
                state->unk_28_25 = 0;
                if (script[0] == 0x10005) {
                    state->saved_elapsed = ctx->time - state->start_time;
                }
                break;
            case 29:
                state->unk_28_16 = (script[state->cmd_index + 1] & 0xFFFF) + 1;
                state->unk_28_25 = 1;
                if (script[0] == 0x10005) {
                    state->saved_elapsed = ctx->time - state->start_time;
                }
                break;
            case 30:
                flag_setValueTrue(FLAG2_644_SPLINE_HOLD_RELEASED);
                break;
            // Start script script_id on an actor (0 = this actor).
            case 42: {
                s32 script_id;
                s32 actor_id;
                SplineScriptState *target_state;
                Actor *target;
                actor_id = ((script[state->cmd_index + 1] & 0xFFFF) >> 12) & 0x3F;
                script_id = (script[state->cmd_index + 1] & 0xFFFF) & 0xFFF;
                if (actor_id == 0) {
                    target = actor;
                } else {
                    target = actorList_getFromMarker(ctx->actors[actor_id]);
                }
                target_state = (SplineScriptState *) func_80105494(target);
                target_state->script_id = script_id;
                target_state->start_time = ctx->time;
                target_state->cmd_index = 0;
                target_state->saved_elapsed = 0;
                break;
            }
            // Store this actor's handle in actor slot arg.
            case 37:
                ctx->actors[script[state->cmd_index + 1] & 0xFFFF] = actor->unk0;
                break;
            // Pause an actor's script with a huge wait time.
            case 43: {
                SplineScriptState *target_state;
                Actor *target;
                if ((script[state->cmd_index + 1] & 0xFFFF) == 0) {
                    target = actor;
                } else {
                    target =
                        actorList_getFromMarker(ctx->actors[(script[state->cmd_index + 1] & 0xFFFF)]);
                }
                target_state = (SplineScriptState *) func_80105494(target);
                target_state->wait_time = 1700000.0f;
                if (script[0] == 0x10005) {
                    target_state->saved_elapsed = ctx->time - state->start_time;
                }
                break;
            }
            // Resume an actor's script.
            case 44: {
                SplineScriptState *target_state;
                Actor *target;
                if ((script[state->cmd_index + 1] & 0xFFFF) == 0) {
                    target = actor;
                } else {
                    target =
                        actorList_getFromMarker(ctx->actors[(script[state->cmd_index + 1] & 0xFFFF)]);
                }
                target_state = (SplineScriptState *) func_80105494(target);
                target_state->wait_time = 0;
                break;
            }
            case 10: {
                u32 actor_id;
                s32 unk_0;
                Actor *target;
                SplineScriptState *target_state;
                unk_0 = ((script[state->cmd_index + 1] & 0xFFFF) >> 6) & 0x3F;
                actor_id = (script[state->cmd_index + 1] & 0xFFFF) & 0x3F;
                if (actor_id == 0) {
                    target = actor;
                } else {
                    target = actorList_getFromMarker(ctx->actors[actor_id]);
                }
                target_state = (SplineScriptState *) func_80105494(target);
                target_state->unk_28_26 = unk_0;
                target_state->target_slot = 0;
                target_state->unk_24_18 = 0;
                target_state->unk_24_16 = 0;
                target_state->unk_24_17 = 0;
                break;
            }
            case 47:
                func_80090708(script[state->cmd_index + 1] & 0xFFFF ? 0 : 2);
                break;
            // Register the actor or prop with this id in a free slot (id 0 frees the current slot).
            case 11: {
                s32 id;
                Actor *target;
                Prop *prop;
                s32 i;
                id = script[state->cmd_index + 1] & 0xFFFF;
                if (id != 0) {
                    target = _subaddiefind_entrypoint_12(id);
                    prop = NULL;
                    if (target == 0) {
                        prop = _gccubesearch_entrypoint_17(id, NULL);
                    }
                    state->unk_28_26 = 0;
                    state->unk_24_18 = 0;
                    state->unk_24_16 = 0;
                    state->unk_24_17 = 0;
                    for (i = 0; i < 7; i++) {
                        if (!(ctx->slots + i)->in_use) {
                            Unk8012C014Entry *slot = ctx->slots + i;
                            state->target_slot = i + 1;
                            if (target != 0) {
                                slot->in_use = 1;
                                slot->is_prop = 0;
                                slot->handle = target->unk0;
                            } else if (prop != NULL) {
                                slot->in_use = 1;
                                slot->is_prop = 1;
                                _gspropctrl_entrypoint_10(prop, slot->unk2);
                            }
                            i = 7;
                        }
                    }
                } else {
                    ctx->slots[state->target_slot - 1].in_use = 0;
                    state->target_slot = 0;
                }
                break;
            }
            case 13:
                if (script[state->cmd_index + 1] & 0xFFFF) {
                    actor->unk64_18 = 1;
                } else {
                    actor->unk64_18 = 0;
                }
                break;
            // Decrement counter arg (if nonzero) and wait on it.
            case 32: {
                s32 count;
                count = ctx->counters[script[state->cmd_index + 1] & 0xFFFF];
                if (count != 0) {
                    ctx->counters[script[state->cmd_index + 1] & 0xFFFF] = count - 1;
                }
                state->wait_counter = (script[state->cmd_index + 1] & 0xFFFF) + 1;
                if (script[0] == 0x10005) {
                    state->saved_elapsed = ctx->time - state->start_time;
                }
                break;
            }
            // Reset counter arg to its initial value.
            case 33: {
                ctx->counters[(script[state->cmd_index + 1] & 0xFFFF)] =
                    ctx->counter_init[(script[state->cmd_index + 1] & 0xFFFF)];
                break;
            }
            case 12:
                state->unk_28_0 = script[state->cmd_index + 1] & 0xFFFF;
                break;
            case 45:
                func_800C84A4(func_800D7520(state->path_index),
                              script[state->cmd_index + 1] & 0xFFFF ? 1 : 0);
                break;
            case 46:
                func_8009086C(script[state->cmd_index + 1] & 0xFFFF);
                break;
            case 38:
                func_80800228_glsplinecs(ctx, actor, script[state->cmd_index + 3], 1,
                                         script);
                func_8080002C_glsplinecs(ctx, actor, script[state->cmd_index + 2]);
                state->cmd_index += 2;
                break;
            case 39:
                func_80800228_glsplinecs(ctx, actor, script[state->cmd_index + 3], 2,
                                         script);
                func_80800310_glsplinecs(ctx, actor, script[state->cmd_index + 3],
                                         script[state->cmd_index + 2]);
                state->cmd_index += 2;
                break;
            case 51:
                _chintrotext_entrypoint_1(ASSET_18BC_DIALOG_OPENING_STORY_CAPTIONS, script[state->cmd_index + 1] & 0xFFFF, 2, 2);
        }
        // Commands with extra words skip them inside their case.
        state->cmd_index += 2;
    }
    if (script[state->cmd_index + 1] == 2) {
        state->script_id = 0;
        state->cmd_index = 0;
        state->start_time = 0;
        state->saved_elapsed = 0;
    }
}
