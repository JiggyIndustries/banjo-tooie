#include "core2/gc/transition.h"

unkStruct8012AB40 D_8012AB40;
u8 D_8012AB58[0x8];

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
