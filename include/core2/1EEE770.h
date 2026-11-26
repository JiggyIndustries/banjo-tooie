#ifndef __CORE2_1EEE770_H__
#define __CORE2_1EEE770_H__

#include "common.h"
#include "memory.h"
#include "core1/1E2B200.h"
#include "core1/heap.h"
#include "core2/1E82660.h"
#include "core2/1E93280.h"
#include "core2/1E97EF0.h"
#include "core2/1E9E480.h"
#include "core2/1EA3AA0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1EE92B0.h"
#include "core2/1EE9AB0.h"

typedef struct Unk80115118 {
    /* 0x00 */ Unk8010FB34 *unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x10 */ f32 unk10;
} Unk80115118;

void func_80114FA4(GraphicsBuffers *, Unk80115118*);
s32 func_801150F0(Unk80115118*);
void func_801150F8(Unk80115118 *);
Unk80115118* func_80115118(Unk8010FB34 *);
void func_801151C4(Unk80115118*);
Unk80115118* func_80115324(Unk80115118*, Unk8010FB34 *);

#endif
