#include "core2/1EA6B20.h"

typedef struct {
    /* 0x00 */ Unk80132ED0* unk0[0x20];
    /* 0x80 */ u8 unk80[0x20];
} Struct_8012AF70;

extern Struct_8012AF70 D_8012AF70;
extern f32 D_8012B010;

typedef struct CollisionCD CollisionCD;
typedef struct LocalMarker LocalMarker;
typedef struct {
    LocalMarker *field_0;
    u8 pad_4[4];
    u32 pad_8 : 27, field_B4 : 1, pad_B : 3, field_B0 : 1;
} LocalEntry;
typedef struct {
    u8 pad_0[0x64];
    u32 pad_64 : 14, field_65 : 1, pad_65 : 1, field_66 : 16;
} LocalActor;
typedef struct {
    u8 pad_0[0xC];
    s32 (*field_C)(LocalMarker *, f32 *, f32, f32 *, u32);
    s32 (*field_10)(LocalMarker *, LocalMarker *);
} LocalCallbacks_800CDBA8;
typedef struct {
    LocalMarker *field_0[32];
    u8 field_80[32];
} LocalResults;
extern u8 D_8012AFF0[];
struct LocalMarker_800CDBA8 {
    u8 pad_0[0xC];
    LocalCallbacks_800CDBA8 *(*field_C)(void);
    u8 pad_10[4];
    u16 field_14, pad_16;
    u32 pad_18 : 11, field_19 : 4, field_19b : 1, pad_1A : 11, field_1B : 4, pad_1B : 1;
    u8 pad_1C[0xC];
    u32 pad_28 : 22, field_2A : 1, pad_2A : 9;
};

s32 func_800CB854_raw(s32);

void func_800CD230(f32 arg0)
{
    D_8012B010 = arg0;
}

s32 func_800CD23C(f32* arg0, f32* arg1, f32* arg2, s32 arg3)
{
    s32 indices[3];
    s32 min[3];
    s32 max[3];
    s32 temp;
    s32 result;

    result = 0;
    func_800BD708(min, max, arg0, arg1, D_8012B010);
    min[1]--;
    for (indices[2] = min[2]; indices[2] <= max[2]; indices[2]++) {
        for (indices[1] = min[1]; indices[1] <= max[1]; indices[1]++) {
            for (indices[0] = min[0]; indices[0] <= max[0]; indices[0]++) {
                temp = func_800EA628(func_800BDAD4(indices), arg0, arg1, arg2, arg3);
                if (temp != 0) {
                    result = temp;
                }
            }
        }
    }
    temp = func_800EA628(func_800BDC44(), arg0, arg1, arg2, arg3);
    if (temp != 0) {
        result = temp;
    }
    return result;
}

// Swept-sphere test over the same cube range.
s32 func_800CD3A8(f32* start, f32* end, f32 radius, s32 param_3, s32 param_4, s32 param_5)
{
    s32 cube[3];
    s32 cube_min[3];
    s32 cube_max[3];
    void *global_cube;
    void *cube_props;
    CollisionCD *hit;
    CollisionCD *result = 0;
    func_800BD708(cube_min, cube_max, start, end, radius + D_8012B010);
    cube_min[1]--;
    for (cube[0] = cube_min[0]; cube[0] <= cube_max[0]; cube[0]++) {
        for (cube[1] = cube_min[1]; cube[1] <= cube_max[1]; cube[1]++) {
            for (cube[2] = cube_min[2]; cube[2] <= cube_max[2]; cube[2]++) {
                cube_props = func_800BDAD4(cube);
                hit =
                    func_800EAA2C(cube_props, start, end, radius, ((f32 *)param_3), param_4, ((u32)param_5));
                result = hit ? hit : result;
            }
        }
    }
    global_cube = func_800BDC44();
    hit = func_800EAA2C(global_cube, start, end, radius, ((f32 *)param_3), param_4, ((u32)param_5));
    result = hit ? hit : result;
    return result;
}

