#ifndef __GL_CUT_DLL_H__
#define __GL_CUT_DLL_H__

#include "common.h"

#include "core2/flags_bitfield.h"
#include "core2/map/gsworld.h"
#include "core2/1EB2B30.h"
#include "core2/gameloop.h"
#include "core2/theme.h"
#include "core2/actoranim.h"
#include "core2/map/cutscene_triggers.h"

#include "ba/activeplayer.h"
#include "core2/timescore.h"

typedef struct
{
    s16 map;
    s16 returnMap;
    s16 cutscene;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 transition;
} CutsceneInformation;


void _glcutDll_entrypoint_0(void);
u8 _glcutDll_entrypoint_1(void);
void _glcutDll_entrypoint_2(void);
void _glcutDll_entrypoint_3(void);
void _glcutDll_entrypoint_4(void);
void _glcutDll_entrypoint_5(void);
void _glcutDll_entrypoint_6(u32, u32);
void _glcutDll_entrypoint_7(u32 arg0);
s16 _glcutDll_entrypoint_9(void);
void _glcutDll_entrypoint_10(u32 arg0);
void _glcutDll_entrypoint_11(u32 arg0);
void _glcutDll_entrypoint_12(s32);
void _glcutDll_entrypoint_14(u32);
void _glcutDll_entrypoint_15(u32);
void _glcutDll_entrypoint_16(void);
void _glcutDll_entrypoint_17(void);
s16 _glcutDll_entrypoint_18(void);
u32 _glcutDll_entrypoint_19(s32);
s32 _glcutDll_entrypoint_20(void);
void _glcutDll_entrypoint_21(void);
void glcutDll_entrypoint_22(u32 arg0);
void _glcutDll_entrypoint_22(u32 arg0);
s32 _glcutDll_entrypoint_23(void);
void _glcutDll_entrypoint_24(u32, u32, u32);
void func_80800018_glcutDll(u32);

#endif
