#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EBA250.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDFED0.h"
#include "core2/1E691A0.h"
#include "core2/1EB57A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "su/expressjoint.h"
#include "su/expressmorph.h"
#include "su/expression.h"

// Model table row (see func_80800CF4_suexpression).
typedef struct {
    /* 0x00 */ s16 y_offset;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4;
} ExpressionModel;
// Per-actor expression block. Offsets are relative to the block start.
extern f32 func_800F0E7C(f32, f32);
ExpressionModel *func_80800CF4_suexpression();
void suexpression_entrypoint_15();
void suexpression_entrypoint_16();

// TU-NOTE: the .data of this overlay is defined here in C; values are taken from the ROM.
ExpressionModel D_80800D60_suexpression[200] = {
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x78, 0x0, 0x0}, {0x5A, 0x9, 0x8}, {0x41, 0x0, 0x2},
    {0x41, 0x0, 0x2}, {0x41, 0x0, 0x2}, {0x41, 0x0, 0x2}, {0x41, 0x0, 0x2}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0xA}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x78, 0x0, 0x0}, {0x78, 0x5, 0x0},
    {0xB4, 0x8, 0x2}, {0x64, 0x0, 0x2}, {0x64, 0x0, 0x2}, {0x64, 0x0, 0x2}, {0x64, 0x0, 0x2}, {0x64, 0x0, 0x2},
    {0xC8, 0x0, 0x2}, {0xC8, 0x0, 0x2}, {0x3C, 0x0, 0x2}, {0x5A, 0x0, 0x0}, {0x5A, 0x0, 0x0}, {0x5A, 0x0, 0x0},
    {0xB4, 0xB, 0x2}, {0xFA, 0x0, 0x0}, {0x7D, 0x0, 0x2}, {0x96, 0x0, 0x2}, {0x384, 0x6, 0x3}, {0x64, 0x0, 0x2},
    {0x64, 0x0, 0x2}, {0x8C, 0x0, 0x2}, {0xB4, 0x0, 0x2}, {0xC8, 0x0, 0x2}, {0x3B6, 0x4, 0x3}, {0x0, 0x0, 0x0},
    {0x2BC, 0x7, 0x9}, {0x78, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0xA},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0xB4, 0x0, 0x2}, {0x96, 0x0, 0x2}, {0xF0, 0x0, 0x2}, {0xB4, 0x0, 0x2},
    {0x8C, 0x0, 0x2}, {0xF0, 0x0, 0x2}, {0xB4, 0x0, 0x2}, {0x190, 0x0, 0x0}, {0x28, 0x0, 0x2}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x2}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0xC8, 0x0, 0x2}, {0xC8, 0x0, 0x0}, {0xD2, 0x0, 0x2}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x5, 0x2}, {0x0, 0x0, 0x6}, {0x41, 0x0, 0x2}, {0x41, 0x0, 0x2},
    {0x41, 0x0, 0x2}, {0x41, 0x0, 0x2}, {0x41, 0x0, 0x2}, {0x0, 0x0, 0x9}, {0x0, 0x0, 0x9}, {0x5A, 0x0, 0x8},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x3}, {0x0, 0x0, 0x3}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x3}, {0x0, 0x0, 0x6}, {0x0, 0x0, 0x6}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x50, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x64, 0x0, 0x2}, {0x64, 0x0, 0x2},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x96, 0x0, 0x2}, {0x5A, 0x0, 0x2}, {0x5A, 0x0, 0x2}, {0x64, 0x0, 0x2}, {0x0, 0x0, 0x0}, {0x190, 0x0, 0x2},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x50, 0x0, 0x0}, {0x50, 0x0, 0x0},
    {0x50, 0x0, 0x2}, {0x0, 0x0, 0x0}, {0x78, 0x0, 0x0}, {0xFA, 0x0, 0x2}, {0x78, 0x0, 0x0}, {0x96, 0x0, 0x0},
    {0x96, 0x0, 0x0}, {0x96, 0x0, 0x0}, {0x96, 0x0, 0x0}, {0x96, 0x0, 0x8}, {0x0, 0x0, 0x0}, {0xC8, 0x0, 0x0},
    {0xFA, 0x0, 0x3}, {0x64, 0x0, 0x6}, {0x64, 0x0, 0x2}, {0x64, 0x0, 0x2}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x1F4, 0x0, 0x2}, {0x32, 0x0, 0x2}, {0x96, 0x0, 0x2}, {0x64, 0x0, 0x2},
    {0x64, 0x0, 0x2}, {0x64, 0x0, 0x2}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}, {0x5A, 0x0, 0x2}, {0x78, 0x0, 0x0},
    {0x78, 0x0, 0x2}, {0xC8, 0x0, 0x2}, {0x5A, 0x0, 0x2}, {0x96, 0x0, 0x2}, {0x78, 0x0, 0x2}, {0x78, 0x0, 0x0},
    {0x32, 0x0, 0x2}, {0x32, 0x0, 0x2}, {0x5A, 0x0, 0x2}, {0x78, 0x0, 0x0}, {0x78, 0x0, 0x2}, {0xC8, 0x0, 0x2},
    {0x5A, 0x0, 0x2}, {0x96, 0x0, 0x2}, {0x78, 0x0, 0x2}, {0x78, 0x0, 0x0}, {0x32, 0x0, 0x2}, {0x32, 0x0, 0x2},
    {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0}};

