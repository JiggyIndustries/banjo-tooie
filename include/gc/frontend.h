#ifndef __GC_FRONTEND_H__
#define __GC_FRONTEND_H__

#include "common.h"
#include "core2/gameloop.h"
#include "core2/1E837B0.h"
#include "core2/gamestate.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/map/gsworld.h"

typedef struct {
    /* 0x0 */ u16 type;
    /* 0x2 */ s16 arg;
} FrontendCmd;

typedef struct {
    /* 0x0 */ s32 count;
    /* 0x4 */ FrontendCmd* cmds;
} FrontendScript;

typedef struct {
    /* 0x0 */ s16 map;
    /* 0x2 */ s16 exit;
    /* 0x4 */ FrontendScript script;
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 unkD;
} FrontendEntry;

typedef struct {
    /* 0x0 */ u8 firstId;
    /* 0x1 */ u8 count;
    /* 0x2 */ s16 flag;
    /* 0x4 */ FrontendEntry* entries;
    /* 0x8 */ s16* unk8;
} FrontendGroup;

typedef struct {
    /* 0x0 */ s16 id;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 map;
    /* 0x6 */ s16 exit;
} FrontendOverride;

void _gcfrontend_entrypoint_0(void);
s32 _gcfrontend_entrypoint_1(s32);
int _gcfrontend_entrypoint_2(void);
s32 _gcfrontend_entrypoint_3(s32);
s32 _gcfrontend_entrypoint_4(s32);
s32 _gcfrontend_entrypoint_5(s32);
s32 _gcfrontend_entrypoint_6(s32);
void _gcfrontend_entrypoint_7(s32, s32);
s32 gcfrontend_entrypoint_4(s32);
s32 gcfrontend_entrypoint_5(s32);
void _gcfrontend_entrypoint_9(s32);
void gcfrontend_entrypoint_9(s32);
void _gcfrontend_entrypoint_10(void);
void _gcfrontend_entrypoint_11(void);
void _gcfrontend_entrypoint_12(void);
void _gcfrontend_entrypoint_13(void);
s32 _gcfrontend_entrypoint_14(s32);

#endif
