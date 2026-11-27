#include "gl/spline/funcs.h"

typedef struct {
    u8 pad_0[0x77];
    u8 unk_77_0 : 3;
    u8 unk_77_3 : 1;
    u8 unk_77_4 : 4;
} AF;
typedef struct {
    u16 pad_0;
    s16 pad_1 : 5;
    s16 path_index : 10;
    s16 pad_2 : 1;
    u8 pad_3[8];
    f32 path_t;
} SplineSpawnState;

s32 glsplinefuncs_entrypoint_0(s32 id, s32* index, f32* dist, f32 pos[3], s32 hint, f32* yaw, f32* pitch)
{
    s32 pad;
    GlSplines* splines;
    s16* list;
    GlSplineNodes* nodes;
    GlSplineNode* node;
    GlSplineNode* end;
    s32 i;

    splines = func_800D7400();
    list = handle_getPointer(splines->node_list);
    *yaw = -9999.0f;
    *pitch = -9999.0f;
    if (hint != -1) {
        nodes = handle_getPointer(list[hint]);
        node = nodes->nodes;
        end = nodes->count + nodes->nodes;
        while (node->id != id && node < end) {
            node++;
        }
        if (node < end) {
            if (node->unk4_0 == 1 && node->unkC_0 == 0 && node->unk4_4 == 7) {
                *yaw = node->unkC_23;
                *pitch = node->unk4_7;
            }
            *index = hint;
            *dist = node->unk0;
            func_800C7A68(func_800D7520(hint), node->unk0, pos);
            return TRUE;
        }
    }
    for (i = 0; i < splines->path_count; i++) {
        if (i != hint) {
            nodes = handle_getPointer(list[i]);
            node = nodes->nodes;
            end = nodes->count + nodes->nodes;
            while (node->id != id && node < end) {
                node++;
            }
            if (node < end) {
                if (node->unk4_0 == 1 && node->unkC_0 == 0 && node->unk4_4 == 7) {
                    *yaw = node->unkC_23;
                    *pitch = node->unk4_7;
                }
                *index = i;
                *dist = node->unk0;
                func_800C7A68(func_800D7520(i), node->unk0, pos);
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Callback for chbaddiesetup: spawns the actor at the node and starts it on the spline.
// packed: event id in the low 12 bits, slot in bits 12-17.
void glsplinefuncs_entrypoint_1(s32 spawn_id, s32 packed, s32 path_arg)
{
    s32 id;
    // Matching: unused locals, needed for the match.
    s32 fill0;
    s32 fill1;
    s32 path_index;
    s32 slot;
    f32 t;
    f32 pos[3];
    f32 extra_a;
    f32 extra_b;
    Actor *actor;
    SplineSpawnState *state;
    s32 event_id;
    // Matching: the dead reassignments of the parameters block copy propagation.
    id = spawn_id;
    spawn_id = 0;
    // state holds the path index until the spawned actor's record is fetched.
    state = (SplineSpawnState *) (intptr_t) path_arg;
    path_arg = 0;
    event_id = packed;
    packed = 0;
    slot = (event_id >> 12) & 0x3F;
    event_id &= 0xFFF;
    glsplinefuncs_entrypoint_0(event_id, &path_index, &t, pos, (intptr_t) state, &extra_a,
                               &extra_b);
    actor = actor_spawnWithYaw_f32(id, pos, (s32) extra_a);
    state = (SplineSpawnState *) func_80105494(actor);
    state->path_index = path_index;
    state->path_t = t;
    actor->unk50 = extra_b;
    actor->rotation[0] = extra_b;
    ((AF *) actor)->unk_77_3 = 1;
    if (slot)
        func_800D87D4(actor, slot);
}
