#include "core2/collision/raycast.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 unk8[3];
    /* 0x0B */ u8 unkB[3];
    /* 0x0E */ u8 unkE[3];
    /* 0x11 */ u8 unk11;
} Unk8012AA20;

Unk8012AA20 D_8012AA20;

f32 D_8011A890[3] = {0.0f, 1.0f, 0.0f};

void func_800C5770(void) {
}

void func_800C5778(void) {
    D_8012AA20.unk11 = 0;
    D_8012AA20.unk0 = D_8012AA20.unk4 = 0.0f;
    D_8012AA20.unkE[0] = D_8012AA20.unkE[1] = D_8012AA20.unkE[2] = 0xFF;
    D_8012AA20.unkB[0] = D_8012AA20.unkB[1] = D_8012AA20.unkB[2] = 0xFF;
    D_8012AA20.unk8[0] = D_8012AA20.unk8[1] = D_8012AA20.unk8[2] = 0xFF;
}

void func_800C57C0(void) {
    func_800BF48C(D_8012AA20.unk8[0], D_8012AA20.unk8[1], D_8012AA20.unk8[2]);
}

void func_800C57F0(void) {
    s32 i;

    if (D_8012AA20.unk11 != 0) {
        D_8012AA20.unk0 = ml_max_f(0.0f, D_8012AA20.unk0 - time_getDelta());
        for (i = 0; i < 3; i++) {
            D_8012AA20.unk8[i] = ml_map_f(D_8012AA20.unk0, D_8012AA20.unk4, 0.0f, D_8012AA20.unkE[i], D_8012AA20.unkB[i]);
        }
        func_800C57C0();
        if (D_8012AA20.unk0 == 0.0f) {
            D_8012AA20.unk11 = 0;
        }
    }
}

void func_800C5968(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    if (arg3 != 0.0f) {
        D_8012AA20.unk11 = 1;
        D_8012AA20.unk0 = arg3;
        D_8012AA20.unk4 = arg3;
        D_8012AA20.unkB[0] = arg0;
        D_8012AA20.unkB[1] = arg1;
        D_8012AA20.unkB[2] = arg2;
        D_8012AA20.unkE[0] = D_8012AA20.unk8[0];
        D_8012AA20.unkE[1] = D_8012AA20.unk8[1];
        D_8012AA20.unkE[2] = D_8012AA20.unk8[2];
    } else {
        D_8012AA20.unk11 = 0;
        D_8012AA20.unk8[0] = arg0;
        D_8012AA20.unk8[1] = arg1;
        D_8012AA20.unk8[2] = arg2;
        func_800C57C0();
    }
}

void func_800C59F0(s32 arg0, s32 arg1, s32 arg2) {
    func_800C5968(arg0, arg1, arg2, 0.0f);
}

BAD_RETURN(s32) func_800C5A10(UNKfunc_800C68A0_ARG0* arg0, s32 arg1) {
    if (arg1 == 1) {
        arg0->unk93 = 5;
    }
    if (arg1 == 4) {
        arg0->unk92 = 1;
    }
    arg0->unk94 = arg1;
}

UNKfunc_800C68A0_ARG0* func_800C5A38(void) {
    UNKfunc_800C68A0_ARG0* this;
    s32 i;
    s32 j;

    this = heap_alloc(sizeof(UNKfunc_800C68A0_ARG0));
    ml_vec3f_clear(this->unk4C);
    ml_vec3f_clear(this->unk58);
    for (i = 0; i < 3; i++) {
        ml_vec3f_clear(this->unk1C[i]);
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            this->unk40[i][j] = 0xFF;
        }
    }
    for (i = 0; i < 3; i++) {
        this->unk4.vertex[i] = 0;
        this->unk10.vertex[i] = 0;
    }
    this->unk4.unk6 = this->unk10.unk6 = 0;
    this->unk4.flags = this->unk10.flags = 0;
    ml_vec3f_assign_value(this->unk64, 0.0f, 1.0f, 0.0f);
    this->unk70 = -1.8e+04f;
    this->unk7C = 0;
    this->unk8C = 0;
    this->unk74 = -1.9e+04f;
    this->unk80 = 0;
    this->unk8E = this->unk90 = 0;
    this->unk8F = this->unk91 = 0;
    this->unk84 = 0;
    this->unk0 = 0;
    this->unk88 = 0x1F00;
    this->unk95 = 0;
    this->unk9C = 0;
    this->unk78 = 100.0f;
    this->unk94 = 0;
    func_800C5A10(this, 1);
    return this;
}

void func_800C5B84(UNKfunc_800C68A0_ARG0* arg0)
{
	func_800C5A10(arg0, 1);
}

