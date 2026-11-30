#ifndef __CORE2_PAUSEBUFFER_H__
#define __CORE2_PAUSEBUFFER_H__

#include "common.h"
#include "memory.h"
#include "gc/dialogexec.h"
#include "gc/newpause.h"
#include "gc/dialogcamera.h"

void framebuffer_copy(Gfx**, void*, void*);
void pauseMenu_captureFrame(GraphicsBuffers*);
void pauseMenu_restoreFrame(GraphicsBuffers*);
void pauseMenu_resumeWorldDraw(GraphicsBuffers*);
#endif
