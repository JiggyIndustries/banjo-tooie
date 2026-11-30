#include "core2/vtx/gclights.h"

UnkD_8012AB00 D_8012AB00;
u8 D_8012AB38[0x8];




s32 func_800C8594(unkStruct800C85A0* arg0, s32 arg1);
u8 func_800C8588(unkStruct800C85A0* arg0, s32 arg1);
s32 func_800C8560(unkStruct800C85A0* arg0, s32 arg1);

s32 D_8011A930 = 256;
s32 D_8011A934 = 1;
unkStruct800C84B0 D_8011A938[4] = {{512, 10, 768, 9, 1024, 6, 1280, 5}, {1536, 3, 1792, 7, 2048, 8, 2304, 2}, {2560,
    11, 2816, 16, 3072, 17, 3328, 18}, {3584, 20, 3840, 21, 4096, 24, 4352, 25}};
s32 D_8011A9B8[2] = {0, 0};
s32 (*D_8011A9C0[3])(unkStruct800C85A0*, s32) = {func_800C8594, (s32 (*)(unkStruct800C85A0*, s32))func_800C8588, func_800C8560};
f32 D_8011A9CC[3] = {0.0f, 0.0f, 0.0f};
f32 D_8011A9D8[2] = {1.5e+02f, 3e+03f};
s32 D_8011A9E0[3] = {0xFF, 0xFF, 0xFF};
f32 D_8011A9EC[3] = {0.0f, -16000.0f, 0.0f};
f32 D_8011A9F8[2] = {0.0f, 1.0f};
s32 D_8011AA00[3] = {0, 0, 0};

s32 func_800C84B0(s32 arg0) {
    unkStruct800C84B0* var_a0;
    s32 temp_v0;

    temp_v0 = arg0 & 0x1F00;
    if (arg0 & 0x20000) {
        return 4;
    }
    if (temp_v0 == 0) {
        return 0;
    }
    if (temp_v0 == D_8011A930) {
        return D_8011A934;
    }
    var_a0 = D_8011A938;
    while (1) {
        if (temp_v0 == var_a0->unk0) {
            return var_a0->unk4;
        }
        if (temp_v0 == var_a0->unk8) {
            return var_a0->unkC;
        }
        if (temp_v0 == var_a0->unk10) {
            return var_a0->unk14;
        }
        if (temp_v0 == var_a0->unk18) {
            return temp_v0 = var_a0->unk1C;
        }
        var_a0++;
        // BUG: the table's end taken as the address of the data that follows it.
#ifdef AVOID_UB
        if (var_a0 == &D_8011A938[ARRLEN(D_8011A938)]) {
#else
        if (var_a0 == (unkStruct800C84B0*)D_8011A9B8) {
#endif
            return 1;
        }
    }
}

s32 func_800C8560(unkStruct800C85A0* arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = arg0->unk16 != 0;
    if (var_v0 != 0) {
        return (arg0->unk15 & arg1) != 0;
    }
#ifdef AVOID_UB
    return var_v0;
#endif
}

u8 func_800C8588(unkStruct800C85A0* arg0, s32 arg1) {
    return arg0->unk14;
}

s32 func_800C8594(unkStruct800C85A0* arg0, s32 arg1) {
    return arg0->unk15 & arg1;
}

s32 func_800C85A0(s32 (*arg0)(unkStruct800C85A0*, s32), s32 arg1) {
    unkStruct800C85A0* sp2C;
    unkStruct800C85A0* temp_v0;
    unkStruct800C85A0* var_s0;

    sp2C = vector_begin(D_8012AB00.unk0);
    temp_v0 = vector_end(D_8012AB00.unk0);
    for (var_s0 = sp2C; var_s0 < temp_v0; var_s0++) {
        if ((var_s0->unk15 != 0) && (arg0(var_s0, arg1) != 0) && ((var_s0->unk17 != 0) || (var_s0->unk18 != 0))) {
            return (var_s0 - sp2C) + 1;
        }
    }
    return 0;
}

s32 func_800C8678(s32 arg0, s32 (*arg1)(unkStruct800C85A0*, s32), s32 arg2) {
    unkStruct800C85A0* sp2C;
    unkStruct800C85A0* temp_v0;
    unkStruct800C85A0* var_s0;

    sp2C = vector_begin(D_8012AB00.unk0);
    var_s0 = vector_at(D_8012AB00.unk0, arg0 - 1);
    temp_v0 = vector_end(D_8012AB00.unk0);
    var_s0++;
    for (; var_s0 < temp_v0; var_s0++) {
        if ((var_s0->unk15 != 0) && (arg1(var_s0, arg2) != 0) && ((var_s0->unk17 != 0) || (var_s0->unk18 != 0))) {
            return (var_s0 - sp2C) + 1;
        }
    }
    return 0;
}

s32 func_800C8760(s32 arg0, s32 arg1) {
    return func_800C85A0(D_8011A9C0[arg0], arg1);
}

s32 func_800C878C(s32 arg0, s32 arg1, s32 arg2) {
    return func_800C8678(arg0, D_8011A9C0[arg1], arg2);
}

void func_800C87B8(s32* arg0) {
    ml_vec3i_copy(arg0, D_8012AB00.unk4);
}

void func_800C87DC(s32* arg0) {
    ml_vec3i_copy(arg0, D_8012AB00.unk10);
}

void func_800C8800(s32 arg0, f32* arg1) {
    ml_vec3s_to_vec3f(arg1, vector_at(D_8012AB00.unk0, arg0 - 1));
}

void func_800C883C(s32 arg0, f32* arg1) {
    unkStruct800C85A0* temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);

    arg1[0] = temp_v0->unk6;
    arg1[1] = temp_v0->unk8;
}

