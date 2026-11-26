#ifndef __CORE1_1E2C940_H__
#define __CORE1_1E2C940_H__

#include "common.h"
#include "gfx.h"
#include "memory.h"
#include "overlays.h"
#include "core1/1E2B840.h"
#include "core1/1E35DD0.h"
#include "core1/tidy.h"
#include "core2/1EA3AA0.h"

typedef struct viewport_s {
    /* 0x0 */ s32 vpIndex; // slot in D_800797B8 (Vp[32])
    /* 0x4 */ s16 x;
    /* 0x6 */ s16 y;
    /* 0x8 */ s16 w;
    /* 0xA */ s16 h;
} Viewport;

u16 *func_8001575C(void);
void wait_one_frame(void);
u16 *func_80014E10(s32, s32);
void func_80014E6C(void);
u16 *func_80014ED4(void);
u16 *func_80014F00(void);
s16 func_80014F4C(void);
s16 func_80014F58(void);
void func_80014F64(OSMesgQueue*, OSMesg);
void func_80014FE8(void);
void func_80015178(s32);
s32 func_80015184(void);
void func_80015190(void);
void func_80015410(void);
void func_80015430(s32);
void func_8001559C(s32);
void func_800155BC(void);
void func_80015670(s32 x, s32 y);
void func_80015768(void);
void set_widescreen(s32 enabled);
void func_800157EC(Viewport*, Gfx**);
void func_80015878(void);
void func_800158E4(Viewport*);
Viewport* func_8001592C(s32, s32, s32, s32);
void func_80015B34(Viewport*, s32, s32, s32, s32);
void func_80015CC0(Viewport*, s32*, s32*, s32*, s32*);
void func_80015CE8(Viewport*, Unk800CA334 *);
f32 func_80015D14(Viewport*);
#endif
