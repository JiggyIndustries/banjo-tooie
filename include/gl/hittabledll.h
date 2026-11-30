#ifndef __GL_HITTABLE_DLL_H__
#define __GL_HITTABLE_DLL_H__

#include "common.h"
#include "core2/collision/polydetect.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"

typedef union {
    /* 0x00 */ u16 raw;
    struct {
        /* 0x00 */ u16 unk0_12 : 4;
        /* 0x00 */ u16 unk0_10 : 2;
        /* 0x00 */ u16 unk0_7 : 3;
        /* 0x00 */ u16 unk0_5 : 2;
        /* 0x00 */ u16 unk0_2 : 3;
        /* 0x00 */ u16 unk0_0 : 2;
    };
} GlHittableFlags;

typedef struct {
    /* 0x00 */ u16 id;
    /* 0x02 */ GlHittableFlags flags;
    /* 0x04 */ GlHittableFlags hit[0x20];
} GlHittableEntry;

typedef struct {
    /* 0x00 */ s32 (*func)(Unk80132ED0*, Unk80132ED0*);
    /* 0x04 */ s32 value;
} GlHittableTest;

void _glhittableDll_entrypoint_0(void);
s32 _glhittableDll_entrypoint_1(Unk80132ED0*, Unk80132ED0*);
int _glhittableDll_entrypoint_2(s32);
s32 _glhittableDll_entrypoint_3(Unk80132ED0*, Unk80132ED0*, s32);
s32 _glhittableDll_entrypoint_4(Unk80132ED0*, Unk80132ED0*);
s32 glhittableDll_entrypoint_4(Unk80132ED0*, Unk80132ED0*);
s32 _glhittableDll_entrypoint_5(s32);
s32 _glhittableDll_entrypoint_6(s32);
s32 _glhittableDll_entrypoint_7(s32);
s32 _glhittableDll_entrypoint_8(s32);
s32 _glhittableDll_entrypoint_9(s32);
s32 _glhittableDll_entrypoint_10(s32);

#endif
