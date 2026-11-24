#ifndef __CH_LINKPIPEFAN_H__
#define __CH_LINKPIPEFAN_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/rand.h"
#include "core2/1EB5E70.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "ch/skeletonexplode.h"
#include "gl/id.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 prevYaw;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 timer;
} LinkPipeFanData;

void chlinkpipefan_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);
void _chlinkpipefan_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);

#endif
