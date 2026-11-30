#include "core2/nc/cameranodelist.h"

f32 D_80119510[4] = {1.6f, 1.0f, 1.3f, 1.3f};
s32 D_80119520[8] = {44, 24, 52, 24, 44, 52, 4, 48};
D_80119540_Data* D_80119540 = NULL;

void func_800A5550(Prop *arg0, Unk80132ED0* arg1) {
    _ncbaspline_entrypoint_5(func_80110014(func_800A93E4(arg1->unk18_5)), arg0, arg1);
}

void func_800A5598(Prop *arg0, Unk80132ED0* arg1) {
    _ncbaspline_entrypoint_6(func_80110014(func_800A93E4(arg1->unk18_5)), arg0, arg1);
}

void func_800A55E0(void) {
    _cadbmgrDll_entrypoint_0(&D_80119540, 0x7D);
}

void func_800A5608(s32 arg0) {
    _cadbmgrDll_entrypoint_0(&D_80119540, arg0);
}

void func_800A5630(void)
{
    _cadbmgrDll_entrypoint_1(&D_80119540);
}

void func_800A5654(void) {
    if (D_80119540 != NULL) {
        D_80119540 = defrag(D_80119540);
        D_80119540->unk30 = -1;
        D_80119540->unk34 = NULL;
    }
}

void func_800A56A4(void) {
    s32 i;
    s32 j;

    if (D_80119540 != NULL) {
        for (i = 1; i < 9; i++) {
            if (D_80119540->unk20[i - 1] != 0) {
                handle_free(D_80119540->unk20[i - 1]);
                D_80119540->unk20[i - 1] = 0;
                D_80119540->unk0[i - 1] = 0;
            }
        }
        for (j = 0; j <= D_80119540->unk38; j++) {
            D_80119540->unk3C[j].unk0 = 0;
            D_80119540->unk3C[j].unk1 = 0xFF;
        }
        D_80119540->unk30 = -1;
        D_80119540->unk34 = NULL;
    }
}

u8 *func_800A5790(s32 arg0, s32 arg1) {
    u8 *addr = handle_getPointer(D_80119540->unk20[arg0 - 1]);

    addr += arg1 * D_80119520[arg0 - 1];
    return addr;
}

s32 func_800A57EC(s32 arg0) {
    return D_80119520[arg0 - 1];
}

u8 *func_800A5800(s32 arg0) {
    D_80119540->unk30 = arg0;
    D_80119540->unk34 = func_800A5790(D_80119540->unk3C[arg0].unk0, D_80119540->unk3C[arg0].unk1);
    return D_80119540->unk34;
}

s32 func_800A5854(s32 arg0) {
    return D_80119540->unk3C[arg0].unk0;
}

u8 *func_800A586C(void) {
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
