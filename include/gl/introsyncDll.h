#ifndef __GL_INTROSYNCDLL_H__
#define __GL_INTROSYNCDLL_H__

#include "common.h"
#include "core2/vtx/gclights.h"
#include "core2/time.h"
#include "gc/sectionDll.h"

typedef struct {
    /* 0x00 */ u32 startCount;
    /* 0x04 */ s32 cue;
    /* 0x08 */ f32 time;
    /* 0x0C */ f32 speed;
    /* 0x10 */ u8 active;
} IntroSyncState;

typedef struct {
    /* 0x00 */ s32 map;
    /* 0x04 */ f32 value;
} IntroSyncEntry;

void _glintrosyncDll_entrypoint_0(s32);
void _glintrosyncDll_entrypoint_1(void);
void _glintrosyncDll_entrypoint_2(f32);
void _glintrosyncDll_entrypoint_4(f32);
f32 _glintrosyncDll_entrypoint_5(void);
void _glintrosyncDll_entrypoint_6(s32);

#endif
