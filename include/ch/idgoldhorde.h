#ifndef __CH_IDGOLDHORDE_H__
#define __CH_IDGOLDHORDE_H__

#include "common.h"
#include "core2/1E97EF0.h"
#include "core2/rand.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDFED0.h"
#include "fx/sparkle.h"
#include "gl/id.h"
#include "gl/idmake.h"

typedef struct {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 count;
    /* 0x04 */ s16 current;
    /* 0x06 */ s16 target;
    /* 0x08 */ f32 chance;
} GoldHordeMem;

void chidgoldhorde_entrypoint_1(s16 arg0[3], s32 arg1, Unk80132ED0* arg2, s8 arg3[3]);
void _chidgoldhorde_entrypoint_1(s16 arg0[3], s32 arg1, Unk80132ED0* arg2, s8 arg3[3]);

#endif
