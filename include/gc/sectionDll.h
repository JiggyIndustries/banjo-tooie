#ifndef __GC_SECTION_DLL_H__
#define __GC_SECTION_DLL_H__

#include "common.h"
#include "levels.h"
#include "core2/1ECE0B0.h"
#include "core2/1E7AB30.h"

#include "gl/globalsettings.h"
#include "core1/1E2F380.h"
#include "core1/1E31B40.h"
#include "core2/1E99980.h"
#include "core2/1EAD060.h"

#include "gc/statusDll.h"
#include "gc/level.h"

typedef struct {
    /* 0x0 */ s16 map;
    /* 0x2 */ s16 flags;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 pad5;
} SectionDllEntry;

s32 gcsectionDll_entrypoint_2(s32);
s32 gcsectionDll_entrypoint_3(s32, s32);

void _gcsectionDll_entrypoint_0(s32, s32);
void _gcsectionDll_entrypoint_1(s32);
s32 _gcsectionDll_entrypoint_2(s32);
s32 _gcsectionDll_entrypoint_3(s32, s32);
s32 _gcsectionDll_entrypoint_4(s32);

#endif
