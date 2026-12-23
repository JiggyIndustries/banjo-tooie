#ifndef __SU_JIGGY_H__
#define __SU_JIGGY_H__

#include "common.h"
#include "core2/collectable.h"
#include "core2/flags_bitfield.h"
#include "core2/minigamerecords.h"
#include "core2/demo.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "gl/cutDll.h"
#include "gl/reflight.h"

typedef struct
{
    u8 WorldCost;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 pictureMap; // ROM_HIDDEN
    u8 pictureExit;
    u8 timeLimit; // seconds
    u8 unkA;
    u8 unkB;
    s32 openingCutsceneMap; // ROM_HIDDEN
    u8 unk10; // the opening cutscene? 0x7A + the challenge; sujiggy_entrypoint_15 computes it instead
    u8 placedPieces; // of the 20, in place at the start
    u8 turnedPieces; // pieces turned at the start
    u8 unk13;
    u16 unk14;
    u16 unk16;

}JiggyData;

s32 _sujiggy_entrypoint_0(void);

//Get the required amount of jiggies for the given world
s32 _world_getJiggyRequirement(s32);
u8 _sujiggy_entrypoint_6(s32);
u8 _sujiggy_entrypoint_7(s32);
s32 sujiggy_entrypoint_4(s32);
s32 sujiggy_entrypoint_5(s32);
void _sujiggy_entrypoint_8(void);
void _sujiggy_entrypoint_9(void);
void _sujiggy_entrypoint_10(void);
void _sujiggy_entrypoint_11(s32);
s32 _sujiggy_entrypoint_13(void);
s32 _sujiggy_entrypoint_14(void);
void _sujiggy_entrypoint_15(s32, s32);
s32 _sujiggy_entrypoint_16(void);
s32 _sujiggy_entrypoint_17(void);
s32 _sujiggy_entrypoint_18(void);
s32 _sujiggy_entrypoint_19(void);
s32 sujiggy_entrypoint_19(void);

//Check if the world's opening is due
s32 _sujiggy_entrypoint_20(u32);
s32 sujiggy_entrypoint_21(void);
s32 _sujiggy_entrypoint_21(void);
u8 _sujiggy_entrypoint_22(s32);
u16 _sujiggy_entrypoint_23(s32);
s32 _sujiggy_entrypoint_25(s32);
s32 sujiggy_entrypoint_24(void);

#endif
