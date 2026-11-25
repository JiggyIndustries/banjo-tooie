#ifndef __CORE2_1EDD9C0_H__
#define __CORE2_1EDD9C0_H__

#include "common.h"
#include "core2/1EB93C0.h"

typedef struct {
    /* 0x0 */ void* list;
    /* 0x4 */ s32 count;
} Unk80135AB0;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 pad7;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 padA[0x2];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ Mtx* unk10;
} Unk80136D88;

Unk80135AB0 *func_801040D0(void);
void* func_8010410C(void);
struct su_baddie_fx_sound_s* func_80104118(void);
void* func_80104124(void);
void *func_80104130();
Actor** func_8010413C(void);
Unk80136D88* func_80104148(s32 index);

#endif // __CORE2_1EDD9C0_H__
