#include "ch/bad/shad.h"

#define SHAD_DATA(arg0) ((ShadActorData*)(arg0->actorData))

s32 func_8080078C_chbadshad(Actor* arg0, Actor* owner);
void func_8080082C_chbadshad(Actor* arg0);
s32 func_8080086C_chbadshad(Actor* arg0, Actor* owner, f32* dist, f32* pos);

Actor *func_80800664_chbadshad(Actor *owner, f32 *pos, f32 scale);
void chbadshad_entrypoint_4(Unk80132ED0 *id, s32 scale_in, f32 x, f32 y, f32 z);
f32 func_8080028C_chbadshad(Actor *owner, Actor *shadow, f32 *target_pos);
void chbadshad_update(Actor* arg0);
void func_808000E0_chbadshad(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chbadshad(Actor* arg0);
#ifdef AVOID_UB
#define _chbaddiesetup_entrypoint_5_raw(func, marker, scale, a, b, c) \
    _chbaddiesetup_entrypoint_5(func, (intptr_t) (marker), *(s32 *) &(scale), a, b, c)
#else
// Passes the marker and the scale unconverted; the deferred call keeps its arguments as words.
void _chbaddiesetup_entrypoint_5_raw(void (*)(), Unk80132ED0 *, f32, s32, s32, s32);
#endif

ActorData D_80800A10_chbadshad = {MARKER_09B_BAD_SHAD, PROP_243_BAD_SHAD, ASSET_637_MODEL_SHADOW_1, 1, NULL, chbadshad_update, func_80105834, func_808000E0_chbadshad,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chbadshad, actor_new,
    {{-32768, 2}}, NULL, NULL};

ActorData* chbadshad_entrypoint_0(void)
{
    return &D_80800A10_chbadshad;
}

void func_8080000C_chbadshad(Actor* arg0)
{
    Actor* owner;

    func_8010A800(arg0, 5);
    owner = (arg0->unk40 != NULL) ? actorList_getFromMarker(arg0->unk40) : NULL;
    if (owner != NULL) {
        if (func_80102F74(owner, 0x82000000)) {
            arg0->unk7A_14 = 3;
        } else {
            arg0->unk7A_14 = 2;
        }
    }
}

// func_80800090_chbadshad
void chbadshad_update(Actor* arg0)
{
    if (!arg0->unk64_17) {
        if (SHAD_DATA(arg0)->time < globalTimer_getTime() - 1) {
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
        owner = actorList_getFromMarker(arg0->unk40);
    }
    if (owner != NULL) {
        modelRender_setAlpha(_subaddiefade_entrypoint_0(owner));
    }
    if (owner == NULL || !owner->unk74_26) {
        scale *= ml_map_f(SHAD_DATA(arg0)->dist, 0.0f, 800.0f, 0.53f, 0.18f);
    } else {
        scale *= 0.5f;
    }
    func_800DF470(1);
    func_800DF428(4000.0f);
    modelRender_setDepthMode(arg0->unk7A_14);
    if (arg0->unk7A_14 == 3) {
        if (func_800DE448(arg0->position, arg0->rotation, scale, NULL, actor_getModel(arg0->unk0))) {
            arg0->unk7C_12 = TRUE;
        } else {
            arg0->unk7C_12 = FALSE;
        }
    } else {
        sp2C = func_80101918(scale);
        if (func_800DE448(arg0->position, arg0->rotation, scale, sp2C, actor_getModel(arg0->unk0))) {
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
    if (!owner->unk78_3 && !(SHAD_DATA(shadow)->flags & 0x80008000) &&
        shadow->unk7C_15) {
        if ((s32) shadow->position[0] == (s32) target_pos[0] &&
            (s32) shadow->position[2] == (s32) target_pos[2]) {
            shadow->position[0] = target_pos[0];
            shadow->position[2] = target_pos[2];
            goto done;
        }
    }
    if (owner->unk70_19) {
        ml_vec3f_copy(shadow->position, target_pos);
        return 0.0f;
    }
    if (owner->unk8E && !func_80105494(owner) &&
        func_80104668(owner, target_pos, shadow->position, normal, &height)) {
        SHAD_DATA(shadow)->flags = func_8010518C(owner);
        func_8010279C(shadow, normal);
        if ((SHAD_DATA(shadow)->flags & 0x80000000)) {
            shadow->unk64_16 = 0;
        } else {
            shadow->unk64_16 = 1;
        }
        return height;
    } else if (!func_8080086C_chbadshad(shadow, owner, &height, target_pos)) {
        shadow->unk64_16 = 0;
    } else if ((SHAD_DATA(shadow)->flags & 0x80000000)) {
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
            ml_vec3f_copy(arg3, actorList_getFromMarker(arg0->unk40)->position);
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
void chbadshad_entrypoint_4(Unk80132ED0 *id, s32 scale_in, f32 x, f32 y, f32 z)
{
    f32 pos[3];
    Unk80132ED0 *owner_id;
    Actor *owner;
    f32 scale;
    Actor *shadow;

    owner_id = id;
    // Matching: the copy and the empty if on the parameter's address are needed for the match.
    if (&id) {
    }
    owner = actorList_getFromMarker(owner_id);
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    if (!owner->unk64_17) {
        scale = *(f32 *) &scale_in;
        shadow = spawn_child_actor(PROP_243_BAD_SHAD, &owner);
        if (shadow) {
            shadow->unk14 = owner->unk14;
            SHAD_DATA(shadow)->dist = func_8080028C_chbadshad(owner, shadow, pos);
            if (!shadow->unk64_17) {
                owner->unk40 = shadow->unk0;
                shadow->scale = scale;
                shadow->unk40 = owner_id;
                SHAD_DATA(shadow)->time = globalTimer_getTime();
            }
        }
    }
}

// Updates the owner's shadow, creating it when missing.
Actor *func_80800664_chbadshad(Actor *owner, f32 *pos, f32 scale)
{
    Actor *shadow;
    Unk80132ED0 *shadow_id;

    if ((owner)->unk64_17) {
        shadow_id = owner->unk40;
        if (shadow_id != NULL) {
            func_8080082C_chbadshad(actorList_getFromMarker(shadow_id));
        }
        return NULL;
    }
    shadow_id = owner->unk40;
    if (shadow_id == NULL) {
        _chbaddiesetup_entrypoint_5_raw((void (*)()) &_chbadshad_entrypoint_4, owner->unk0, scale,
                                    *(s32 *) &pos[0], *(s32 *) &pos[1], *(s32 *) &pos[2]);
    } else {
        shadow = actorList_getFromMarker(shadow_id);
        if ((shadow)->unk64_17) {
            return NULL;
        }
        if (func_8080078C_chbadshad(shadow, owner) != 0) {
            SHAD_DATA(shadow)->dist = func_8080028C_chbadshad(owner, shadow, pos);
        } else {
            shadow->position[0] = pos[0];
            shadow->position[2] = pos[2];
        }
        SHAD_DATA(shadow)->time = globalTimer_getTime();
        shadow->scale = scale;
        return shadow;
    }
    return NULL;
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
    return ((globalTimer_getTime() ^ arg0->unk0->unk18_5) & 3) == 0;
}

void func_8080082C_chbadshad(Actor* arg0)
{
    if (arg0->unk40 != NULL) {
        actorList_getFromMarker(arg0->unk40)->unk40 = NULL;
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
