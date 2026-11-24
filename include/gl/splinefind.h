#ifndef __GL_SPLINEFIND_H__
#define __GL_SPLINEFIND_H__

#include "common.h"
#include "core1/1E32FE0.h"
#include "core2/1EAF950.h"
#include "core2/1EC8070.h"
#include "gc/cubesearch.h"

typedef struct {
    /* 0x00 */ s32 unk0_31 : 1;
    /* 0x00 */ u32 unk0_30 : 1;
    /* 0x02 */ s16 unk2[3];
    /* 0x08 */ Unk80132ED0* unk8;
} Unk8012C014Entry;

typedef struct {
    /* 0x000 */ u8 unk0[0x100];
    /* 0x100 */ Unk80132ED0* unk100[0x21];
    /* 0x184 */ s16 unk184;
    /* 0x186 */ s16 unk186;
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ f32 unk190;
    /* 0x194 */ f32 unk194;
    /* 0x198 */ u8 pad198[0x4];
    /* 0x19C */ void* unk19C;
    /* 0x1A0 */ u8 pad1A0[0x4];
    /* 0x1A4 */ Unk8012C014Entry* unk1A4;
    /* 0x1A8 */ u8 unk1A8;
} GlSplines;

typedef struct {
    /* 0x00 */ u8 pad0[0x2];
    /* 0x02 */ u8 count;
    /* 0x03 */ u8 pad3[0x11];
    /* 0x14 */ f32 points[1][3];
} GlSpline;

s16 _glsplinefind_entrypoint_0(u32, f32*);
s32 _glsplinefind_entrypoint_1(s32);
s32 glsplinefind_entrypoint_2(s32[3]);
s32 _glsplinefind_entrypoint_2(s32[3]);
s32 glsplinefind_entrypoint_3(f32[3]);
s32 _glsplinefind_entrypoint_3(f32*);
s32 _glsplinefind_entrypoint_4(s32[3], s32[3]);

#endif
