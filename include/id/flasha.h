#ifndef __ID_FLASHA_H__
#define __ID_FLASHA_H__

#include "common.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1ECA640.h"
#include "gl/id.h"

typedef struct IdFlasha {
    /* 0x00 */ s16 alpha;
    /* 0x02 */ s16 peak;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 maxCount;
    /* 0x0C */ s32 state;
    /* 0x10 */ f32 timer;
    /* 0x14 */ f32 duration;
} IdFlasha;

void _idflasha_entrypoint_0(s32, Vtx*, Vtx*, s32, IdFlasha*);
s32 _idflasha_entrypoint_1(IdFlasha*);
void _idflasha_entrypoint_2(void *);
void _idflasha_entrypoint_3(IdFlasha *, s32, GlIdMake *, s32);
void _idflasha_entrypoint_4(IdFlasha *, GlIdMake *, s32);

#endif
