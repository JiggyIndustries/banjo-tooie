#include "gl/spline/node.h"

typedef struct {
    f32 unk_0;
    f32 unk_4;
} SplineNodeActorMotionData;
// Matching: needed for the match.
typedef union {
    Actor *ptr;
    s32 word;
} SplineActorArg;

s16 D_808009B0_glsplinenode[8] = {0, 5, 6, 7, 0, 0, 0, 0};

void glsplinenode_entrypoint_0(s32 arg0, s32 arg1, s32 arg2)
{
    collectable_getCollectedTotal(TYPE_1_JIGGY);
}

// Handles one node passed by the path follower; returns 2 when the actor was moved to another node.
s32 glsplinenode_entrypoint_1(GlSplines *set, SplineActorArg actor,
                              GlSplineNode *node, GlSplineNodes *list)
{
    Unk80105494 *state;
    s32 result;
    s32 new_path_index;
    s32 has_angles;
    // Matching: constant kept in a local for the match.
    s32 one = 1;
    f32 new_t;
    f32 new_pos[3];
    f32 new_yaw;
    f32 new_pitch;
    AnimCtrl *anim;
    GlSplineNode *target;
    GlSplineNode *nodes_end;

    state = func_80105494(actor.ptr);
    result = 0;
    if (node->is_event) {
        switch (node->type) {
            case 0:
                if (node->type0C) {
                    state->script_id = node->type0C;
                    state->script_time = set->time;
                    state->script_pos = 0;
                    state->unk8 = 0.0f;
                }
                break;
            case 7:
                if (node->type7_10.unk3 == 1) {
                    actor.ptr->unk79_0 =
                        node->type7.unk31 == 0
                            ? 2
                            : (one == node->type7.unk31 ? 1 : 0);
                    if (node->type7.unk16) {
                        ((SplineNodeActorMotionData *) actor.ptr->actorData)->unk_0 =
                            node->type7.unk16 * 0.25f;
                    } else {
                        ((SplineNodeActorMotionData *) actor.ptr->actorData)->unk_0 = 0.0f;
                    }
                    ((SplineNodeActorMotionData *) actor.ptr->actorData)->unk_4 = 0.0f;
                }
                if (node->type7C.unk21 == 1) {
                    func_800C04C8(node->type7C.unk13,
                                  node->type7_10.unk4,
                                  node->type7.unk8,
                                  node->type7.unk4, _glsplinenode_entrypoint_0);
                }
                break;
            case 6:
                flag_setValue(node->flag, 1);
            case 2:
            case 3:
            case 4:
            case 5:
                break;
        }
        if (node->value) {
            has_angles =
                _glsplinefuncs_entrypoint_0(node->value, &new_path_index, &new_t,
                                            new_pos, state->path_index, &new_yaw, &new_pitch);
            result = 2;
            state->path_index = new_path_index;
            state->path_t = new_t;
            ml_vec3f_copy(actor.ptr->position, new_pos);
            if (has_angles) {
                if (new_yaw != -9999.0f) {
                    actor.ptr->rotation[1] = new_yaw;
                    actor.ptr->unk54 = actor.ptr->rotation[1];
                }
                if (new_pitch != -9999.0f) {
                    actor.ptr->rotation[0] = new_pitch;
                    actor.ptr->unk50 = actor.ptr->rotation[0];
                }
            }
        }
    } else {
        if (node->unk8_8) {
            if (node->unk10_7) {
                state->unk24_9 = node->value - 0x69;
            } else {
                state->unk20 = (f32) node->value / 4;
            }
        }
        if (node->set_anim) {
            anim = func_80104248(actor.ptr);
            state->anim_duration = (f32) node->anim_time / 4;
            state->anim_id = _seqdat_entrypoint_0(node->anim_seq, 0);
            if (!anim) {
                anim = func_801042B8(actor.ptr);
                anctrl_reset(anim);
            }
            anctrl_setIndex(anim, state->anim_id);
            anctrl_setDuration(anim, state->anim_duration);
            func_8008B188(anim, 1);
            if (anim) {
                anctrl_start(anim);
            }
        }
        func_800D7754(actor.ptr, node->unk4_4);
        // Matching: the self-assignments in the branches below are needed for the match.
        switch (node->type) {
            case 2:
                state->follow_mode = 0;
                if (state->speed < 0.0f) {
                    state->speed = -state->speed;
                } else {
                    state->speed = state->speed;
                }
                func_80101D4C(actor.ptr);
                break;
            case 3:
                state->follow_mode = 0;
                if (state->speed < 0.0f) {
                    state->speed = state->speed;
                } else {
                    state->speed = -state->speed;
                }
                func_80101D4C(actor.ptr);
                break;
            case 4:
                state->follow_mode = 1;
                if (state->speed < 0.0f) {
                    state->speed = -state->speed;
                } else {
                    state->speed = state->speed;
                }
                func_80101D7C(actor.ptr);
                break;
            case 5:
                state->follow_mode = 1;
                if (state->speed < 0.0f) {
                    state->speed = state->speed;
                } else {
                    state->speed = -state->speed;
                }
                func_80101D7C(actor.ptr);
                break;
            case 6:
                state->follow_mode = 2;
        }
        if (node->speed_class) {
            state->unk28_29 = D_808009B0_glsplinenode[node->speed_class];
        }
        if (state->unk28_28 != node->unk10_8) {
            state->unk28_28 = (u16) node->unk10_8; // Matching: the (u16) cast is needed for the match.
        }
        if (node->unk8_9) {
            state->speed =
                func_800D7708(state->path_index, state->path_t, node->unkC_12);
        }
        if (node->target_id) {
            nodes_end = list->count + &list->nodes[0];
            for (target = &list->nodes[0];
                 target->id != (s32) node->target_id && // Matching: the (s32) cast is needed for the match.
                 target < nodes_end;
                 target++) {
            }
            state->seg_flags = node->seg_flags;
            state->unk44_31 = 0;
            state->seg_t_start = node->t;
            state->seg_t_end = target->t;
            if (node->seg_flags & 1) {
                state->seg_yaw_start = node->yaw;
                state->seg_yaw_end = target->yaw;
                state->seg_pitch_start = node->pitch;
                state->seg_pitch_end = target->pitch;
                actor.ptr->rotation[1] = actor.ptr->unk54 = state->seg_yaw_start;
                actor.ptr->rotation[0] = actor.ptr->unk50 = state->seg_pitch_start;
            }
            if (node->seg_flags & 2) {
                state->seg_speed_start = state->speed;
                state->seg_speed_end =
                    func_800C7AE4(func_800D7520(state->path_index), target->t, 1.0f) /
                    ((f32) target->unkC_12 / 4);
            }
        }
        if (!state->unk24_13 && !state->unk28_0 && !state->unk24_6) {
            if (state->unk24_15) {
                actor.ptr->unk54 = node->yaw;
            }
            if (state->unk24_14) {
                actor.ptr->unk50 = node->pitch;
            }
        }
    }
    return result;
}
