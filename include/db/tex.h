#ifndef __DB_TEX_H__
#define __DB_TEX_H__

#include "common.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
} DbTexEntry;

typedef struct DbTexList {
    /* 0x00 */ s32 dataSize;
    /* 0x04 */ s16 count;
    /* 0x06 */ s16 flags;
    /* 0x08 */ DbTexEntry entries[1];
} DbTexList;

#include "memory.h"
#include "core1/heap.h"
#include "core2/assetcache.h"
#include "core2/inflate.h"

DbTexList* _dbtex_entrypoint_0(DbTexList*);
void _dbtex_entrypoint_1(DbTexList*);

#endif
