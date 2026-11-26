#ifndef __GL_SAVEGAME_H__
#define __GL_SAVEGAME_H__

#include "common.h"
#include "memory.h"
#include "core1/heap.h"
#include "gl/gamedata.h"
#include "gl/gamestore.h"

// SaveGameState without its first member, the su/quiz pointer.
typedef struct {
    /* 0x00 */ u8 *buffers[3];
    /* 0x0C */ s8 slot[3];
    /* 0x0F */ s8 spare;
    /* 0x10 */ u8 enabled;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ s8 unk12;
} SaveGameSlots;

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u8* buffers[3];
    /* 0x10 */ s8 slot[3];
    /* 0x13 */ s8 spare;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ s8 unk16;
} SaveGameState;

void _glsavegame_entrypoint_0(void);
void _glsavegame_entrypoint_1(void);
s32 _glgamedata_entrypoint_1(u8 *);
s32 _glsavegame_entrypoint_2(s32);
void* _glgamedata_entrypoint_2(u8 *);
s32 _glsavegame_entrypoint_3(void);
u8 *_glsavegame_entrypoint_4(s32);
s32 _glsavegame_entrypoint_7(s32);
s32 _glsavegame_entrypoint_8(s32);
int _glsavegame_entrypoint_9(s32);
s32 _glsavegame_entrypoint_10(s32, s32);

#endif
