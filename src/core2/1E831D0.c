#include "core2/1E831D0.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
} Struct_80127760;

Struct_80127760 D_80127760;

u8 D_8011A470[7] = {0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x47};
s16 D_8011A478[2] = {53, 1436};

void func_800A98E0(void) {
    switch (D_80127760.unk0) {
        case 1:
            break;
        case 2:
            _gsattract_entrypoint_3();
            break;
    }
    D_80127760.unk3 = 1;
}

void func_800A9924(s16 arg0, u8 arg1) {
    D_80127760.unk0 = D_80127760.unk1;
    D_80127760.unk1 = 0;
    func_800D3D28();
    switch (D_80127760.unk0) {
        case 1:
        case 2:
            _glrecord_entrypoint_3(D_80127760.unk6, D_80127760.unk8);
            break;
    }
    func_800A9D08();
    joy_update();
}

void func_800A9998(void) {
    switch (D_80127760.unk0) {
        case 1:
            func_800E80A0();
            break;
        case 2:
            _gsattract_entrypoint_0();
            break;
    }
    if (D_80127760.unk4) {
        D_80127760.unk4 = 0;
    }
    func_800A1618(1);
}

void func_800A9A14(void) {
    globalTimer_getTime();
    _gcgoto_entrypoint_14(1);
    if (D_80127760.unk2 && !D_80127760.unk3) {
        func_800A98E0();
    }
    switch (D_80127760.unk0) {
        case 1:
            func_800E8144();
            break;
        case 2:
            _gsattract_entrypoint_1();
            break;
    }
}

void func_800A9AA4(Gfx** arg0) {
    switch (D_80127760.unk0) {
        case 1:
            func_800E817C(arg0);
            break;
        case 2:
            _gsattract_entrypoint_2(arg0);
            break;
    }
}

void func_800A9AF8(void) {
    switch (D_80127760.unk0) {
        case 1:
            func_800E8104();
            break;
        case 2:
            break;
    }
    if (!D_80127760.unk4) {
        func_800D3D58();
        D_80127760.unk0 = 0;
        _glrecord_entrypoint_4();
    }
    D_80127760.unk2 = D_80127760.unk3 = 0;
    func_800A1618(0);
}

void func_800A9B84(void) {
}

void func_800A9B8C(s32 arg0, s32 arg1) {
    D_80127760.unkA = arg0;
    D_80127760.unkC = arg1;
}

// func_800A9BA0
void demo_playDemo(DemoState arg0, MapId arg1, s32 arg2) {
    D_80127760.unk1 = arg0;
    if (D_80127760.unk0) {
        D_80127760.unk4 = 1;
    }
    D_80127760.unk6 = arg1;
    D_80127760.unk8 = arg2;
    game_setNextMapResettingLevel(arg1, arg2);
    game_setMapTransition(1);
    game_setMapChangeRequest(3);
}

void func_800A9BFC(s32 arg0, s32 arg1, s32 arg2) {
    func_800A9B84();
    func_800A9B8C(map_getCurrent(), func_800EA090());
    demo_playDemo(arg0, arg1, arg2);
}

void func_800A9C50(void) {
    if (!func_800A8264()) {
        game_setNextMapResettingLevel(D_80127760.unkA, D_80127760.unkC);
        game_setMapTransition(1);
        game_setMapChangeRequest(1);
    }
}

s32 func_800A9C98(void) {
    return D_80127760.unk0 != 0;
}

s32 func_800A9CAC(void) {
    return D_80127760.unk0 ? TRUE : FALSE;
}

s32 func_800A9CD0(void) {
    return D_80127760.unk0;
}

void func_800A9CDC(void) {
    if (!D_80127760.unk2) {
        D_80127760.unk2 = 1;
    }
}

void func_800A9D00(void) {
}

void func_800A9D08(void) {
    s32 i;

    func_800D39A8();
    func_800D39DC(0);
    func_800D3A88();
    for (i = 0; i < sizeof(D_8011A470); i++) {
        func_800D3AF0(D_8011A470[i]);
    }
    for (i = 0; i < 2; i++) {
        func_800D3A20(D_8011A478[i]);
    }
}