// Head y offset for a model from the model table, 0 if the model has no entry.
f32 suexpression_entrypoint_0(model_id)
u8 model_id;
{
    ExpressionModel *entry;
    // Matching: the duplicated argument is needed for the match.
    entry = func_80800CF4_suexpression(model_id, model_id);
    if (entry == NULL) {
        return 0.0f;
    }
    return (f32) entry->y_offset;
}

int suexpression_entrypoint_1(model_id)
u8 model_id;
{
    ExpressionModel *entry;
    // Matching: `model_id | model_id` is needed for the match.
    entry = func_80800CF4_suexpression(model_id | model_id);
    if (!entry)
        return 0;
    return entry->unk4;
}

// Writes the head position of the actor: bone position if the model table names one, else the
// actor position plus the scaled y offset.
void suexpression_entrypoint_2(u8 model_id, Unk80132ED0 *handle, f32 *out_pos)
{
    Actor *actor;
    ExpressionModel *offsets;

    offsets = func_80800CF4_suexpression(model_id);
    actor = func_80106790(handle);
    if (offsets == NULL) {
        func_80103DFC(actor, out_pos);
    } else if (offsets->unk2) {
        if (actor->unk7C_12) {
            func_800DBEFC(handle->unk4, offsets->unk2, out_pos);
        } else {
            out_pos[0] = actor->position[0];
            out_pos[1] = actor->position[1] + offsets->y_offset * actor->scale;
            out_pos[2] = actor->position[2];
        }
    } else {
        out_pos[0] = actor->position[0];
        out_pos[1] = actor->position[1] + offsets->y_offset * actor->scale;
        out_pos[2] = actor->position[2];
    }
}

// Computes the 4-byte aligned sizes of the morph part, joint part and block header.
void suexpression_entrypoint_3(s16 model_id, s32 *morph_size, s32 *joint_size, s32 *header_size)
{
    *header_size = 0x14;
    *morph_size = _suexpressmorph_entrypoint_0(model_id);
    *joint_size = _suexpressjoint_entrypoint_0(model_id);
    *header_size = (*header_size + 3) & 0x7FFFFFFC;
    *morph_size = (*morph_size + 3) & 0x7FFFFFFC;
    *joint_size = (*joint_size + 3) & 0x7FFFFFFC;
}

void suexpression_entrypoint_4(ExpressionState *block, s16 unk_1)
{
    s16 morph_offset;
    s16 joint_offset;

    morph_offset = block->morph_offset;
    if (morph_offset != 0) {
        _suexpressmorph_entrypoint_3((ExpressMorph *) ((u8 *) block + morph_offset), unk_1);
    }
    joint_offset = block->joint_offset;
    if (joint_offset != 0) {
        _suexpressjoint_entrypoint_1((ExpressJoint *) ((u8 *) block + joint_offset), unk_1);
    }
}

void suexpression_entrypoint_5(ExpressionState *block, s32 unk_1)
{
    s16 morph_offset;

    morph_offset = block->morph_offset;
    if (morph_offset != 0) {
        _suexpressmorph_entrypoint_4((ExpressMorph *) ((u8 *) block + morph_offset), unk_1);
    }
}

// Initializes a freshly allocated block: morph part first, then joint part, after the header.
void suexpression_entrypoint_6(ExpressionState *block, s16 model_id, s32 header_size, s32 morph_size,
                               s32 joint_size)
{
    if (morph_size == 0)
        block->morph_offset = 0;
    else
        block->morph_offset = header_size;
    if (joint_size == 0)
        block->joint_offset = 0;
    else
        block->joint_offset = header_size + morph_size;
    if (block->morph_offset != 0) {
        _suexpressmorph_entrypoint_5((ExpressMorph *) ((u8 *) block + block->morph_offset), model_id);
    }
    if (block->joint_offset != 0) {
        _suexpressjoint_entrypoint_2((ExpressJoint *) ((u8 *) block + block->joint_offset), model_id);
    }
    block->unk6 = 0;
    block->unk4 = 0;
    block->unkA = 0;
    block->unk8 = 0;
    block->split_a = 75;
    block->split_b = 75;
    block->unk12 = 1;
    block->range = 0;
    block->unk13 = 0;
    block->model_id = model_id;
}