void func_800C5BA4(UNKfunc_800C68A0_ARG0* arg0)
{
    heap_free(arg0);
}
UNKfunc_800C68A0_ARG0 *func_800C5BC4(UNKfunc_800C68A0_ARG0* arg0)
{
    return defrag(arg0);
}

CollisionTri *func_800C5BE4(f32* arg0, f32 arg1, f32 arg2, u32 arg3, Unk800C5BE4* arg4) {
    f32 from[3];
    f32 to[3];
    CollisionTri *tri;

    ml_vec3f_copy(from, arg0);
    from[1] = from[1] + arg1;
    ml_vec3f_copy(to, arg0);
    to[1] = to[1] + arg2;
    if (arg3 == 0x1F00) {
        tri = mapModel_intersectLine(from, to, arg4->unk0, arg3);
    } else {
        tri = func_800C6A7C(from, to, arg4->unk0, arg3);
    }
    if (tri != NULL) {
        arg4->unk10 = tri->flags;
        arg4->unk14 = 0;
    } else {
        arg4->unk10 = 0;
        arg4->unk14 = 0;
    }
    arg4->unkC = to[1];
    arg4->unk18 = func_800C69FC();
    return tri;
}

CollisionTri *func_800C5CC0(f32* this, f32 arg1, f32 arg2, u32 arg3, Unk800C5BE4* arg4) {
    CollisionTri *phi_v1;

    if (mlAbsF(arg2 - arg1) > 500.0f) {
        if (arg1 < arg2) {
            phi_v1 = func_800C5BE4(this, arg1, arg1 + 500.0f, arg3, arg4);
            if (phi_v1 == NULL) {
                phi_v1 = func_800C5BE4(this, arg1 + 500.0f - 1.0f, arg2, arg3, arg4);
            }
        }
        else {
            phi_v1 = func_800C5BE4(this, arg1, arg1 - 500.0f, arg3, arg4);
            if (phi_v1 == NULL) {
                phi_v1 = func_800C5BE4(this, arg1 - 500.0f + 1.0f, arg2, arg3, arg4);
            }
        }
    }
    else {
        phi_v1 = func_800C5BE4(this, arg1, arg2, arg3, arg4);
    }
    return phi_v1;
}

s32 func_800C5E14(UNKfunc_800C68A0_ARG0* arg0) {
    f32 temp_f0;
    f32 temp_f2;

    if (arg0->unk8F == 0) {
        return 2;
    }
    if ((arg0->unk8F != 0) && (arg0->unk8E == 0)) {
        return 4;
    }
    temp_f0 = arg0->unk74;
    if (temp_f0 < arg0->unk4C[1]) {
        return 2;
    }
    temp_f2 = temp_f0 - arg0->unk70;
    if (temp_f2 < -20.0f) {
        return 2;
    }
    if (temp_f2 > 100.0f) {
        return 4;
    }
    return 3;
}

void func_800C5EB8(UNKfunc_800C68A0_ARG0 *arg0, f32 arg1, s32 arg2, s32 arg3, f32 *arg4, struct ModelBin *arg5, CollisionTri *arg6) {
    if (arg6 != NULL) {
        func_800AAD28(arg0->unk1C);
        func_800AAAE0(arg0->unk40);
        collisionTri_copy(&arg0->unk4, arg6);
    }
    arg0->unk8E = 1;
    arg0->unk7C = arg2;
    arg0->unk8C = arg3;
    arg0->unk70 = arg1;
    arg0->unk0 = arg5;
    ml_vec3f_copy(arg0->unk64, arg4);
}

void func_800C5F40(UNKfunc_800C68A0_ARG0* arg0, Unk800C5BE4* arg1, CollisionTri *arg2) {
    func_800C5EB8(arg0, arg1->unkC, arg1->unk10, arg1->unk14, arg1->unk0, arg1->unk18, arg2);
}

void func_800C5F8C(UNKfunc_800C68A0_ARG0* arg0) {
    func_800C5EB8(arg0, -18000.0f, 0, 0, D_8011A890, 0, NULL);
}

void func_800C5FCC(UNKfunc_800C68A0_ARG0* arg0, f32 arg1, CollisionTri *arg2) {
    if (arg0->unk9C) {
        arg1 = arg0->unk98;
    }
    if (arg2 != NULL) {
        collisionTri_copy(&arg0->unk10, arg2);
    }
    if (arg2 != NULL) {
        arg0->unk80 = arg2->flags;
    }
    arg0->unk8F = 1;
    arg0->unk74 = arg1;
}

void func_800C6038(UNKfunc_800C68A0_ARG0* arg0) {
    func_800C5FCC(arg0, -19000.0f, NULL);
}

