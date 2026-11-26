#ifndef __DB_ID_H__
#define __DB_ID_H__

#include "common.h"

typedef struct {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 count;
    /* 0x04 */ s16 values[1];
} DbIdEntry;

typedef struct DbId {
    /* 0x00 */ s16 count;
    /* 0x02 */ DbIdEntry entries[1];
} DbId;

s32 _dbid_entrypoint_0(DbId*, s32);
s32 _dbid_entrypoint_1(DbId*);
DbIdEntry* _dbid_entrypoint_2(DbId*, s32);
s32 _dbid_entrypoint_3(DbId*, s32, u16*);

#endif
