#ifndef __CORE2_FRAME_JIGSAWBUFFER_H__
#define __CORE2_FRAME_JIGSAWBUFFER_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/gameloop.h"
#include "core2/1E82660.h"
#include "core2/frame/framesetup.h"

void pictureBuffer_alloc(void);
void pictureBuffer_free(void);
void pictureBuffer_setTarget(void);
void func_800E817C(Gfx**);
u16* pictureBuffer_get(void);

#endif
