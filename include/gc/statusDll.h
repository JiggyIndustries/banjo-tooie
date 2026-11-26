#ifndef __GC_STATUS_DLL__
#define __GC_STATUS_DLL__


#include <ultra64.h>
#include "common.h"

// The multiplayer setup.
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4;    // Player count.
    /* 0x05 */ u8 unk5[4]; // Character of each player.
    /* 0x09 */ u8 unk9;    // Game type.
    /* 0x0A */ u8 unkA[4]; // Team of each player.
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
} Status;

void _gcstatusDll_entrypoint_0(void);
void _gcstatusDll_entrypoint_1(s32);
void _gcstatusDll_entrypoint_2(s32);
void _gcstatusDll_entrypoint_3(s32, s32);
void _gcstatusDll_entrypoint_4(s32);
void _gcstatusDll_entrypoint_5(s32);
void _gcstatusDll_entrypoint_7(int);
void _gcstatusDll_entrypoint_8(s32);
void _gcstatusDll_entrypoint_9(unsigned int);
// gcstatusDll_entrypoint_4
// gcstatusDll_entrypoint_5
// gcstatusDll_entrypoint_6
// gcstatusDll_entrypoint_7
// gcstatusDll_entrypoint_8
// gcstatusDll_entrypoint_9
s32 _gcstatusDll_entrypoint_10(void);
s32 _gcstatusDll_entrypoint_11(void);
// gcstatusDll_entrypoint_12
s32 _gcstatusDll_entrypoint_13(s32);
s32 _gcstatusDll_entrypoint_14(void);
int _gcstatusDll_entrypoint_15(void);
int _gcstatusDll_entrypoint_16(s32);
int _gcstatusDll_entrypoint_17(void);
int _gcstatusDll_entrypoint_18(void);
unsigned int _gcstatusDll_entrypoint_19(void);
int _gcstatusDll_entrypoint_20(void);
// gcstatusDll_entrypoint_13
// gcstatusDll_entrypoint_14
// gcstatusDll_entrypoint_15
// gcstatusDll_entrypoint_16
// gcstatusDll_entrypoint_17
// gcstatusDll_entrypoint_18
// gcstatusDll_entrypoint_19
// gcstatusDll_entrypoint_20

#endif // __GC_STATUS_DLL__
