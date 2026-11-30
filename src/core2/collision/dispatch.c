#include "core2/collision/dispatch.h"
#include "core2/vtx/listutils.h"

Unk8012AA40 D_8012AA40;

f32 func_800C6920(f32 *position, f32 arg1, f32 arg2, s32 arg3) {
    f32 sp24;

    if (!func_800C696C(position, arg1, arg2, arg3, &sp24)) {
        sp24 = 100.0f;
    }
    return sp24;
}

s32 func_800C696C(f32 *position, f32 arg1, f32 arg2, s32 arg3, f32 *arg4) {
    f32 from[3];
    f32 to[3];
    f32 normal[3];

    ml_vec3f_copy(from, position);
    from[1] += arg1;
    ml_vec3f_copy(to, position);
    to[1] += arg2;
    if (func_800C6A7C(from, to, normal, arg3)) {
        *arg4 = to[1];
        return TRUE;
    }
    return FALSE;
}

struct ModelBin *func_800C69FC(void)
{
    return D_8012AA40.unk84;
}

void func_800C6A08(Unk8012AA40Func0 arg0, Unk8012AA40Func4 arg1, Unk8012AA40Func8 arg2) {
    func_800C6A28(arg0, arg1, arg2, NULL);
}

void func_800C6A28(Unk8012AA40Func0 arg0, Unk8012AA40Func4 arg1, Unk8012AA40Func8 arg2, Unk8012AA40FuncC arg3) {
    D_8012AA40.end->unk0 = arg0;
    D_8012AA40.end->unk4 = arg1;
    D_8012AA40.end->unk8 = arg2;
    D_8012AA40.end->unkC = arg3;
    D_8012AA40.end++;
}

void func_800C6A60(void) {
}

void func_800C6A68(void) {
    D_8012AA40.end = D_8012AA40.entries;
    D_8012AA40.unk84 = 0;
}

// Line test on every provider; returns the last hit and records its owner.
CollisionTri *func_800C6A7C(f32 *start, f32 *end, f32 *unk_0, s32 unk_1)
{
    Unk8012AA40Entry *entry;
    CollisionTri *hit;
    CollisionTri *result;
    result = NULL;
    D_8012AA40.unk84 = 0;
    for (entry = &D_8012AA40.entries[0]; entry < D_8012AA40.end; entry++) {
        if (entry->unk0 != 0) {
            hit = entry->unk0(start, end, unk_0, unk_1);
            if (hit != NULL) {
                if (entry->unkC != 0) {
                    D_8012AA40.unk84 = entry->unkC();
                } else {
                    D_8012AA40.unk84 = 0;
                }
            }
            result = hit != NULL ? hit : result;
        }
    }
    return result;
}

// Same as func_800C6A7C, with the sphere-sweep test.
CollisionTri *func_800C6B78(f32 *unk_0, f32 *unk_1, f32 unk_2, f32 *unk_3, s32 unk_4, s32 unk_5)
{
    Unk8012AA40Entry *entry;
    CollisionTri *hit;
    CollisionTri *result;
    result = NULL;
    D_8012AA40.unk84 = 0;
    for (entry = &D_8012AA40.entries[0]; entry < D_8012AA40.end; entry++) {
        if (entry->unk4 != 0) {
            hit = entry->unk4(unk_0, unk_1, unk_2, unk_3, unk_4, unk_5);
            if (hit != NULL) {
                if (entry->unkC != 0) {
                    D_8012AA40.unk84 = entry->unkC();
                } else {
                    D_8012AA40.unk84 = 0;
                }
            }
            result = hit != NULL ? hit : result;
        }
    }
    return result;
}

// Same as func_800C6A7C, with the vertical/radius test.
CollisionTri *func_800C6C94(f32 *unk_0, f32 unk_1, f32 *unk_2, s32 unk_3)
{
    Unk8012AA40Entry *entry;
    CollisionTri *hit;
    CollisionTri *result;
    result = NULL;
    D_8012AA40.unk84 = 0;
    for (entry = &D_8012AA40.entries[0]; entry < D_8012AA40.end; entry++) {
        if (entry->unk8 != 0) {
            hit = entry->unk8(unk_0, unk_1, unk_2, unk_3);
            if (hit != NULL) {
                if (entry->unkC != 0) {
                    D_8012AA40.unk84 = entry->unkC();
                } else {
                    D_8012AA40.unk84 = 0;
                }
            }
            result = hit != NULL ? hit : result;
        }
    }
    return result;
}
