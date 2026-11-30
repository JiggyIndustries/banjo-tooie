#ifndef __CORE2_FRAME_FRAMESETUP_H__
#define __CORE2_FRAME_FRAMESETUP_H__

#include "common.h"
#include "gfx.h"
#include "core2/gameloop.h"

void depthbuffer_clear(Gfx** gfx);
void gfx_setColorImageToTarget(Gfx** gfx);
void func_800E7D4C(Gfx** gfx);
void func_800E7E70(Gfx**);
void func_800E7EC0(Gfx**);
void func_800E7EF4(Gfx**);
void func_800E7F60(void);
void func_800E7FB0(s32, s32, s32, s32);
void func_800E7FCC(s32*);
void func_800E7FF8(Gfx** gfx, u32 geometry_mode);
void func_800E8078(Gfx **);

#endif
