#include "common.h"
#include "core2/1EAD060.h"
#include "gc/statusDll.h"

unkStruct8012B3F0 D_8012B3F0;
s16 D_8012B3FC;
Status D_8012B400;
extern u8 D_8012762C;

// Whether gameState_save writes the file: one is loaded and D_8012762C is 0xF to 0x1B, but not 0x11.
// func_800D3770
s32 __gameState_shouldSave(void) {
    s32 var_a0;
    s32 var_v0;
    s32 var_v1;
    s32 new_var;

    new_var = 0;
    var_a0 = D_8012762C < 0xF;

    do {} while (0);
    
    var_v1 = var_a0 ^ 1;
    if (var_v1 != new_var) {
        var_v1 = D_8012762C < 0x1C;
    }
    
    var_a0 = var_v1;
    if (D_8012762C == 0x11) {
        var_a0 = new_var;
    }
    
    var_v0 = (D_8012B3F0.file + 1) != new_var;
    if (var_v0 != new_var) {
        new_var = var_a0 != new_var;
        return var_v0 = new_var;
    }
#ifdef AVOID_UB
    return var_v0;
#endif
}

void func_800D37C0(s32 arg0) {
    D_8012B3F0.unk0 = arg0;
    D_8012B3F0.file = arg0;
}

void func_800D37D4(void) {
    D_8012B3F0.file = -1;
    D_8012B3F0.unk0 = D_8012B3F0.file;
}

// func_800D37F0
s8 gameState_getFile(void) {
    return D_8012B3F0.file;
}

// At a game start.
// func_800D37FC
void gameState_load(void) {
    if (D_8012B3F0.putAsideState == 3) {
        _glgamedata_entrypoint_2(handle_getPointer(D_8012B3F0.putAsideHandle));
        handle_free(D_8012B3F0.putAsideHandle);
        D_8012B3F0.file = D_8012B3F0.unk8;
        D_8012B3F0.unk3 = D_8012B3F0.unkB;
        D_8012B3F0.unk2 = D_8012B3F0.unkA;
        D_8012B3F0.putAsideState = 0;
        D_8012B3F0.unk8 = -1;
        D_8012B3F0.putAsideHandle = 0;
    }
    if (D_8012B3F0.unk0 != -1) {
        _glsavegame_entrypoint_8(D_8012B3F0.unk0);
        D_8012B3F0.unk0 = -1;
    }
    func_800D3C70();
}

// func_800D389C
void gameState_save(void) {

    if (__gameState_shouldSave() != 0) {
        _glsavegame_entrypoint_7(D_8012B3F0.file);
    }
    if (D_8012B3F0.putAsideState == 1) {
        D_8012B3F0.putAsideHandle = handle_alloc(0, 0x1C0);
        _glgamedata_entrypoint_1(handle_getPointer(D_8012B3F0.putAsideHandle));
        D_8012B3F0.unk8 = D_8012B3F0.file;
        D_8012B3F0.unkB = D_8012B3F0.unk3;
        D_8012B3F0.unkA = D_8012B3F0.unk2;
        D_8012B3F0.file = -1;
        D_8012B3F0.putAsideState = 2U;
    }
}

// func_800D3934
s32 game_isBottlesRevenge(void) {
    return D_8012B3F0.unk2 == 1;
}

// func_800D3948
s32 game_isMultiplayer(void) {
    return D_8012B3F0.unk2 == 3;
}

// func_800D395C
s32 game_isReplayMinigame(void) {
    return D_8012B3F0.unk2 == 2;
}

void func_800D3970(void) {
    func_800D37D4();
    func_800D3A14(1);
    func_800D3CF8(0);
    func_800D3D10(1);
}

void func_800D39A8(void) {
    D_8012B3FC = vector_new_handle(sizeof(unkStruct800D3BC8), 1);
}


void func_800D39D0(s32 arg0) {
    D_8012B3F0.unk2 = arg0;
}

void func_800D39DC(s32 arg0) {
    if (arg0 >= 0) {
        func_800D3B6C(1, &func_800D39D0, arg0, 0, 0);
    }
}


void func_800D3A14(s32 arg0) {
    D_8012B3F0.unk3 = arg0;
}

void func_800D3A20(s32 arg0) {
    func_800D3B6C(1, &flag_setValueTrue, arg0, 0, 0);
}

void func_800D3A54(s32 arg0, s32 arg1) {
    func_800D3B6C(2, &ability_setValue, arg0, arg1, 0);
}

void func_800D3A88(void) {
    func_800D3B6C(0, &func_800C7010, 0, 0, 0);
}

void func_800D3ABC(s32 arg0, s32 arg1) {
    func_800D3B6C(3, &func_800D1864, arg0, arg1, 0);
}

void func_800D3AF0(s32 arg0) {
    func_800D3B6C(3, &func_800D1864, arg0, 0x3E8, 0);
}

void func_800D3B24(void) {
    func_800D3B6C(1, &rand_setSeed, osGetCount(), 0, 0);
}

u8 func_800D3B60(void) {
    return D_8012B3F0.unk3;
}

void func_800D3B6C(s32 arg0, void (*arg1)(), s32 arg2, s32 arg3, s32 arg4) {
    unkStruct800D3BC8* temp_v0;

    temp_v0 = vector_push_back_handle(D_8012B3FC);
    temp_v0->unk0 = arg0;
    temp_v0->unk4 = arg1;
    temp_v0->unk8 = arg2;
    temp_v0->unkC = arg3;
    temp_v0->unk10 = arg4;
}

void func_800D3BC8(unkStruct800D3BC8* arg0) {
    switch (arg0->unk0) {
        case 0:
            arg0->unk4();
            return;
        case 1:
            arg0->unk4(arg0->unk8);
            return;
        case 2:
            arg0->unk4(arg0->unk8, arg0->unkC);
            return;
        case 3:
            arg0->unk4(arg0->unk8, arg0->unkC, arg0->unk10);
            return;
    }
}

void func_800D3C70(void) {
    Vector *temp_v0;
    unkStruct800D3BC8 *temp_v0_2;
    unkStruct800D3BC8 *var_s0;

    if (D_8012B3FC != 0) {
        temp_v0 = vector_get_handle_pointer(D_8012B3FC);
        var_s0 = vector_begin(temp_v0);
        temp_v0_2 = vector_end(temp_v0);
        for (; var_s0 < temp_v0_2; var_s0++) {
            func_800D3BC8(var_s0);
        }
        vector_free_handle(D_8012B3FC);
        D_8012B3FC = 0;
    }
}

void func_800D3CF8(s32 arg0) {
    D_8012B3F0.unk4 = arg0;
}


u8 func_800D3D04(void) {
    return D_8012B3F0.unk4;
}

void func_800D3D10(s32 arg0) {
    D_8012B3F0.unk5 = arg0;
}

u8 func_800D3D1C(void) {
    return D_8012B3F0.unk5;
}

// The put-aside happens at the next save.
// func_800D3D28
s32 gameState_requestPutAside(void) {
    if (D_8012B3F0.putAsideState != 0) {
        return 0;
    }
    D_8012B3F0.putAsideState = 1U;
    return 1;
}


// Asks for the put-aside state back at the next load, or cancels a put-aside not yet made.
// func_800D3D58
s32 gameState_requestBringBack(void) {
    switch (D_8012B3F0.putAsideState) {
    case 1:
        D_8012B3F0.putAsideState = 0U;
        return 1;
    case 2:
        D_8012B3F0.putAsideState = 3U;
        return 1;
    default:
        return 0;
    }
}

s32 func_800D3DA4(s32 arg0) {
    return character_getControllerIndex(arg0);
}
