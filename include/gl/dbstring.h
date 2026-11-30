#ifndef __GL_DBSTRING_H__
#define __GL_DBSTRING_H__

#include "common.h"
#include "core2/asset.h"
#include "gl/dialog.h"

u8* _gldbstring_entrypoint_0(u8* TextAddress, s32 a1);
char *_gldbstring_entrypoint_1(u8* TextAddress, s16 index);
void _gldbstring_free(s32 a0); // this may return something

#endif
