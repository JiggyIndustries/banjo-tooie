#ifndef __GS_PROPLOOKUP_H__
#define __GS_PROPLOOKUP_H__

#include "common.h"

typedef struct {
    /* 0x00 */ u16 id : 12;
    /* 0x00 */ u16 unk0_0 : 4;
} PropLookupKey;

s16 _gsproplookup_entrypoint_0(PropLookupKey *);
s32 _gsproplookup_entrypoint_1(PropLookupKey *);

#endif
