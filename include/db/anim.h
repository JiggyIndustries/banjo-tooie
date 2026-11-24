#ifndef __DB_ANIM_H__
#define __DB_ANIM_H__

#include "common.h"
#include "core2/1E875C0.h"
#include "core2/1E8A670.h"
#include "core2/1ED9D70.h"
#include "core2/1EEF790.h"

typedef struct {
    /* 0x00 */ s16 hasNormals;
    /* 0x02 */ s16 count;
    /* 0x04 */ s16 data[1];
} DbAnim;

void _dbanim_entrypoint_0(DbAnim*, void*, void*);
void _dbanim_entrypoint_1(DbAnim*, void*, void*, s8 (*)[4]);

#endif
