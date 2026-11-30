#ifndef __CORE2_GC_TRANSITION_H__
#define __CORE2_GC_TRANSITION_H__

#include "common.h"
#include "memory.h"
#include "gc/transitionDll.h"
#include "core2/ml.h"
#include "core2/mlmtxf.h"
#include "core2/sfx/source.h"
#include "core2/anctrl.h"
#include "core2/1E7EAB0.h"
#include "ba/activeplayer.h"
#include "ba/playerstate.h"
#include "su/baddiedialog.h"

#include "vector.h"
#include "gc/lightsDll.h"
#include "core2/1E7EDB0.h"
#include "core2/gc/timedfuncqueue.h"

typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 next_kind;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ f32 duration;
    /* 0x08 */ s32 asset_id;
    /* 0x0C */ s32 anim_id;
    /* 0x10 */ f32 scale;
} TransitionInfo;

typedef struct Transition {
    /* 0x00 */ s32 unk0; // viewport
    /* 0x04 */ s32 frames;
    /* 0x08 */ TransitionInfo info;
    /* 0x1C */ u8 kind;
    /* 0x1D */ u8 use_intro_clock;
    /* 0x1E */ u8 pad1E[2];
    /* 0x20 */ s32 asset_id;
    /* 0x24 */ f32 rotation;
    /* 0x28 */ f32 time;
    /* 0x2C */ AnimCtrl *anctrl;
    /* 0x30 */ u32 ticks;
} Transition;

typedef struct {
    u32 unk0;
    f32 unk4;
    u32 unk8;
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
} unkStruct800C9C70;

typedef struct {
    Vector* unk0;
    f32 unk4;
} unkStruct8012AB60;

typedef struct {
    Transition* unk0[5];
    u8 unk14;
} unkStruct8012AB40;

Transition* func_800C91C8(s32);
void func_800C9214(Transition *);
void func_800C929C(void);
void func_800C92A8(void);
void func_800C9358(GraphicsBuffers *, s32);
void func_800C940C(GraphicsBuffers *, s32);
void func_800C9484(void);
s32 func_800C9510(void);
s32 func_800C954C(void);
void func_800C9598(void);
s32 func_800C95D4(void);
void func_800C9610(void);
void func_800C964C(s32);
void func_800C968C(s32, s32);
s32 func_800C96CC(s32);
s32 func_800C9714(s32);

#endif // __CORE2_GC_TRANSITION_H__
