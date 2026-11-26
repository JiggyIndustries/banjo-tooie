#include "core2/1EA1DA0.h"

typedef struct {
    /* 0x00 */ Vector* unk0;
    /* 0x04 */ s32 unk4[3];
    /* 0x10 */ s32 unk10[3];
    /* 0x1C */ s32 unk1C[3];
    /* 0x28 */ f32 unk28[3];
} UnkD_8012AB00;

UnkD_8012AB00 D_8012AB00;
u8 D_8012AB38[0x8];
unkStruct8012AB40 D_8012AB40;
u8 D_8012AB58[0x8];
// The timed function queue and its clock.
// D_8012AB60
unkStruct8012AB60 sTimedFuncQueue;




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

s32 func_800C8A98(void) {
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
    func_800C8CB8(sp18, D_8011A9CC);
    func_800C8D4C(sp18, D_8011A9D8);
    func_800C8E84(sp18, D_8011A9E0);
    return sp18;
}

void func_800C8B84(s32 arg0) {
    unkStruct800C85A0* sp1C = vector_at(D_8012AB00.unk0, arg0 - 1);

    func_800C8CB8(arg0, D_8011A9EC);
    func_800C8D4C(arg0, D_8011A9F8);
    func_800C8E84(arg0, D_8011AA00);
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

void func_800C8CB8(s32 arg0, f32* arg1) {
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

void func_800C8E84(s32 arg0, s32 *arg1) {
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
    func_800C8E84(arg0, sp1C);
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

Transition* func_800C9150(s32 arg0) {
    Transition* var_a2;

    var_a2 = func_800C91C8(arg0);
    if (var_a2 == NULL) {
        var_a2 = heap_alloc(sizeof(Transition));
        bzero(var_a2, sizeof(Transition));
        D_8012AB40.unk0[D_8012AB40.unk14] = var_a2;
        D_8012AB40.unk14++;
        _gctransitionDll_entrypoint_8(var_a2, arg0);
    }
    return var_a2;
}

Transition* func_800C91C8(s32 arg0) {
    s32 i;
    for (i = 0; i < D_8012AB40.unk14; i++) {
        if (arg0 == D_8012AB40.unk0[i]->unk0) {
            return D_8012AB40.unk0[i];
        }
    }
    return NULL;
}

void func_800C9214(Transition* arg0) {
    s32 i;

    for (i = 0; i < D_8012AB40.unk14; i++) {
        if (D_8012AB40.unk0[i] == arg0) {
            heap_free(D_8012AB40.unk0[i]);
            D_8012AB40.unk0[i] = D_8012AB40.unk0[--D_8012AB40.unk14];
            return;
        }
    }
}

void func_800C929C(void)
{
	D_8012AB40.unk14 = 0;
}

void func_800C92A8(void) {
    s32 i;

    for (i = 0; i < D_8012AB40.unk14; i++) {
        _gctransitionDll_entrypoint_9(D_8012AB40.unk0[i]);
    }
}

void func_800C9310(void) {
    if (D_8012AB40.unk14 != 0) {
        do {
            _gctransitionDll_entrypoint_5(D_8012AB40.unk0[0]);
        } while (D_8012AB40.unk14 != 0);
    }
}

void func_800C9358(GraphicsBuffers * arg0, s32 arg1) {
    s32 temp_a1;
    s32 var_s1;

    if (D_8012AB40.unk14) {
        for (var_s1 = 0; var_s1 < D_8012AB40.unk14; var_s1++) {
            temp_a1 = (D_8012AB40.unk0[var_s1])->unk0;
            if (temp_a1 != 4) {
                func_800A8BD4(&arg0->gfx, temp_a1, arg1);
                _gctransitionDll_entrypoint_0(D_8012AB40.unk0[var_s1], arg0);
            }
        }
        func_800A8CCC(&arg0->gfx, arg1);
    }
}

void func_800C940C(GraphicsBuffers * arg0, s32 arg1) {
    Transition* temp_a2;
    s32 var_v1;
    s32 new_var;

    if (D_8012AB40.unk14) {
        for (var_v1 = 0; var_v1 < D_8012AB40.unk14; var_v1++) {
            temp_a2 = D_8012AB40.unk0[var_v1];
            if ((new_var = temp_a2->unk0) == 4) {
                _gctransitionDll_entrypoint_0(temp_a2, arg0);
                return;
            }
        }
    }
}

void func_800C9484(void) {
    s32 i;

    for (i = 0; i < D_8012AB40.unk14; i++) {
        if (D_8012AB40.unk0[i] != NULL) {
            if (D_8012AB40.unk0[i]->anctrl != NULL) {
                D_8012AB40.unk0[i]->anctrl = func_8008AEB4(D_8012AB40.unk0[i]->anctrl);
            }
            D_8012AB40.unk0[i] = defrag(D_8012AB40.unk0[i]);
        }
    }
}

s32 func_800C9510(void) {
    Transition* temp_v0 = func_800C91C8(4);

    if (temp_v0 != NULL) {
        return _gctransitionDll_entrypoint_4(temp_v0);
    }
    return 0;
}

s32 func_800C954C(void) {
    Transition* temp_v0 = func_800C91C8(4);

    if (temp_v0 != NULL) {
        return _gctransitionDll_entrypoint_3(temp_v0);
    }
    return 0;
}

f32 func_800C9588(void) {
    return 300.0f;
}

void func_800C9598(void) {
    Transition* var_a0 = func_800C91C8(4);

    if (var_a0 == NULL) {
        var_a0 = func_800C9150(4);
    }
    _gctransitionDll_entrypoint_1(var_a0);
}

s32 func_800C95D4(void) {
    Transition* temp_v0 = func_800C91C8(4);

    if (temp_v0 != NULL) {
        return _gctransitionDll_entrypoint_2(temp_v0);
    }
    return 1;
}

void func_800C9610(void) {
    Transition* var_a0 = func_800C91C8(4);

    if (var_a0 == NULL) {
        var_a0 = func_800C9150(4);
    }
    _gctransitionDll_entrypoint_6(var_a0);
}

void func_800C964C(s32 arg0) {
    Transition* var_a0 = func_800C91C8(4);

    if (var_a0 == NULL) {
        var_a0 = func_800C9150(4);
    }
    _gctransitionDll_entrypoint_7(var_a0, arg0);
}

void func_800C968C(s32 arg0, s32 arg1) {
    Transition* var_a0 = func_800C91C8(arg0);

    if (var_a0 == NULL) {
        var_a0 = func_800C9150(arg0);
    }
    _gctransitionDll_entrypoint_7(var_a0, arg1);
}

s32 func_800C96CC(s32 arg0) {
    Transition* temp_v0 = func_800C91C8(arg0);

    if (temp_v0 != NULL) {
        return (temp_v0->kind == temp_v0->info.next_kind) ? 1 : 0;
    }
    return 0;
}

s32 func_800C9714(s32 arg0) {
    Transition* temp_v0 = func_800C91C8(arg0);

    if (temp_v0 != NULL) {
        return _gctransitionDll_entrypoint_3(temp_v0);
    }
    return 1;
}

// func_800C9750
TimedFunction* __timedFuncQueue_insert(f32 arg0, s32 arg1, void (*arg2)(), s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    TimedFunction* sp24;
    Vector* var_a0;
    TimedFunction* temp_v0_2;
    TimedFunction* var_v1;
    TimedFunction* temp_v0_3;

    var_a0 = sTimedFuncQueue.unk0;
    if (var_a0 == NULL) {
        sTimedFuncQueue.unk0 = vector_new(sizeof(TimedFunction), 8);
        var_a0 = sTimedFuncQueue.unk0;
    }
    sp24 = vector_begin(var_a0);
    temp_v0_2 = vector_end(sTimedFuncQueue.unk0);
    if (temp_v0_2 == sp24) {
        sTimedFuncQueue.unk4 = 0.0f;
    } else {
        arg0 += sTimedFuncQueue.unk4;
    }
    for (var_v1 = sp24; var_v1 < temp_v0_2; var_v1++) {
        if (arg0 < var_v1->time) {
            break;
        }
    }
    temp_v0_3 = vector_insert(&sTimedFuncQueue.unk0, var_v1 - sp24);
    temp_v0_3->time = arg0;
    temp_v0_3->argc = arg1;
    temp_v0_3->func = arg2;
    temp_v0_3->arg[0] = arg3;
    temp_v0_3->arg[1] = arg4;
    temp_v0_3->arg[2] = arg5;
    temp_v0_3->arg[3] = arg6;
    temp_v0_3->arg[4] = arg7;
    return temp_v0_3;
}

// func_800C986C
void __timedFunc_execute(TimedFunction* arg0) {
    switch (arg0->argc) {
    case 0:
        arg0->func();
        break;
    case 1:
        arg0->func(arg0->arg[0]);
        break;
    case 2:
        arg0->func(arg0->arg[0], arg0->arg[1]);
        break;
    case 3:
        arg0->func(arg0->arg[0], arg0->arg[1], arg0->arg[2]);
        break;
    case 4:
        arg0->func(arg0->arg[0], arg0->arg[1], arg0->arg[2], arg0->arg[3]);
        break;
    case 5:
        arg0->func(arg0->arg[0], arg0->arg[1], arg0->arg[2], arg0->arg[3], arg0->arg[4]);
        break;
    case 6:
        arg0->func(&arg0->data);
        break;
    }
}

// Plays music at a volume (timed call target).
void func_800C9974(u32 arg0, u32 arg1)
{
    func_800FC63C(arg0, arg1);
}

void func_800C9994(u32 arg0, u32 arg1, u32 arg2)
{
    func_800FCAE0(arg0, arg1, arg2);
}

// Plays a sound with the pitch passed in thousandths (timed call target).
void func_800C99B4(s32 arg0, s32 arg1, s32 arg2) {
    func_800C3FF0(arg0, arg1 / 1000.0f, arg2);
}

// Plays a positional sound from a packed argument (timed call target).
// func_800C99F0
void __timed_playSfxAtPosition(unkStruct800C99F0* arg0) {
    func_800C4244(arg0->sfx_id, arg0->unk4, arg0->unk8, arg0->unkC, arg0->unk18, arg0->unk1C);
}

// Shows a dialog from a packed argument (timed call target).
void func_800C9A38(unkStruct800C9A38* arg0) {
    f32* sp28;

    sp28 = arg0->unkC;
    if (ml_vec3f_is_zero(sp28) != 0) {
        _subaddiedialog_entrypoint_11(arg0->unk0, arg0->unk4, arg0->unk8, NULL, arg0->unk18);
        return;
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg0->unk4, arg0->unk8, sp28, arg0->unk18);
}

void func_800C9AB0(s32 arg0) {
    switch (arg0) {
    case 1:
        func_80090708(1);
        break;
    case 2:
        func_80090708(3);
        break;
    case 3:
        func_80090708(2);
        break;
    case 0:
        func_80090708(0);
        break;
    case 5:
        func_800A51C0();
        break;
    }
}

void func_800C9B30(Unk80132ED0* arg0, s32 arg1, s32 arg2)
{
    Unk80132ED0* sp1C = arg0;
    s32* p2 = &arg2;
    s32* p1 = &arg1;
    s32* p0 = (s32*)&arg0;

    if (sp1C->unk12_1) {
    }
    if ((func_801069A4(sp1C) != 0) && (arg1 == ((u32)sp1C->unk12_1)))
    {
        func_8010114C(sp1C, 0x22, arg2);
    }
}

// Clears the timed function queue.
void func_800C9B84(void) {
    if (sTimedFuncQueue.unk0 != NULL) {
        vector_clear(sTimedFuncQueue.unk0);
    }
}

// func_800C9BB4
void timed_playSfx(f32 arg0, s32 arg1, f32 arg2, s32 arg3) {
    timedFunc_set_3(arg0, func_800C99B4, arg1, arg2 * 1000.0f, arg3);
}

// Plays music after a delay.
void func_800C9C04(f32 arg0, u32 arg1, u32 arg2) {
    timedFunc_set_2(arg0, func_800C9974, arg1, arg2);
}

void func_800C9C34(f32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    timedFunc_set_3(arg0, func_800C9994, arg1, arg2, arg3);
}

// func_800C9C70
void timed_playSfxAtPosition(f32 arg0, u32 arg1, f32 arg2, u32 arg3, f32* arg4, f32 arg5, f32 arg6) {
    unkStruct800C9C70 sp18;

    sp18.unk0 = arg1;
    sp18.unk8 = arg3;
    sp18.unk4 = arg2;
    sp18.unk18 = arg5;
    sp18.unk1C = arg6;
    ml_vec3f_copy(sp18.unkC, arg4);
    timedFunc_set_6(arg0, __timed_playSfxAtPosition, &sp18);
}

// Shows a dialog after a delay?
void func_800C9CD0(f32 arg0, Unk80132ED0* arg1, u32 arg2, u32 arg3, f32* arg4, s16 arg5) {
    unkStruct800C9A38 sp1C;

    sp1C.unk0 = arg1;
    sp1C.unk4 = arg2;
    sp1C.unk8 = arg3;
    sp1C.unk18 = arg5;
    if (arg4 != NULL) {
        ml_vec3f_copy(sp1C.unkC, arg4);
    } else {
        ml_vec3f_clear(sp1C.unkC);
    }
    timedFunc_set_6(arg0, func_800C9A38, &sp1C);
}

void func_800C9D38(f32 arg0, s32 arg1) {
    timedFunc_set_1(arg0, func_800C9AB0, arg1);
}

void func_800C9D60(f32 arg0, s32 arg1) {
    timedFunc_set_1(arg0, func_800A54F8, arg1);
}

void func_800C9D88(f32 arg0) {
    timedFunc_set_0(arg0, func_800A5524);
}

// func_800C9DAC
void timedFunc_set_0(f32 arg0, void (*arg1)(void)) {
    __timedFuncQueue_insert(arg0, 0, arg1, 0, 0, 0, 0, 0);
}

// func_800C9DE4
void timedFunc_set_1(f32 arg0, void (*arg1)(s32), s32 arg2) {
    __timedFuncQueue_insert(arg0, 1, arg1, arg2, 0, 0, 0, 0);
}

// func_800C9E20
void timedFunc_set_2(f32 arg0, void (*arg1)(), s32 arg2, s32 arg3) {
    __timedFuncQueue_insert(arg0, 2, arg1, arg2, arg3, 0, 0, 0);
}

// func_800C9E64
void timedFunc_set_3(f32 arg0, void (*arg1)(), s32 arg2, s32 arg3, s32 arg4) {
    __timedFuncQueue_insert(arg0, 3, arg1, arg2, arg3, arg4, 0, 0);
}

// func_800C9EAC
void timedFunc_set_4(f32 arg0, void (*arg1)(s32, s32, s32, s32), s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    __timedFuncQueue_insert(arg0, 4, arg1, arg2, arg3, arg4, arg5, 0);
}

// func_800C9EF8
void timedFunc_set_6(f32 arg0, void (*arg1)(), void* arg2) {
    rare_memcpy(__timedFuncQueue_insert(arg0, 6, arg1, 0, 0, 0, 0, 0)->data, arg2, 0x50);
}

// func_800C9F48
void timed_sendDelayElapsed(f32 arg0, Unk80132ED0 *arg1, s32 arg2) {
    __timedFuncQueue_insert(arg0, 3, func_800C9B30, *(s32*)&arg1, arg1->unk12_1, arg2, 0, 0);
}

// func_800C9F94
s32 timedFuncQueue_is_empty(void) {
    s32 var_v0;

    var_v0 = sTimedFuncQueue.unk0 == NULL;
    if (var_v0 == 0) {
        var_v0 = vector_size(sTimedFuncQueue.unk0) == 0;
        return var_v0;
    }
#ifdef AVOID_UB
    return var_v0;
#endif
}

// func_800C9FD0
void timedFuncQueue_flush(void) {
    TimedFunction* temp_v0;
    TimedFunction sp24;

    if (sTimedFuncQueue.unk0 != NULL) {
        if (vector_size(sTimedFuncQueue.unk0) > 0) {
            do {
                temp_v0 = vector_begin(sTimedFuncQueue.unk0);
                rare_memcpy(&sp24, temp_v0, 0x70mpf1uvs02n\t);
                vector_erase(sTimedFuncQueue.unk0, 0);
                __timedFunc_execute(&sp24);
            } while (vector_size(sTimedFuncQueue.unk0) > 0);
        }
        vector_free(sTimedFuncQueue.unk0);
        sTimedFuncQueue.unk0 = NULL;
    }
}

// func_800CA060
void timedFuncQueue_free(void) {
    if (sTimedFuncQueue.unk0 != NULL) {
        vector_free(sTimedFuncQueue.unk0);
        sTimedFuncQueue.unk0 = NULL;
    }
}

// Only resets the queue clock; the vector is made on first insert.
// func_800CA098
void timedFuncQueue_init(void) {
    sTimedFuncQueue.unk4 = 0.0f;
}

// func_800CA0A8
void timedFuncQueue_update(void) {
    f32* temp_v0;
    TimedFunction sp24;

    if (timedFuncQueue_is_empty() == 0) {
        sTimedFuncQueue.unk4 += time_getDelta();
        if (vector_size(sTimedFuncQueue.unk0) > 0) {
            do {
                temp_v0 = vector_begin(sTimedFuncQueue.unk0);
                if (sTimedFuncQueue.unk4 < *temp_v0) {
                    break;
                }
                rare_memcpy(&sp24, temp_v0, 0x70mpf1uvs02n\t);
                vector_erase(sTimedFuncQueue.unk0, 0);
                __timedFunc_execute(&sp24);
            } while (vector_size(sTimedFuncQueue.unk0) > 0);
        }
        if (vector_size(sTimedFuncQueue.unk0) == 0) {
            vector_free(sTimedFuncQueue.unk0);
            sTimedFuncQueue.unk0 = NULL;
        }
    }
}

// func_800CA174
void timedFuncQueue_defrag(void) {
    if (sTimedFuncQueue.unk0 != NULL) {
        sTimedFuncQueue.unk0 = vector_defrag(sTimedFuncQueue.unk0);
    }
}

