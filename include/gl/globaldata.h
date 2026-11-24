#ifndef __GL_GLOBALDATA_H__
#define __GL_GLOBALDATA_H__

#include "common.h"
#include "memory.h"
#include "gl/crc.h"

typedef void (*GlobalDataFunc)(s32* size, u8** ptr);

void _glglobaldata_entrypoint_0(void);
s32 _glglobaldata_entrypoint_1(u8* buffer);
void _glglobaldata_entrypoint_2(u8* buffer);
void _glglobaldata_entrypoint_3(u8* buffer);
void _glglobaldata_entrypoint_4(u8* buffer);
void glglobaldata_entrypoint_4(u8* buffer);

#endif
