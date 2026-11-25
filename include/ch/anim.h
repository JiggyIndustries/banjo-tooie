#ifndef __CH_ANIM_H__
#define __CH_ANIM_H__

#include "common.h"
#include "core2/rand.h"
#include "core2/1EB5E70.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDDA60.h"
#include "core2/1EDFED0.h"
#include "an/seq.h"
#include "in/antab.h"

typedef struct {
    /* 0x00 */ s16 seq;
    /* 0x04 */ s32 unk4[0x3C];
    /* 0xF4 */ s32 unkF4;
    /* 0xF8 */ s32 unkF8;
} AnimData;

void _chanim_entrypoint_0(s32, s32);
void _chanim_entrypoint_1(Unk80132ED0 *, s32, s32);
void _chanim_entrypoint_2(s32, s32, s32);
void _chanim_entrypoint_7(Actor *, s32);
void _chanim_entrypoint_8(Actor *);
void _chanim_entrypoint_9(Actor *);

#endif