s32 func_800CD544(f32* arg0, f32 arg1, f32* arg2, s32 arg3)
{
    s32 indices[3];
    s32 min[3];
    s32 max[3];
    s32 temp;
    s32 result;
    s32 pad;

    result = 0;
    func_800BD708(min, max, arg0, arg0, arg1 + D_8012B010);
    min[1]--;
    for (indices[0] = min[0]; indices[0] <= max[0]; indices[0]++) {
        for (indices[1] = min[1]; indices[1] <= max[1]; indices[1]++) {
            for (indices[2] = min[2]; indices[2] <= max[2]; indices[2]++) {
                temp = func_800EADFC(func_800BDAD4(indices), arg0, arg1, arg2, arg3);
                if (temp != 0) {
                    result = temp;
                }
            }
        }
    }
    temp = func_800EADFC(func_800BDC44(), arg0, arg1, arg2, arg3);
    if (temp != 0) {
        result = temp;
    }
    return result;
}

s32 func_800CD6B4(Unk80132ED0* marker, f32 pos[3], f32 radius, f32 step[3], s32 count)
{
    Unk800CD6B4* funcs;
    f32 cur[3];
    s32 i;
    f32 sp68[3];
    s32 hit;
    f32 r;
    f32 sp54[3];

    if (marker->unkC != 0) {
        funcs = ((Unk800CD6B4* (*)(void))marker->unkC)();
    } else {
        funcs = NULL;
    }
    ml_vec3f_copy(cur, pos);
    for (i = 0; i < count; i++) {
        if (funcs != NULL && funcs->unkC != NULL) {
            hit = funcs->unkC(marker, cur, radius, sp68, marker->unk18_1);
            if (hit) {
                marker->unk18_17 = hit;
                return TRUE;
            }
        } else {
            r = func_800EC75C((s32)marker, sp54);
            if (ml_vec3f_distance_sq(cur, sp54) < (r + radius) * (r + radius)) {
                return TRUE;
            }
        }
        ml_vec3f_add(cur, step);
    }
    return FALSE;
}

Unk80132ED0* func_800CD820(Unk80132ED0* arg0, f32 arg1[3], f32 arg2[3], f32 arg3)
{
    Unk80132ED0_2* obj;
    Unk80132ED0_2* end;
    Unk80132ED0* marker;
    f32 diff[3];
    f32 dir[3];
    f32 spE8[3];
    f32 spDC[3];
    Unk80132ED0* best;
    f32 spCC[3];
    f32 spC0[3];
    void** cubes;
    f32 mid[3];
    Actor* actor;
    CallbackTable* callbacks;
    s32 mask;
    s32 count;
    s32 n;
    f32 len;
    f32 ratio;
    f32 reach;
    f32 r;
    f32 sp80[3];
    f32 d;
    f32 bestDist;

    if (func_800CB854(NULL) != 0) {
        mask = 1 << (func_800CB854(NULL) - 1);
    } else {
        mask = 0;
    }
    ml_getdiff_vec3f(diff, arg2, arg1);
    len = ml_vec3f_magnitude(diff);
    ml_vec3f_getNormalized(dir, diff);
    ratio = len / (arg3 + arg3);
    n = ratio;
    count = n;
    if (n <= ratio) {
        count = n + 1;
    }
    func_800EFE50(mid, arg1, arg2, 0.5f);
    cubes = func_800BE444(mid);
    bestDist = 0.0f;
    best = NULL;
    ml_getScaledVec3f(spDC, dir, arg3 + arg3);
    ml_getScaledVec3f(spE8, spDC, (ratio - n) * 0.5f);
    ml_vec3f_copy(spCC, spE8);
    ml_vec3s_to_vec3f(spC0, &arg0->unk1E);
    ml_vec3f_add(spC0, arg1);
    ml_vec3f_add(spC0, spCC);
    ml_vec3f_copy(spCC, spDC);
    for (; *cubes != NULL; cubes++) {
        obj = func_800E9E88(*cubes);
        end = func_800E9EB4(*cubes);
        for (; obj < end; obj++) {
            if (!obj->unkA_4 || !obj->unkA_0) {
                continue;
            }
            marker = (Unk80132ED0*)obj->unk0;
            if (!marker->unk28_9 || arg0 == marker || marker->unk14 == 0 || marker->unk14 == 0xFFFF || !marker->unk18_16) {
                continue;
            }
            actor = func_80106790(marker);
            if (actor->unk64_17 || (actor->unk64_0 & mask)) {
                continue;
            }
            reach = count * arg3 * 1.1f;
            r = _subaddiecustomhits_entrypoint_5(actor, sp80);
            if ((r + reach) * (r + reach) < ml_vec3f_distance_sq(sp80, mid)) {
                continue;
            }
            d = ml_vec3f_distance_sq(sp80, spC0);
            if (best != NULL && bestDist < d) {
                continue;
            }
            callbacks = func_800EC3C4(marker);
            if (callbacks->unk10 != NULL && !callbacks->unk10(marker, arg0)) {
                continue;
            }
            if (func_800CD6B4(marker, spC0, arg3, spCC, count)) {
                best = marker;
                bestDist = d;
            }
        }
    }
    return best;
}

