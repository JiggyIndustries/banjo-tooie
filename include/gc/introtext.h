#ifndef __GC_INTROTEXT_H__
#define __GC_INTROTEXT_H__

#include "common.h"
#include "core2/flags_bitfield.h"
#include "core2/map/gsworld.h"

typedef struct {
    /* 0x0 */ u32 map : 10;
    /* 0x0 */ u32 unk0_6 : 16;
    /* 0x0 */ u32 unk0_0 : 6;
} IntroTextEntry;

void _gcintrotext_entrypoint_0(void);
s32 _gcintrotext_entrypoint_1(void);
s32 _gcintrotext_entrypoint_2(s32, s32*, s32*);

#endif
