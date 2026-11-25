#ifndef __GL_GAMEDATA_H__
#define __GL_GAMEDATA_H__

#include "common.h"
#include "gl/crc.h"

typedef struct {
    /* 0x00 */ s32 (*size)(void);
    /* 0x04 */ void (*load)(u8*, s32);
    /* 0x08 */ void (*save)(u8*);
} GlGameDataSection;

void _glgamedata_entrypoint_0(void);
s32 _glgamedata_entrypoint_1(void *);
void* _glgamedata_entrypoint_2(void*);
s32 _glgamedata_entrypoint_3(u8*, s32, s32*, u32*);
s32 _glgamedata_entrypoint_4(u8* buffer);
s32 _glgamedata_entrypoint_5(u8* buffer);
void _glgamedata_entrypoint_6(u8* buffer);
void glgamedata_entrypoint_6(u8*);

#endif
