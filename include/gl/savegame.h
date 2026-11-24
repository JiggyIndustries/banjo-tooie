#ifndef __GL_SAVEGAME_H__
#define __GL_SAVEGAME_H__

#include "common.h"
#include "memory.h"
#include "core1/heap.h"
#include "gl/gamedata.h"
#include "gl/gamestore.h"

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u8* buffers[3];
    /* 0x10 */ s8 slot[3];
    /* 0x13 */ s8 spare;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ s8 unk16;
} SaveGameState;

s32 _glgamedata_entrypoint_1(s32);
void* _glgamedata_entrypoint_2(void*);
s8 _glsavegame_entrypoint_7(s8);
void _glsavegame_entrypoint_8(s8);

#endif
