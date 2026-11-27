#ifndef __CORE2_1E99980_H__
#define __CORE2_1E99980_H__

#include "common.h"
#include "memory.h"
#include "gc/dialogexec.h"
#include "gc/newpause.h"
#include "gc/dialogcamera.h"

void func_800C00BC(void);
void func_800C00E0(void);
void func_800C0130(GraphicsBuffers*);
void func_800C01A8(s16, s32);
void func_800C0438(void);
s32 func_800C04C8(s32, s32, s32, s32, void (*)(s32, s32, s32));
u32 func_800C0534(u32, u32, f32*, Unk80132ED0*, DialogCallback, DialogCallback, DialogValueCallback, s32);
s32 func_800C05B8(s32, s32, f32*, Unk80132ED0*, DialogCallback, DialogCallback, s32);
s32 func_800C0638(void);
s32 func_800C064C(void);
void func_800C0658(void);
s32 func_800C067C(s32);
void func_800C06C4(void);
void func_800C0710(void);
s32 func_800C07F4(void);
void func_800C082C(s32);
void func_800C0850(void);
void func_800C08F8(void);
void func_800C0920(void);
s32 func_800C0948(void);
void pauseMenu_draw(GraphicsBuffers*);
void func_800C0A2C(void);
s32 func_800C0A34(void);
void framebuffer_copy(Gfx**, void*, void*);
void pauseMenu_captureFrame(GraphicsBuffers*);
void pauseMenu_restoreFrame(GraphicsBuffers*);
void pauseMenu_resumeWorldDraw(GraphicsBuffers*);
#endif