void func_800C8898(s32 arg0, f32* arg1) {
    unkStruct800C85A0* temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);

    arg1[0] = temp_v0->unk6;
    arg1[1] = temp_v0->unk8;
    arg1[2] = temp_v0->unk10;
}

void func_800C8900(s32 arg0, s32* arg1) {
    unkStruct800C85A0* temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);

    if (temp_v0->unk17 == 0) {
        ml_vec3i_assign_value(arg1, 0, 0, 0);
        return;
    }
    func_800F2EE0(arg1, &temp_v0->unkA);
}

void func_800C8960(s32* arg0, f32* arg1) {
    if (arg0 != NULL) {
        ml_vec3i_copy(arg0, D_8012AB00.unk1C);
    }
    if (arg1 != NULL) {
        ml_vec3f_copy(arg1, D_8012AB00.unk28);
    }
}

u8 func_800C89A8(s32 arg0) {
    unkStruct800C85A0* temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);
    return temp_v0->unk15;
}

u8 func_800C89D8(s32 arg0) {
    unkStruct800C85A0* temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);
    return temp_v0->unk19;
}

void func_800C8A08(void) {
    unkStruct800C85A0* sp1C;
    unkStruct800C85A0* temp_v0;
    unkStruct800C85A0* var_v1;

    sp1C = vector_begin(D_8012AB00.unk0);
    temp_v0 = vector_end(D_8012AB00.unk0);
    for (var_v1 = sp1C; var_v1 < temp_v0; var_v1++) {
        if (var_v1->unk15 != 0) {
            if (var_v1->unk16 == 2) {
                var_v1->unk15 = 0;
            } else {
                var_v1->unk16 = 0;
            }
            if (var_v1->unk18 != 0) {
                var_v1->unk18 = 0;
            }
            var_v1->unk19 = 0;
        }
    }
}

// func_800C8A98
s32 light_createNew(void) {
    unkStruct800C85A0* sp24;
    unkStruct800C85A0* temp_v0;
    unkStruct800C85A0* var_a2;
    s32 sp18;

    sp24 = vector_begin(D_8012AB00.unk0);
    temp_v0 = vector_end(D_8012AB00.unk0);
    for (var_a2 = sp24; var_a2 < temp_v0; var_a2++) {
        if (var_a2->unk15 == 0) {
            break;
        }
    }
    if (var_a2 == temp_v0) {
        var_a2 = vector_push_back(&D_8012AB00.unk0);
    }
    sp18 = vector_index_of(D_8012AB00.unk0, var_a2) + 1;
    var_a2->unk15 = 0xB;
    var_a2->unk16 = var_a2->unk17 = 1;
    var_a2->unk14 = 0;
    var_a2->unk18 = 0;
    var_a2->unk19 = 0;
    light_setPosition(sp18, D_8011A9CC);
    func_800C8D4C(sp18, D_8011A9D8);
    light_setColors(sp18, D_8011A9E0);
    return sp18;
}

void func_800C8B84(s32 arg0) {
    unkStruct800C85A0* sp1C = vector_at(D_8012AB00.unk0, arg0 - 1);

    light_setPosition(arg0, D_8011A9EC);
    func_800C8D4C(arg0, D_8011A9F8);
    light_setColors(arg0, D_8011AA00);
    sp1C->unk16 = 2;
}

void func_800C8BF4(void) {
    vector_size(D_8012AB00.unk0);
}

s32 func_800C8C18(void) {
    unkStruct800C85A0* sp24;
    s32 sp20;
    s32 sp1C;
    unkStruct800C85A0* var_v1;

    sp24 = vector_end(D_8012AB00.unk0);
    sp1C = 0;
    for (var_v1 = vector_begin(D_8012AB00.unk0); var_v1 < sp24; var_v1++) {
        if ((var_v1->unk15 != 0) && (var_v1->unk14 != 0)) {
            sp1C++;
        }
    }
    return sp1C;
}

