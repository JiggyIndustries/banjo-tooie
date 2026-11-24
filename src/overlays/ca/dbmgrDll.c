#include "ca/dbmgrDll.h"

s32 func_808003D8_cadbmgrDll(D_80119540_Data* arg0, s32 type, s32 count);
s32 func_808004C4_cadbmgrDll(D_80119540_Data* arg0, s32 type, s32 slot);
void func_80800528_cadbmgrDll(D_80119540_Data* arg0, s32 type, s32 index);
void func_808005AC_cadbmgrDll(D_80119540_Data* arg0, s32 type, s32 src, s32 dst);

Vec3f D_80800630_cadbmgrDll = {{0.0f, 0.0f, 0.0f}};

void cadbmgrDll_entrypoint_0(D_80119540_Data** arg0, s32 count)
{
    s32 i;

    *arg0 = heap_alloc(sizeof(D_80119540_Data) + count * sizeof(D_80119540_Entry));
    for (i = 1; i < 9; i++) {
        (*arg0)->unk20[i - 1] = 0;
        (*arg0)->unk0[i - 1] = 0;
    }
    (*arg0)->unk38 = count;
    func_800A56A4();
}

void cadbmgrDll_entrypoint_1(D_80119540_Data** arg0)
{
    func_800A56A4();
    heap_free(*arg0);
    *arg0 = NULL;
}

void func_808000F4_cadbmgrDll(s32 slot)
{
    Vec3f vec = D_80800630_cadbmgrDll;
    s32 type;

    type = func_800A5854(slot);
    func_800A5800(slot);
    if (type == 1 || type == 2 || type == 3 || type == 5) {
        func_800E3980(vec.f);
        _cadbfunc_entrypoint_1(vec.f);
        func_800E3A58(&vec);
        _cadbfunc_entrypoint_3(vec.f);
    } else {
        _cadbfunc_entrypoint_1(vec.f);
        _cadbfunc_entrypoint_3(vec.f);
    }
    _cadbfunc_entrypoint_5(vec.f);
    _cadbfunc_entrypoint_7(1.75f, 3.75f);
    _cadbfunc_entrypoint_9(2.75f, 12.0f);
    _cadbfunc_entrypoint_11(150.0f);
    _cadbfunc_entrypoint_13(40.0f);
    _cadbfunc_entrypoint_15(1.0f);
    _cadbfunc_entrypoint_17(-1);
    _cadbfunc_entrypoint_19(1000.0f);
    _cadbfunc_entrypoint_21(1000.0f);
    _cadbfunc_entrypoint_25(0);
    _cadbfunc_entrypoint_27(0);
    _cadbfunc_entrypoint_23(0);
    _cadbfunc_entrypoint_31(0);
    _cadbfunc_entrypoint_33(0.0f);
    _cadbfunc_entrypoint_35(0);
    switch (type) {
        case 4:
            _cadbfunc_entrypoint_27(0);
            _cadbfunc_entrypoint_23(10);
            break;
        case 1:
            _cadbfunc_entrypoint_28(2, 1);
            break;
        case 7:
            _cadbfunc_entrypoint_25(1);
            break;
    }
}

s32 cadbmgrDll_entrypoint_2(D_80119540_Data* arg0, s32 type, s32 slot)
{
    s32 index;
    s32 i;

    if (arg0->unk3C[slot].unk0 != 0) {
        return 0;
    }
    index = func_808004C4_cadbmgrDll(arg0, type, slot);
    for (i = 0; i < arg0->unk38; i++) {
        if (type == arg0->unk3C[i].unk0 && arg0->unk3C[i].unk1 >= index) {
            arg0->unk3C[i].unk1++;
        }
    }
    arg0->unk3C[slot].unk0 = type;
    arg0->unk3C[slot].unk1 = index;
    func_808003D8_cadbmgrDll(arg0, type, arg0->unk0[type - 1] + 1);
    if (index < arg0->unk0[type - 1] - 1) {
        func_80800528_cadbmgrDll(arg0, type, index);
    }
    func_808000F4_cadbmgrDll(slot);
    return 1;
}

s32 func_808003D8_cadbmgrDll(D_80119540_Data* arg0, s32 type, s32 count)
{
    if (count != 0) {
        if (arg0->unk0[type - 1] != 0) {
            func_8001B710(arg0->unk20[type - 1], func_800A57EC(type) * count);
        } else {
            arg0->unk20[type - 1] = func_8001B668(0, func_800A57EC(type));
        }
    } else if (arg0->unk0[type - 1] != 0) {
        func_8001B754(arg0->unk20[type - 1]);
        arg0->unk20[type - 1] = 0;
    }
    arg0->unk0[type - 1] = count;
    arg0->unk30 = -1;
    arg0->unk34 = 0;
    return 1;
}

s32 func_808004C4_cadbmgrDll(D_80119540_Data* arg0, s32 type, s32 slot)
{
    s32 i;
    s32 index;

    index = arg0->unk0[type - 1];
    for (i = arg0->unk38 - 1; i >= 0; i--) {
        if (type == arg0->unk3C[i].unk0 && slot < i && arg0->unk3C[i].unk1 <= index) {
            index = arg0->unk3C[i].unk1;
        }
    }
    return index;
}

void func_80800528_cadbmgrDll(D_80119540_Data* arg0, s32 type, s32 index)
{
    s32 i;

    for (i = arg0->unk0[type - 1] - 1; index < i; i--) {
        func_808005AC_cadbmgrDll(arg0, type, i - 1, i);
    }
}

void func_808005AC_cadbmgrDll(D_80119540_Data* arg0, s32 type, s32 src, s32 dst)
{
    s32 size;
    void* data;

    size = func_800A57EC(type);
    data = func_8001B798(arg0->unk20[type - 1]);
    rare_memcpy((u8*)data + dst * size, (u8*)data + src * size, size);
}
