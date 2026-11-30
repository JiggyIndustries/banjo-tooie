#ifndef __CORE2_SPRITE_SPRITE_H__
#define __CORE2_SPRITE_SPRITE_H__
#include "common.h"
#include "AssetStructs.h"
#include "core2/asset.h"

s32 func_800AF5A0(ImageStruct*);
s32 func_800AF5A8(ImageStruct*);
void func_800AF5B0(ImageStruct*, s32*, s32*);
u8 *func_800AF5D8(ImageStruct *);
u8 *func_800AF5E4(ImageStruct *);
u8 *func_800AF5F0(ImageStruct *);
s16* func_800AF5FC(ImageStruct*, s32);
void func_800AF614(Gfx**, ImageStruct*, s32, s32, s32, s32, s32, s32*, s32*);
s32 func_800B0CFC(ImageStruct*);

#endif
