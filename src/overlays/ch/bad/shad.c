#include "ch/bad/shad.h"

#define SHAD_DATA(arg0) ((ShadActorData*)(arg0->actorData))

s32 func_8080078C_chbadshad(Actor* arg0, Actor* owner);
void func_8080082C_chbadshad(Actor* arg0);
s32 func_8080086C_chbadshad(Actor* arg0, Actor* owner, f32* dist, f32* pos);

typedef struct {
    u8 pad_0[0x70];
    u32 pad_1 : 12;
    u32 unk_70 : 1;
    u32 pad_2 : 19;
    u8 pad_3[4];
    u32 pad_4 : 28;
    u32 unk_78 : 1;
    u32 pad_5 : 3;
} Mass45ShadowActorFlags;
typedef struct {
    u8 pad0[0x7E];
    u16 f : 1;
    u16 pad : 15;
} SignBf7E_0;

u8 *func_80800664_chbadshad(u8 *owner, f32 *pos, f32 scale);
void chbadshad_entrypoint_4(s32 id, s32 scale_in, f32 x, f32 y, f32 z);
f32 func_8080028C_chbadshad(Actor *owner, Actor *shadow, f32 *target_pos);
void func_80800090_chbadshad(Actor* arg0);
void func_808000E0_chbadshad(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chbadshad(Actor* arg0);
void _chbaddiesetup_entrypoint_5_raw(s32, s32, f32, s32, s32, s32);

ActorData D_80800A10_chbadshad = {155, 579, 0x637, 1, NULL, func_80800090_chbadshad, func_80105834, func_808000E0_chbadshad,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chbadshad, func_80107C2C,
    {{-32768, 2}}, NULL, 0, 0};

ActorData* chbadshad_entrypoint_0()
{
    return &D_80800A10_chbadshad;
}

void func_8080000C_chbadshad(Actor* arg0)
{
    Actor* owner;

    func_8010A800(arg0, 5);
    owner = (arg0->unk40 != NULL) ? func_80106790(arg0->unk40) : NULL;
    if (owner != NULL) {
        if (func_80102F74(owner, 0x82000000)) {
            arg0->unk7A_14 = 3;
        } else {
            arg0->unk7A_14 = 2;
        }
    }
}

void func_80800090_chbadshad(Actor* arg0)
{
    if (!arg0->unk64_17) {
        if (SHAD_DATA(arg0)->time < func_8001211C() - 1) {
            func_8080082C_chbadshad(arg0);
        }
    }
}

void func_808000E0_chbadshad(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 scale;
    Actor* owner;
    s32 pad[2];
    f32* sp2C;

    owner = NULL;
    if (arg0->unk64_17) {
        return;
    }
    scale = arg0->scale;
    if (arg0->unk40 != NULL) {
        owner = func_80106790(arg0->unk40);
    }
    if (owner != NULL) {
        func_800DF410(_subaddiefade_entrypoint_0(owner));
    }
    if (owner == NULL || !owner->unk74_26) {
        scale *= ml_map_f(SHAD_DATA(arg0)->dist, 0.0f, 800.0f, 0.53f, 0.18f);
    } else {
        scale *= 0.5f;
    }
    func_800DF470(1);
    func_800DF428(4000.0f);
    func_800DF830(arg0->unk7A_14);
    if (arg0->unk7A_14 == 3) {
        if (func_800DE448(arg0->position, arg0->rotation, scale, NULL, func_801039E4(arg0->unk0))) {
            arg0->unk7C_12 = TRUE;
        } else {
            arg0->unk7C_12 = FALSE;
        }
    } else {
        sp2C = func_80101918(scale);
        if (func_800DE448(arg0->position, arg0->rotation, scale, sp2C, func_801039E4(arg0->unk0))) {
            arg0->unk7C_12 = TRUE;
        } else {
            arg0->unk7C_12 = FALSE;
        }
    }
}

// Computes the floor height at the target position and aligns the shadow to the floor normal.
f32 func_8080028C_chbadshad(Actor *owner, Actor *shadow, f32 *target_pos)
{
    f32 normal[3];
    f32 height;

    height = 0.0f;
    if (!((Mass45ShadowActorFlags *) owner)->unk_78 && !(shadow->actorData[1] & 0x80008000) &&
        ((SignBf7E_0 *) shadow)->f) {
        if ((s32) shadow->position[0] == (s32) target_pos[0] &&
            (s32) shadow->position[2] == (s32) target_pos[2]) {
            shadow->position[0] = target_pos[0];
            shadow->position[2] = target_pos[2];
            goto done;
        }
    }
    if (((Mass45ShadowActorFlags *) owner)->unk_70) {
        ml_vec3f_copy(shadow->position, target_pos);
        return 0.0f;
    }
    if (*(s16 *) ((u8 *) owner + 0x8E) && !func_80105494(owner) &&
        func_80104668(owner, target_pos, shadow->position, normal, &height)) {
        shadow->actorData[1] = func_8010518C(owner);
        func_8010279C(shadow, normal);
        if ((shadow->actorData[1] & 0x80000000)) {
            shadow->unk64_16 = 0;
        } else {
            shadow->unk64_16 = 1;
        }
        return height;
    } else if (!func_8080086C_chbadshad(shadow, owner, &height, target_pos)) {
        shadow->unk64_16 = 0;
    } else if ((shadow->actorData[1] & 0x80000000)) {
        shadow->unk64_16 = 0;
    } else {
        shadow->unk64_16 = 1;
    }
done:
    return height;
}

void chbadshad_entrypoint_1(Actor* arg0, f32* pos, f32 scale)
{
    Actor* shad;

    shad = func_80800664_chbadshad(arg0, pos, scale);
    if (shad != NULL) {
        shad->scale = scale;
    }
}

s32 chbadshad_entrypoint_2(Actor* arg0, s32 arg1, f32 scale, f32* arg3)
{
    f32 sp2C[3];

    if (arg3 == NULL) {
        arg3 = sp2C;
    }
    if (_subaddieskeleton_entrypoint_0(arg0, arg1, arg3)) {
        chbadshad_entrypoint_1(arg0, arg3, scale);
        if (arg0->unk40 != NULL) {
            ml_vec3f_copy(arg3, func_80106790(arg0->unk40)->position);
        }
        return TRUE;
    }
    return FALSE;
}

void chbadshad_entrypoint_3(Actor* arg0, f32* pos, s32 arg2, f32 scale, s16* states)
{
    while (*states != -1) {
        if (arg0->unk70_10 == *states) {
            chbadshad_entrypoint_2(arg0, arg2, scale, NULL);
            return;
        }
        states++;
    }
    chbadshad_entrypoint_1(arg0, pos, scale);
}

// Spawns a shadow actor for an owner at a position.
void chbadshad_entrypoint_4(s32 id, s32 scale_in, f32 x, f32 y, f32 z)
{
    f32 pos[3];
    s32 owner_id;
    Actor *owner;
    f32 scale;
    Actor *shadow;

    owner_id = id;
    // Matching: the copy and the empty if on the parameter's address are needed for the match.
    if (&id) {
    }
    owner = func_80106790(owner_id);
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    if (!owner->unk64_17) {
        scale = *(f32 *) &scale_in;
        shadow = func_801084B0(0x243, &owner);
        if (shadow) {
            shadow->unk14 = owner->unk14;
            ((f32 *) shadow->actorData)[3] = func_8080028C_chbadshad(owner, shadow, pos);
            if (!shadow->unk64_17) {
                owner->unk40 = (s32) shadow->unk0;
                shadow->scale = scale;
                shadow->unk40 = owner_id;
                shadow->actorData[0] = func_8001211C();
            }
        }
    }
}

// Updates the owner's shadow, creating it when missing.
u8 *func_80800664_chbadshad(u8 *owner, f32 *pos, f32 scale)
{
    u8 *shadow;
    u8 *shadow_id;

    if (((Actor *) owner)->unk64_17) {
        shadow_id = *(u8 **) (owner + 0x40);
        if (shadow_id != 0) {
            func_8080082C_chbadshad(func_80106790(shadow_id));
        }
        return 0;
    }
    shadow_id = *(u8 **) (owner + 0x40);
    if (shadow_id == 0) {
        _chbaddiesetup_entrypoint_5_raw((s32) &(*(s32 *)&_chbadshad_entrypoint_4), *(s32 *) owner, scale,
                                    *(s32 *) pos, ((s32 *) pos)[1], ((s32 *) pos)[2]);
    } else {
        shadow = func_80106790(shadow_id);
        if (((Actor *) shadow)->unk64_17) {
            return 0;
        }
        if (func_8080078C_chbadshad(shadow, owner) != 0) {
            *(f32 *) (shadow + 0x24) = func_8080028C_chbadshad(owner, shadow, pos);
        } else {
            *(f32 *) (shadow + 0x4) = pos[0];
            *(f32 *) (shadow + 0xC) = pos[2];
        }
        *(s32 *) (shadow + 0x18) = func_8001211C();
        *(f32 *) (shadow + 0x38) = scale;
        return shadow;
    }
    return 0;
}

s32 func_8080078C_chbadshad(Actor* arg0, Actor* owner)
{
    if (!arg0->unk7C_15) {
        return TRUE;
    }
    if (func_80104544(owner)) {
        return TRUE;
    }
    if (func_800DB9B0()) {
        return TRUE;
    }
    if (arg0->unk7A_14 == 3) {
        return TRUE;
    }
    return ((func_8001211C() ^ arg0->unk0->unk18_5) & 3) == 0;
}

void func_8080082C_chbadshad(Actor* arg0)
{
    if (arg0->unk40 != NULL) {
        func_80106790(arg0->unk40)->unk40 = NULL;
    }
    actor_mark_delete(arg0);
}

s32 func_8080086C_chbadshad(Actor* arg0, Actor* owner, f32* dist, f32* pos)
{
    f32 from[3];
    f32 to[3];
    f32 normal[3];
    f32 rot[3];
    u32 sp2C;
    ShadCollisionTri* tri;

    sp2C = func_8010A654(owner, 0);
    ml_vec3f_copy(from, pos);
    ml_vec3f_copy(to, pos);
    from[1] += 80.0f;
    to[1] -= 100.0f;
    tri = (ShadCollisionTri*)func_800C6A7C(from, to, normal, arg0->unk14);
    if (tri == NULL) {
        to[1] = pos[1] - 2000.0f;
        tri = (ShadCollisionTri*)func_800C6A7C(from, to, normal, arg0->unk14);
        if (tri == NULL) {
            *dist = 0.0f;
            func_8010A654(owner, sp2C);
            SHAD_DATA(arg0)->flags = 0;
            return FALSE;
        }
    }
    SHAD_DATA(arg0)->flags = tri->flags;
    func_8010A654(owner, sp2C);
    ml_vec3f_copy(arg0->position, to);
    *dist = ml_max_f(0.0f, pos[1] - arg0->position[1]);
    func_800F1988(normal, &rot[0], &rot[1]);
    rot[2] = 0.0f;
    func_8010279C(arg0, rot);
    if (owner->unk8E != 0) {
        func_801045AC(owner, normal, arg0->position, tri->flags);
    }
    return TRUE;
}
