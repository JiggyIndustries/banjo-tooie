#ifndef __CORE2_1EC1990_H__
#define __CORE2_1EC1990_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/1E80A70.h"
#include "core2/1E82660.h"
#include "core2/1EC1380.h"

void pictureBuffer_alloc(void);
void pictureBuffer_free(void);
void pictureBuffer_setTarget(void);
void func_800E817C(Gfx**);
u16* pictureBuffer_get(void);

#endif
