#ifndef __VP_MODULE_H__
#define __VP_MODULE_H__

#include "common.h"
#include "memory.h"
#include "core1/heap.h"
#include "core2/1EBCFC0.h"
#include "db/vpl.h"

typedef struct {
    /* 0x00 */ void* (*init)(DbVpl*, DbVplEntry*);
    /* 0x04 */ void (*update)(void*, DbVpl*);
    /* 0x08 */ void (*free)(void*);
    /* 0x0C */ void (*apply)(void*, s32, Vtx*, s32);
    /* 0x10 */ void (*bake)(Vtx*, s32);
} VpModuleType;

typedef struct {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 active;
    /* 0x02 */ s16 index;
    /* 0x04 */ void* data;
} VpModuleEntry;

typedef struct {
    /* 0x00 */ s32 vtxOffset;
    /* 0x04 */ s32 bufOffset;
    /* 0x08 */ VpModuleEntry entries[1];
} VpModule;

VpModule *_vpmodule_entrypoint_0(DbVpl *, void *, s32[3]);
void _vpmodule_entrypoint_1(VpModule *, DbVpl *);
void _vpmodule_entrypoint_2(VpModule*, DbVpl*);
void _vpmodule_entrypoint_3(VpModule*, DbVpl*, void*);
s32 _vpmodule_entrypoint_4(VpModule*, DbVpl*, s32, s32);

#endif