void func_800C6060(UNKfunc_800C68A0_ARG0* arg0) {
    f32 sp64;
    Unk800C5BE4 sp48;
    CollisionTri *tri;
    f32 sp38[3];
    s32 pad;
    s32 sp30;

    sp30 = 0;
    ml_vec3f_copy(sp38, arg0->unk4C);
    sp64 = arg0->unk78;
    if (flag_getValue(FLAG2_6B5_MAP_HAS_WATER)) {
        tri = func_800C5CC0(sp38, ml_max_f(arg0->unk58[1] - arg0->unk4C[1], 150.0f) + 10.0f, -5.0f, arg0->unk88, &sp48);
        if ((tri != NULL) || arg0->unk9C) {
            func_800C5FCC(arg0, sp48.unkC, tri);
            sp30 = 1;
        }
    }
    tri = func_800C5CC0(sp38, sp64, -1300.0f, arg0->unk84, &sp48);
    if (tri == NULL) {
        func_800C5F8C(arg0);
        if (!sp30) {
            func_800C6038(arg0);
        } else if (arg0->unk4C[1] < arg0->unk74) {
            func_800C5A10(arg0, 3);
        }
    } else if (tri->flags & 0x20020) {
        func_800C5FCC(arg0, sp48.unkC, tri);
        if ((arg0->unk70 < arg0->unk74) && (arg0->unk4C[1] < arg0->unk74)) {
            func_800C5A10(arg0, 3);
        }
        tri = func_800C5CC0(sp38, sp64, -450.0f, arg0->unk84 | 0x20020, &sp48);
        if (tri == NULL) {
            func_800C5F8C(arg0);
        } else if (sp48.unk0[1] >= 0.0f) {
            func_800C5F40(arg0, &sp48, tri);
        }
    } else if ((sp48.unk0[1] < 0.0f) && !(tri->flags & 0x10000)) {
        sp64 = sp48.unkC - sp38[1];
        tri = func_800C5CC0(sp38, sp64 - 1.0f, sp64 - 1.3e+03f, arg0->unk84 | 0x20020, &sp48);
        if (tri != NULL) {
            func_800C5F40(arg0, &sp48, tri);
        } else {
            func_800C5F8C(arg0);
        }
    } else {
        func_800C5F40(arg0, &sp48, tri);
        if (sp30) {
            func_800C5A10(arg0, 3);
        } else {
            func_800C6038(arg0);
        }
    }
}

void func_800C6320(UNKfunc_800C68A0_ARG0* arg0) {
    Unk800C5BE4 sp44;
    CollisionTri *tri;
    s32 state;
    f32 sp30[3];
    f32 temp_f0;

    ml_vec3f_copy(sp30, arg0->unk4C);
    tri = func_800C5CC0(sp30, arg0->unk78, -1300.0f, arg0->unk84 | 0x20020, &sp44);
    if ((tri != NULL) && (sp44.unk0[1] >= 0.0f)) {
        func_800C5F40(arg0, &sp44, tri);
    }
    temp_f0 = arg0->unk74 - sp30[1];
    tri = func_800C5CC0(sp30, temp_f0 + 50.0f, temp_f0 - 50.0f, arg0->unk88, &sp44);
    if ((tri != NULL) || arg0->unk9C) {
        func_800C5FCC(arg0, sp44.unkC, tri);
    }
    state = func_800C5E14(arg0);
    if (state != 3) {
        func_800C5A10(arg0, state);
    }
}

void func_800C6420(UNKfunc_800C68A0_ARG0* arg0) {
    Unk800C5BE4 sp4C;
    s32 sp48;
    CollisionTri *tri;
    s32 sp40;
    s32 state;
    f32 sp30[3];
    f32 temp_f0;

    ml_vec3f_copy(sp30, arg0->unk4C);
    sp48 = ((arg0->unk4C[1] - arg0->unk70) > 120.0f) ? 1 : 0;
    sp40 = globalTimer_getTimeMasked(1);
    if ((sp48 == 0) || (sp40 != 0)) {
        if (sp48) {
            arg0->unk8F = arg0->unk91;
        }
        tri = func_800C5CC0(sp30, arg0->unk78, -390.0f, arg0->unk84 | 0x20020, &sp4C);
        if (tri != NULL) {
            if (sp4C.unk0[1] >= 0.0f) {
                func_800C5F40(arg0, &sp4C, tri);
            }
        } else {
            func_800C5F8C(arg0);
        }
    }
    if ((sp48 == 0) || (sp40 == 0)) {
        if (sp48) {
            arg0->unk8E = arg0->unk90;
        }
        temp_f0 = arg0->unk74 - sp30[1];
        tri = func_800C5CC0(sp30, temp_f0 + 140.0f, temp_f0 - 140.0f, arg0->unk88, &sp4C);
        if ((tri != NULL) || arg0->unk9C) {
            func_800C5FCC(arg0, sp4C.unkC, tri);
            arg0->unk92 = 1;
        } else if (arg0->unk92 != 0) {
            arg0->unk92 = 0;
            arg0->unk8F = 1;
        }
    }
    state = func_800C5E14(arg0);
    if (state != 4) {
        func_800C5A10(arg0, state);
    }
}

