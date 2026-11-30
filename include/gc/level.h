#ifndef __GC_LEVEL_H__
#define __GC_LEVEL_H__

#include "common.h"
#include "core2/bs/storedState.h"
#include "core2/health.h"
#include "core2/hudtimer.h"
#include "core2/map/cutscene_triggers.h"
#include "core2/gameloop.h"
#include "core2/flags_bitfield.h"

#include "gc/sectionDll.h"
#include "co/sectionstor.h"

typedef struct {
    /* 0x0 */ s16 level;
    /* 0x2 */ u16 flag;
    /* 0x4 */ s16 map;
    /* 0x6 */ s8 exit[2];
} LevelEntry;

void _gclevel_entrypoint_0(s32, s32);
void gclevel_entrypoint_1(void);
void _gclevel_entrypoint_1(void);
s32 gclevel_entrypoint_2(s32);
s32 _gclevel_entrypoint_2(s32);

u32 gclevel_entrypoint_3(u32 a0);
u32 _gclevel_entrypoint_3(u32 a0);
s32 gclevel_entrypoint_4(s32);
s32 _gclevel_entrypoint_4(s32);
#endif
