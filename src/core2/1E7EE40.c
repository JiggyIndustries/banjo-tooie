#include "core2/1E7EE40.h"

// TU-NOTE: the .data of this file is defined here in C; values are taken from the ROM.
u32 D_80119510[3] = {0x3FCCCCCD, 0x3F800000, 0x3FA66666};
s32 D_8011951C[9] = {0x3FA66666, 44, 24, 52, 24, 44, 52, 4, 48};
D_80119540_Data* D_80119540 = NULL;

void func_800A5550(void* arg0, UNKfunc_800A5550_ARG1* arg1) {
    _ncbaspline_entrypoint_5(func_80110014(func_800A93E4(arg1->unk1A_5)), arg0, arg1);
}

void func_800A5598(void* arg0, UNKfunc_800A5550_ARG1* arg1) {
    _ncbaspline_entrypoint_6(func_80110014(func_800A93E4(arg1->unk1A_5)), arg0, arg1);
}

void func_800A55E0(void) {
    _cadbmgrDll_entrypoint_0(&D_80119540, 0x7D);
}

void func_800A5608(s32 arg0) {
    _cadbmgrDll_entrypoint_0(&D_80119540, arg0);
}

void func_800A5630()
{
    _cadbmgrDll_entrypoint_1(&D_80119540);
}

void func_800A5654(void) {
    if (D_80119540 != NULL) {
        D_80119540 = defrag(D_80119540);
        D_80119540->unk30 = -1;
        D_80119540->unk34 = 0;
    }
}

void func_800A56A4(void) {
    s32 i;
    s32 j;

    if (D_80119540 != NULL) {
        for (i = 1; i < 9; i++) {
            if (D_80119540->unk20[i - 1] != 0) {
                func_8001B754(D_80119540->unk20[i - 1]);
                D_80119540->unk20[i - 1] = 0;
                D_80119540->unk0[i - 1] = 0;
            }
        }
        for (j = 0; j <= D_80119540->unk38; j++) {
            D_80119540->unk3C[j].unk0 = 0;
            D_80119540->unk3C[j].unk1 = 0xFF;
        }
        D_80119540->unk30 = -1;
        D_80119540->unk34 = 0;
    }
}

s32 func_800A5790(s32 arg0, s32 arg1) {
    s32 addr = (s32)func_8001B798(D_80119540->unk20[arg0 - 1]);

    addr += arg1 * D_8011951C[arg0];
    return addr;
}

s32 func_800A57EC(s32 arg0) {
    return D_8011951C[arg0];
}

s32 func_800A5800(s32 arg0) {
    D_80119540->unk30 = arg0;
    D_80119540->unk34 = func_800A5790(D_80119540->unk3C[arg0].unk0, D_80119540->unk3C[arg0].unk1);
    return D_80119540->unk34;
}

s32 func_800A5854(s32 arg0) {
    return D_80119540->unk3C[arg0].unk0;
}

s32 func_800A586C(void) {
    return D_80119540->unk34;
}

s32 func_800A587C(void) {
    return D_80119540->unk3C[D_80119540->unk30].unk0;
}

s32 func_800A5898(void) {
    return D_80119540->unk30;
}

void func_800A58A8(s32 arg0, s32 arg1) {
    if (arg1 != D_80119540->unk3C[arg0].unk0 && arg1 != 0) {
        _cadbmgrDll_entrypoint_2(D_80119540, arg1, arg0);
    }
}

s32 func_800A58F0(void) {
    return D_80119540->unk38 + 1;
}

s32 func_800A5904(s32 arg0) {
    return func_800A5854(arg0) != 0;
}