void func_800C65E0(UNKfunc_800C68A0_ARG0* arg0) {
    Unk800C5BE4 sp3C;
    CollisionTri *temp_v0;

    arg0->unk90 = arg0->unk8E;
    arg0->unk91 = arg0->unk8F;
    arg0->unk8E = arg0->unk8F = 0;

    if ((arg0->unk94 == 1) || (arg0->unk93))
    {
        arg0->unk93--;
        temp_v0 = func_800C5BE4(arg0->unk4C, -100.0f, 7000.0f, arg0->unk88, &sp3C);
        if (temp_v0 != NULL)
        {
            func_800C5FCC(arg0, sp3C.unkC, temp_v0);
        }
        if (temp_v0 != NULL)
        {
            func_800C5A10(arg0, 3);
        }
        else
        {
            func_800C5A10(arg0, 2);
        }
    }
    switch (arg0->unk94)
    {
    case 2:
        func_800C6060(arg0);
        break;
    case 3:
        func_800C6320(arg0);
        break;
    case 4:
        func_800C6420(arg0);
        break;
    }
    ml_vec3f_copy(arg0->unk58, arg0->unk4C);
}

s32 func_800C6704(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk8E;
}

s32 func_800C670C(UNKfunc_800C68A0_ARG0* arg0)
{
    if (-1.9e+04f == arg0->unk74)
    {
        return 0;
    }
    return arg0->unk8F;
}


f32 func_800C673C(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk78;
}

s32 collisions_getFloorProperties(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk7C;
}

s32 func_800C674C(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk8C;
}

s32 func_800C6754(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk95;
}

void func_800C675C(UNKfunc_800C68A0_ARG0* arg0, f32* arg1) {
    ml_vec3f_copy(arg1, arg0->unk64);
}

f32 func_800C6784(UNKfunc_800C68A0_ARG0* arg0)
{
    f32 temp_f2;

    if (arg0->unk95 != 0)
    {
        temp_f2 = arg0->unk74 - 15.0f;
        if (arg0->unk70 < temp_f2)
        {
            return temp_f2;
        }
    }
    return arg0->unk70;
}

struct ModelBin *func_800C67C8(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk0;
}

s32 func_800C67D0(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk9C;
}

f32 func_800C67D8(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk74;
}

s32 func_800C67E0(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk80;
}

CollisionTri *func_800C67E8(UNKfunc_800C68A0_ARG0* arg0) {
    return &arg0->unk10;
}

void *func_800C67F0(UNKfunc_800C68A0_ARG0* arg0) {
    return &arg0->unk4;
}

void func_800C67F8(UNKfunc_800C68A0_ARG0* arg0, u8 arg1[2][4])
{
    s32 var_v0;
    for (var_v0 = 0; var_v0 < 3; var_v0++)
    {
        arg1[var_v0][0] = arg0->unk40[var_v0][0];
        arg1[var_v0][1] = arg0->unk40[var_v0][1];
        arg1[var_v0][2] = arg0->unk40[var_v0][2];
        arg1[var_v0][3] = arg0->unk40[var_v0][3];
    }
}

void func_800C6840(UNKfunc_800C68A0_ARG0* arg0, f32 arg1[3][3])
{
    s32 index;
    for (index = 0; index < 3; index++)
    {
        ml_vec3f_copy(arg1[index], arg0->unk1C[index]);
    }
}

void func_800C68A0(UNKfunc_800C68A0_ARG0* arg0, f32 arg1) {
    arg0->unk78 = arg1;
}

void func_800C68AC(UNKfunc_800C68A0_ARG0* arg0, f32* arg1) {
    ml_vec3f_copy(arg0->unk4C, arg1);
}

void func_800C68CC(UNKfunc_800C68A0_ARG0* arg0, s32 arg1) {
    arg0->unk84 = arg1;
}
void func_800C68D4(UNKfunc_800C68A0_ARG0* arg0, s32 arg1) {
    arg0->unk95 = arg1;
}

void func_800C68DC(UNKfunc_800C68A0_ARG0* arg0) {
    arg0->unk93 = 1;
}

void func_800C68E8(UNKfunc_800C68A0_ARG0 *arg0, s32 arg1, f32 arg2)
{
    if ((arg0->unk9C != 0) && (arg1 == 0))
    {
        arg0->unk93 = 1;
    }
    if (arg1 != 0)
    {
        arg0->unk98 = arg2;
    }
    arg0->unk9C = arg1;
}
