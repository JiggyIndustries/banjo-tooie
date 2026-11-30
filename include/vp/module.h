#ifndef __VP_MODULE_H__
#define __VP_MODULE_H__

#include "common.h"
#include "memory.h"
#include "core1/heap.h"
#include "core2/viewport.h"

struct DbVplEntry;
struct DbVpl;
struct VertexList;

// The void * the callbacks take is what the module's init returned.
typedef void *(*VpInitFunc)(DbVpl *, DbVplEntry *);
typedef void (*VpUpdateFunc)(void *, struct DbVpl *);
typedef void (*VpApplyFunc)(void *, s32, Vtx *, s32);

typedef struct {
    /* 0x00 */ void* (*init)(struct DbVpl*, struct DbVplEntry*);
    /* 0x04 */ VpUpdateFunc update;
    /* 0x08 */ void (*free)(void*);
    /* 0x0C */ VpApplyFunc apply;
    /* 0x10 */ void (*bake)(Vtx*, s32);
} VpModuleType;

typedef struct {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 active;
    /* 0x02 */ s16 index;
    /* 0x04 */ void* data;
} VpModuleEntry;

typedef struct VpModule {
    /* 0x00 */ s32 vtxOffset;
    /* 0x04 */ s32 bufOffset;
    /* 0x08 */ VpModuleEntry entries[1];
} VpModule;

VpModule *_vpmodule_entrypoint_0(struct DbVpl *, struct VertexList *, s32[3]);
void _vpmodule_entrypoint_1(VpModule *, struct DbVpl *);
void _vpmodule_entrypoint_2(VpModule*, struct DbVpl*);
void _vpmodule_entrypoint_3(VpModule*, struct DbVpl*, struct VertexList *);
s32 _vpmodule_entrypoint_4(VpModule*, struct DbVpl*, s32, s32);

#endif