// Allocates the expression block in the actor's local slot and stores the slot (index + 1).
ExpressionState *suexpression_entrypoint_7(Actor *actor, u32 slot, s16 model_id)
{
    ExpressionState *block;
    s32 morph_size;
    s32 joint_size;
    s32 header_size;
    suexpression_entrypoint_3(model_id, &morph_size, &joint_size, &header_size);
    block = (ExpressionState *) func_80100074(actor, slot, joint_size + morph_size + header_size);
    suexpression_entrypoint_6(block, model_id, header_size, morph_size, joint_size);
    actor->pad94_18 = slot + 1;
    return block;
}

// Frees the block in the actor's local slot and clears the slot.
void suexpression_entrypoint_8(Actor *actor, s32 slot)
{
    if (actor_getAdditionalMem(actor, slot) != NULL) {
        func_80100074(actor, slot, 0);
    }
    actor->pad94_18 = 0;
}

void suexpression_entrypoint_9(ExpressionState *block)
{
    block->unk12 = 0;
}

// Per-frame update: looks at the player if within range, otherwise decays the look-at.
// target_pos overrides the player position when given.
void suexpression_entrypoint_10(ExpressionState *block, Unk80132ED0 *handle, f32 *target_pos)
{
    f32 player_pos[3];
    Actor *actor;

    if (block->joint_offset)
        _suexpressjoint_entrypoint_3(handle, (ExpressJoint *) ((u8 *) block + block->joint_offset),
                                     block->unk12);
    if (block->morph_offset)
        _suexpressmorph_entrypoint_1((ExpressMorph *) ((u8 *) block + block->morph_offset));
    if (block->unk4 || block->unk6 || block->unk8 || block->unkA) {
        if (target_pos)
            suexpression_entrypoint_15(block, handle, target_pos);
        else if (func_8010D23C() && block->unk13 == 0) {
            actor = func_80106790(handle);
            func_8008FE94(5, player_pos);
            if (block->range == 0 ||
                ml_vec3f_distance_sq(actor->position, player_pos) < (f32) (block->range * block->range)) {
                suexpression_entrypoint_15(block, handle, player_pos);
            } else
                suexpression_entrypoint_16(block, handle);
        } else
            suexpression_entrypoint_16(block, handle);
        if (block->unk13 == 1)
            block->unk13 = 0;
    }
    block->unk12 = 1;
}

s32 suexpression_entrypoint_11(ExpressionState *block, Actor *actor)
{
    s16 morph_offset;
    morph_offset = block->morph_offset;
    if (morph_offset != 0) {
        _suexpressmorph_entrypoint_2((ExpressMorph *) ((u8 *) block + morph_offset), actor);
    }
}

suexpression_entrypoint_12(ExpressionState *block, f32 unk_1, f32 unk_2)
{
    block->unk6 = (u16) (int) unk_1;
    block->unkA = (u16) (int) unk_2;
}

int suexpression_entrypoint_13(ExpressionState *block, f32 *out_a, f32 *out_b)
{
    *out_a = block->unk4;
    *out_b = block->unk8;
}

void suexpression_entrypoint_14(ExpressionState *block, f32 split_a, f32 split_b)
{
    block->split_a = (s8) (u32) (100.0f * split_a);
    block->split_b = (s8) (u32) (100.0f * split_b);
}

