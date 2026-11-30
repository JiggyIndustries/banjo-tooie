#ifndef __CORE2_GC_DIALOG_H__
#define __CORE2_GC_DIALOG_H__

#include "common.h"
#include "memory.h"
#include "gc/dialogexec.h"
#include "gc/newpause.h"
#include "gc/dialogcamera.h"
#include "core2/gc/pauseMenu.h"
#include "core2/pausebuffer.h"

void func_800C00BC(void);
void func_800C00E0(void);
void gcdialog_draw(GraphicsBuffers*);
void func_800C01A8(s16, s32);
void func_800C0438(void);
s32 func_800C04C8(s32, s32, s32, s32, void (*)(s32, s32, s32));
u32 gcdialog_showDialogConditional(u32, u32, f32*, Unk80132ED0*, DialogCallback, DialogCallback, DialogValueCallback, s32);
s32 gcdialog_showDialog(s32, s32, f32*, Unk80132ED0*, DialogCallback, DialogCallback, s32);
s32 gcdialog_hasCurrentTextId(void);
s32 gcdialog_getCurrentTextId(void);
void func_800C0658(void);
s32 func_800C067C(s32);
void gcdialog_incrementYPositionModifier(void);
void gcdialog_decrementYPositionModifier(void);
s32 func_800C07F4(void);
void func_800C082C(s32);
void func_800C0850(void);
#endif