// Tests count spheres against nearby actors. Records hits in D_8012AF70 and returns
// their number (at most 32).
s32 func_800CDBA8(Unk80132ED0* self, f32 centers[][3], f32* radii, s32 count)
{
    f32 sphere_radius;
    void **cube_list;
    f32 center[3];
    f32 radius;
    f32 other_radius;
    f32 other_pos[3];
    s32 i;
    u32 attack_mask;
    LocalCallbacks_800CDBA8 *other_callbacks;
    struct LocalMarker_800CDBA8 *other;
    LocalActor *other_actor;
    // Matching: one-element array needed for the match.
    LocalEntry *entry[1];
    LocalEntry *entry_end;
    s32 hit;
    LocalCallbacks_800CDBA8 *hit_callbacks;
    f32 unk_0[3];
    s32 num_hits = 0;
    if (func_800CB854_raw(0))
        attack_mask = 1 << (func_800CB854_raw(0) + 31);
    else
        attack_mask = 0;
    ml_vec3f_copy(center, centers[0]);
    for (i = 1; i < count; i++)
        ml_vec3f_add(center, centers[i]);
    ml_vec3f_apply_scale(center, 1.0f / count);
    radius = radii[0] + ml_vec3f_distance(center, centers[0]);
    for (i = 1; i < count; i++) {
        sphere_radius = radii[i] + ml_vec3f_distance(center, centers[i]);
        if (radius < sphere_radius)
            radius = sphere_radius;
    }
    radius *= 1.1f;
    cube_list = func_800BE444(center);
    while (*cube_list) {
        entry[0] = func_800E9E88(*cube_list);
        entry_end = func_800E9EB4(*cube_list);
        for (; entry[0] < entry_end; entry[0]++) {
            if (!entry[0]->field_B4 || !entry[0]->field_B0)
                continue;
            other = entry[0]->field_0;
            if (!other->field_2A || ((struct LocalMarker_800CDBA8 *)self) == other || !other->field_14 ||
                other->field_14 == 0xFFFF || !other->field_19b)
                continue;
            other_actor = func_80106790(other);
            if (other_actor->field_65 || (other_actor->field_66 & attack_mask))
                continue;
            other_radius = _subaddiecustomhits_entrypoint_5(other_actor, other_pos);
            if ((other_radius + radius) * (other_radius + radius) < ml_vec3f_distance_sq(other_pos, center))
                continue;
            other_callbacks = func_800EC3C4(other);
            if (other_callbacks->field_10 && !other_callbacks->field_10(other, ((struct LocalMarker_800CDBA8 *)self)))
                continue;
            hit_callbacks = other->field_C ? other->field_C() : 0;
            for (i = 0; i < count; i++) {
                if (hit_callbacks && hit_callbacks->field_C) {
                    hit = hit_callbacks->field_C(other, centers[i], radii[i],
                                                 unk_0, other->field_1B);
                    if (hit) {
                        other->field_19 = hit;
                        D_8012AFF0[num_hits] = i;
                        (*(LocalResults *)&D_8012AF70).field_0[num_hits] = other;
                        num_hits++;
                        break;
                    }
                } else {
                    other_radius = func_800EC75C(other, other_pos);
                    if (ml_vec3f_distance_sq(centers[i], other_pos) <
                        (radii[i] + other_radius) * (radii[i] + other_radius)) {
                        (*(LocalResults *)&D_8012AF70).field_80[num_hits] = i;
                        (*(LocalResults *)&D_8012AF70).field_0[num_hits] = other;
                        num_hits++;
                        break;
                    }
                }
            }
        }
        cube_list++;
    }
    return num_hits;
}

Unk80132ED0* func_800CDFA8(s32 arg0, s32* arg1)
{
    *arg1 = D_8012AF70.unk80[arg0];
    return D_8012AF70.unk0[arg0];
}
