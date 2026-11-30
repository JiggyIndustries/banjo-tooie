#include "common.h"
#include "core2/gamestate.h"
#include "gc/statusDll.h"

// D_8012B3F0
GameStateData sGameStateData;
// D_8012B3FC
s16 sSetupCommands;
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
    var_a0 = D_8012762C < LEVEL_F_GLITTER_GULCH_MINE;

    do {} while (0);
    
    var_v1 = var_a0 ^ 1;
    if (var_v1 != new_var) {
        var_v1 = D_8012762C <= LEVEL_1B_MULTIPLAYER;
    }
    
    var_a0 = var_v1;
    if (D_8012762C == LEVEL_11_UNKNOWN) {
        var_a0 = new_var;
    }
    
    var_v0 = (sGameStateData.file + 1) != new_var;
    if (var_v0 != new_var) {
        new_var = var_a0 != new_var;
        return var_v0 = new_var;
    }
#ifdef AVOID_UB
    return var_v0;
#endif
}

// func_800D37C0
void gameState_selectFile(s32 arg0) {
    sGameStateData.unk0 = arg0;
    sGameStateData.file = arg0;
}

// func_800D37D4
void gameState_clearFile(void) {
    sGameStateData.file = -1;
    sGameStateData.unk0 = sGameStateData.file;
}

// func_800D37F0
s8 gameState_getFile(void) {
    return sGameStateData.file;
}

// At a game start.
// func_800D37FC
void gameState_load(void) {
    if (sGameStateData.putAsideState == 3) {
        _glgamedata_entrypoint_2(handle_getPointer(sGameStateData.putAsideHandle));
        handle_free(sGameStateData.putAsideHandle);
        sGameStateData.file = sGameStateData.putAsideFile;
        sGameStateData.transformation = sGameStateData.putAsideTransformation;
        sGameStateData.gameType = sGameStateData.putAsideGameType;
        sGameStateData.putAsideState = 0;
        sGameStateData.putAsideFile = -1;
        sGameStateData.putAsideHandle = 0;
    }
    if (sGameStateData.unk0 != -1) {
        _glsavegame_entrypoint_8(sGameStateData.unk0);
        sGameStateData.unk0 = -1;
    }
    gameState_runSetupCommands();
}

// func_800D389C
void gameState_save(void) {

    if (__gameState_shouldSave() != 0) {
        _glsavegame_entrypoint_7(sGameStateData.file);
    }
    if (sGameStateData.putAsideState == 1) {
        sGameStateData.putAsideHandle = handle_alloc(0, 0x1C0);
        _glgamedata_entrypoint_1(handle_getPointer(sGameStateData.putAsideHandle));
        sGameStateData.putAsideFile = sGameStateData.file;
        sGameStateData.putAsideTransformation = sGameStateData.transformation;
        sGameStateData.putAsideGameType = sGameStateData.gameType;
        sGameStateData.file = -1;
        sGameStateData.putAsideState = 2U;
    }
}

// func_800D3934
s32 game_isBottlesRevenge(void) {
    return sGameStateData.gameType == 1;
}

// func_800D3948
s32 game_isMultiplayer(void) {
    return sGameStateData.gameType == 3;
}

// func_800D395C
s32 game_isReplayMinigame(void) {
    return sGameStateData.gameType == 2;
}

// func_800D3970
void gameState_reset(void) {
    gameState_clearFile();
    gameState_setTransformation(1);
    gameState_setReplayId(0);
    func_800D3D10(1);
}

// func_800D39A8
void gameState_newSetupCommands(void) {
    sSetupCommands = vector_new_handle(sizeof(GameStateCommand), 1);
}


// func_800D39D0
void gameState_setGameType(s32 arg0) {
    sGameStateData.gameType = arg0;
}

// func_800D39DC
void gameState_queueGameType(s32 arg0) {
    if (arg0 >= 0) {
        gameState_queueCommand(1, &gameState_setGameType, arg0, 0, 0);
    }
}


