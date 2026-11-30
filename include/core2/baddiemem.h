#ifndef __CORE2_BADDIEMEM_H__
#define __CORE2_BADDIEMEM_H__

#include "common.h"
#include "core2/anim/bonetransformlist.h"

struct TaxiFlight;

struct UNKfunc_800DBEB0_ARG0;

// Ended by a marker of -1.
typedef struct CustomHitRecord {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 radius;
    /* 0x10 */ s32 marker;
    /* 0x14 */ s32 frame;
} CustomHitRecord;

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

BoneTransformList *func_801040D0(void);
struct TaxiFlight *func_8010410C(void);
struct su_baddie_fx_sound_s* func_80104118(void);
CustomHitRecord *func_80104124(void);
struct UNKfunc_800DBEB0_ARG0 *func_80104130(void);
Actor** func_8010413C(void);
Unk80136D88* func_80104148(s32 index);

#endif // __CORE2_BADDIEMEM_H__
