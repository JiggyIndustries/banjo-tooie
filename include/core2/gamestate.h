#ifndef __CORE2_GAMESTATE_H__
#define __CORE2_GAMESTATE_H__

#include "common.h"
#include "core2/collectable.h"

#include "vector.h"
#include "core2/abilityprogress.h"
#include "core2/character.h"
#include "core2/inventory.h"
#include "gl/savegame.h"

// Unused; GameStateCommand's layout with an s32 in place of the function.
typedef struct {
    u8 unk0;
    u8 pad1[3];
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} unkStruct800D3B6C;

typedef struct {
    u8 argc;
    u8 pad1[3];
    void (*fn)();
    s32 args[3];
} GameStateCommand;

typedef struct {
    s8  unk0; // the file to load at the next game start, or -1
    s8  file; // the loaded file, or -1
    u8  gameType; // 0 story, 1 Bottles' Revenge, 2 replay minigame, 3 multiplayer
    u8  transformation;
    s8  replayId;
    s8  unk5;
    s16 putAsideHandle;
    s8  putAsideFile;
    u8  putAsideState; // 0 none, 1 asked for, 2 put aside, 3 to bring back
    u8  putAsideGameType;
    u8  putAsideTransformation;
} GameStateData;

void gameState_clearFile(void);
void gameState_load(void);
void gameState_save(void);
s32 game_isBottlesRevenge(void);
s32 game_isMultiplayer(void);
s32 game_isReplayMinigame(void);
void gameState_reset(void);
void gameState_newSetupCommands(void);
void gameState_setGameType(s32);
void gameState_queueGameType(s32);
void gameState_setTransformation(s32);
void gameState_queueSetFlag(s32);
void gameState_queueSetAbility(s32, s32);
void gameState_queueGiveAllAbilities(void);
void gameState_queueSetItemToMax(s32);
void gameState_queueRandomSeed(void);
u8 gameState_getTransformation(void);
void gameState_queueCommand(s32, void (*)(), s32, s32, s32);
void __gameState_runCommand(GameStateCommand*);
void gameState_runSetupCommands(void);
void gameState_setReplayId(s32);
u8 gameState_getReplayId(void);
void func_800D3D10(s32);
u8 func_800D3D1C(void);
s32 gameState_requestPutAside(void);
s32 gameState_requestBringBack(void);
s32 func_800D3DA4(s32);
void ability_giveAll(void);
void gameState_selectFile(s32);

#endif // __CORE2_GAMESTATE_H__