// func_800D3A14
void gameState_setTransformation(s32 arg0) {
    sGameStateData.transformation = arg0;
}

// func_800D3A20
void gameState_queueSetFlag(s32 arg0) {
    gameState_queueCommand(1, &flag_setValueTrue, arg0, 0, 0);
}

// func_800D3A54
void gameState_queueSetAbility(s32 arg0, s32 arg1) {
    gameState_queueCommand(2, &ability_setValue, arg0, arg1, 0);
}

// func_800D3A88
void gameState_queueGiveAllAbilities(void) {
    gameState_queueCommand(0, &ability_giveAll, 0, 0, 0);
}

// func_800D3ABC
void gameState_queueSetItem(s32 arg0, s32 arg1) {
    gameState_queueCommand(3, &inventory_setValueWithHud, arg0, arg1, 0);
}

// func_800D3AF0
void gameState_queueSetItemToMax(s32 arg0) {
    gameState_queueCommand(3, &inventory_setValueWithHud, arg0, 0x3E8, 0);
}

// func_800D3B24
void gameState_queueRandomSeed(void) {
    gameState_queueCommand(1, &rand_setSeed, osGetCount(), 0, 0);
}

// func_800D3B60
u8 gameState_getTransformation(void) {
    return sGameStateData.transformation;
}

// func_800D3B6C
void gameState_queueCommand(s32 arg0, void (*arg1)(), s32 arg2, s32 arg3, s32 arg4) {
    GameStateCommand* temp_v0;

    temp_v0 = vector_push_back_handle(sSetupCommands);
    temp_v0->argc = arg0;
    temp_v0->fn = arg1;
    temp_v0->args[0] = arg2;
    temp_v0->args[1] = arg3;
    temp_v0->args[2] = arg4;
}

// func_800D3BC8
void __gameState_runCommand(GameStateCommand* arg0) {
    switch (arg0->argc) {
        case 0:
            arg0->fn();
            return;
        case 1:
            arg0->fn(arg0->args[0]);
            return;
        case 2:
            arg0->fn(arg0->args[0], arg0->args[1]);
            return;
        case 3:
            arg0->fn(arg0->args[0], arg0->args[1], arg0->args[2]);
            return;
    }
}

// func_800D3C70
void gameState_runSetupCommands(void) {
    Vector *temp_v0;
    GameStateCommand *temp_v0_2;
    GameStateCommand *var_s0;

    if (sSetupCommands != 0) {
        temp_v0 = vector_get_handle_pointer(sSetupCommands);
        var_s0 = vector_begin(temp_v0);
        temp_v0_2 = vector_end(temp_v0);
        for (; var_s0 < temp_v0_2; var_s0++) {
            __gameState_runCommand(var_s0);
        }
        vector_free_handle(sSetupCommands);
        sSetupCommands = 0;
    }
}

// func_800D3CF8
void gameState_setReplayId(s32 arg0) {
    sGameStateData.replayId = arg0;
}


// func_800D3D04
u8 gameState_getReplayId(void) {
    return sGameStateData.replayId;
}

void func_800D3D10(s32 arg0) {
    sGameStateData.unk5 = arg0;
}

u8 func_800D3D1C(void) {
    return sGameStateData.unk5;
}

// The put-aside happens at the next save.
// func_800D3D28
s32 gameState_requestPutAside(void) {
    if (sGameStateData.putAsideState != 0) {
        return 0;
    }
    sGameStateData.putAsideState = 1U;
    return 1;
}


// Asks for the put-aside state back at the next load, or cancels a put-aside not yet made.
// func_800D3D58
s32 gameState_requestBringBack(void) {
    switch (sGameStateData.putAsideState) {
    case 1:
        sGameStateData.putAsideState = 0U;
        return 1;
    case 2:
        sGameStateData.putAsideState = 3U;
        return 1;
    default:
        return 0;
    }
}

s32 func_800D3DA4(s32 arg0) {
    return character_getControllerIndex(arg0);
}