// Eases the look-at offsets at +4/+8 toward the direction to the target (head position from
// the model table), clamped by the limits at +6/+A; decays them when the target is outside.
void suexpression_entrypoint_15(block, handle, target) ExpressionState *block;
Unk80132ED0 *handle;
f32 *target;
{
    f32 angle_a;
    f32 angle_b;
    f32 center_a;
    f32 center_b;
    f32 head_pos[3];
    f32 unk_5;
    f32 unk_6;

    center_a = (f32) handle->unk28_23;
    center_b = (f32) handle->unk24_7;
    suexpression_entrypoint_2(block->model_id, handle, head_pos);
    func_800F1E6C(head_pos, target, &angle_a);
    center_a = ml_absNormalizeAngle_f(center_a);
    angle_a = func_800F0E7C(angle_a, center_a);
    unk_6 = (f32) block->unk6;
    if (angle_a < unk_6 + center_a && center_a - unk_6 < angle_a && block->unk6 != 0) {
        unk_6 = (f32) block->unk4;
        if (unk_6 + center_a < angle_a && block->unk4 < block->unk6) {
            unk_5 = (angle_a - (unk_6 + center_a)) * 0.1f;
            block->unk4 = (s32) (unk_6 + unk_5);
            unk_6 = (f32) block->unk4;
        }
        if (angle_a < unk_6 + center_a && -block->unk6 < block->unk4) {
            block->unk4 = (s32) (unk_6 - ((unk_6 + center_a) - angle_a) * 0.1f);
        }
        angle_b = func_800F1828(head_pos, target);
        center_b = ml_absNormalizeAngle_f(center_b);
        unk_5 = func_800F0E7C(angle_b, center_b);
        unk_6 = (f32) block->unkA;
        if (unk_5 < unk_6 + center_b && center_b - unk_6 < unk_5 && block->unkA != 0) {
            unk_6 = (f32) block->unk8;
            if (unk_6 + center_b < unk_5 && block->unk8 < block->unkA) {
                angle_b = (unk_5 - (unk_6 + center_b)) * 0.1f;
                block->unk8 = (s32) (unk_6 + angle_b);
                unk_6 = (f32) block->unk8;
            }
            if (unk_5 < unk_6 + center_b && -block->unkA < block->unk8) {
                block->unk8 = (s32) (unk_6 - ((unk_6 + center_b) - unk_5) * 0.1f);
            }
        }
        if ((f32) block->unkA * 1.5f + center_b <= unk_5 ||
            unk_5 <= center_b - (f32) block->unkA * 1.5f) {
            block->unk8 = (s32) ((f32) block->unk8 * 0.97f);
        }
    }
    if ((f32) block->unk6 * 1.5f + center_a <= angle_a ||
        angle_a <= center_a - (f32) block->unk6 * 1.5f) {
        block->unk4 = (s32) ((f32) block->unk4 * 0.97f);
        block->unk8 = (s32) ((f32) block->unk8 * 0.97f);
    }
}

// Decays the look-at offsets.
void suexpression_entrypoint_16(block, handle) ExpressionState *block;
Unk80132ED0 *handle;
{
    block->unk4 = (s16) (s32) ((f32) block->unk4 * 0.97f);
    block->unk8 = (s16) (s32) ((f32) block->unk8 * 0.97f);
}

int suexpression_entrypoint_17(ExpressionState *block, unsigned int range)
{
    block->range = range;
}

void suexpression_entrypoint_18(ExpressionState *block, unsigned int unk_1)
{
    block->unk13 = unk_1;
}

// Applies the look-at as rotation overrides on bones 0x12 and 1, split by the two weights.
void suexpression_entrypoint_19(ExpressionState *block, Actor *actor)
{
    Unkfunc_800E0960_1 *unk_0;
    unk_0 = func_8010262C(actor->unk0, suexpression_entrypoint_1((u8) block->model_id));

if (unk_0) {
    if (block->joint_offset)
        _suexpressjoint_entrypoint_4((ExpressJoint *) ((u8 *) block + block->joint_offset), actor);
    if (block->unk4 || block->unk6 || block->unk8 || block->unkA) {
        func_800E0AFC(unk_0, 0x12, 1.0f, (-block->unk8 * block->split_b) * 0.01f,
                      (block->unk4 * block->split_a) * 0.01f, 0.0f);
        func_800E0AFC(unk_0, 1, 1.0f, (-block->unk8 * (100 - block->split_b)) * 0.01f,
                      (block->unk4 * (100 - block->split_a)) * 0.01f, 0.0f);
    }
}

}

// Fetches the block from the actor's local slot (0 if the slot is unused).
ExpressionState *suexpression_entrypoint_20(Actor *actor)
{
    int slot;
    // Matching: the do-while wrapper is needed for the match.
    do {
        slot = actor->pad94_18;
        if (slot != 0) {
            return actor_getAdditionalMem(actor, slot - 1);
        }
        return NULL;
    } while (0);
}

// Returns the 6-byte table row for a model (0xC..0xD1), or 0 outside that range.
ExpressionModel *func_80800CF4_suexpression(model_id)
s32 model_id;
{
    u32 index;
    index = model_id - 0xC;

if (index >= 0xC6U) {
    return NULL;
}

return &D_80800D60_suexpression[index];
}