void func_800C8C90(s32* arg0) {
    ml_vec3i_copy(D_8012AB00.unk4, arg0);
}

// func_800C8CB8
void light_setPosition(s32 arg0, f32* arg1) {
    unkStruct800C85A0* sp24;
    s16 sp1C[3];

    sp24 = vector_at(D_8012AB00.unk0, arg0 - 1);
    ml_vec3f_to_vec3s(sp1C, arg1);
    if ((sp24->unk0 != sp1C[0]) || (sp24->unk2 != sp1C[1]) || (sp24->unk4 != sp1C[2])) {
        ml_vec3s_copy(&sp24->unk0, sp1C);
        sp24->unk16 = sp24->unk19 = 1;
    }
}

void func_800C8D4C(s32 arg0, f32* arg1) {
    s32 pad;
    s16 sp18[2];
    unkStruct800C85A0* temp_v0;

    temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);
    sp18[0] = arg1[0];
    sp18[1] = arg1[1];
    if (sp18[1] < sp18[0]) {
        sp18[1] = sp18[0];
    }
    if (sp18[1] < sp18[0]) {
        sp18[0] = sp18[1];
    }
    if (sp18[0] == sp18[1]) {
        sp18[1] += 1;
    }
    if ((temp_v0->unk6 != sp18[0]) || (temp_v0->unk8 != sp18[1])) {
        temp_v0->unk6 = sp18[0];
        temp_v0->unk8 = sp18[1];
        temp_v0->unk10 = 1.0f / (f32)(sp18[1] - sp18[0]);
        temp_v0->unk16 = temp_v0->unk19 = 1;
    }
}

void func_800C8E54(s32 arg0, f32 arg1, f32 arg2) {
    f32 sp18[2];

    sp18[0] = arg1;
    sp18[1] = arg2;
    func_800C8D4C(arg0, sp18);
}

// func_800C8E84
void light_setColors(s32 arg0, s32 *arg1) {
    unkStruct800C85A0* temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);

    if ((temp_v0->unkA != arg1[0]) || (temp_v0->unkB != arg1[1]) || (temp_v0->unkC != arg1[2])) {
        temp_v0->unkA = arg1[0];
        temp_v0->unkB = arg1[1];
        temp_v0->unkC = arg1[2];
        temp_v0->unk16 = 1;
    }
}

void func_800C8F08(s32* arg0, f32* arg1) {
    if (arg0 != NULL) {
        ml_vec3i_copy(D_8012AB00.unk1C, arg0);
    }
    if (arg1 != NULL) {
        ml_vec3f_copy(D_8012AB00.unk28, arg1);
        ml_vec3f_normalizeMagnitude(D_8012AB00.unk28);
    }
}

void func_800C8F64(s32 arg0, s32 arg1) {
    unkStruct800C85A0* temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);

    if (arg1 != temp_v0->unk15) {
        temp_v0->unk15 = arg1;
        temp_v0->unk16 = 1;
    }
}

void func_800C8FB0(s32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 sp1C[3];

    sp1C[0] = arg1;
    sp1C[1] = arg2;
    sp1C[2] = arg3;
    light_setColors(arg0, sp1C);
}

void func_800C8FE0(s32 arg0, s32 arg1) {
    unkStruct800C85A0* temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);

    if (temp_v0->unk16 == 0) {
        temp_v0->unk16 = arg1 != temp_v0->unk17;
    }
    temp_v0->unk17 = arg1;
    if (arg1 == 0) {
        temp_v0->unk18 = 1;
    }
}

s32 func_800C9044(s32 arg0) {
    unkStruct800C85A0* temp_v0 = vector_at(D_8012AB00.unk0, arg0 - 1);
    return temp_v0->unk17;
}

void func_800C9074(void) {
    if (D_8012AB00.unk0 != 0) {
        D_8012AB00.unk0 = vector_defrag(D_8012AB00.unk0);
    }
}

void func_800C90AC(void)
{
    _gclightsDll_entrypoint_0(&D_8012AB00.unk0);
}

void func_800C90D0(void)
{
    _gclightsDll_entrypoint_1(&D_8012AB00.unk0);
}

void func_800C90F4(File *arg0) {
    _gclightsDll_entrypoint_2(&D_8012AB00.unk0, arg0);
}

Vector** func_800C911C(void) {
    return &D_8012AB00.unk0;
}

s32 func_800C9128(f32 *arg0) {
    return _gclightsDll_entrypoint_3(&D_8012AB00.unk0, arg0);
}
