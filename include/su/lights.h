#ifndef __SU_LIGHTS_H__
#define __SU_LIGHTS_H__

#include "common.h"
#include "vector.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1EC8070.h"

typedef struct {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 id;
    /* 0x04 */ s32 color[3];
    /* 0x10 */ s32 colorDelta[3];
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ f32 unk28[3];
    /* 0x34 */ f32 timer;
    /* 0x38 */ f32 duration;
} SuLight;

typedef struct {
    void (*update)(SuLight*);
    void (*finish)(SuLight*);
} SuLightFuncs;

void _sulights_entrypoint_1(s32, s32[3], f32);
void _sulights_entrypoint_3(s32, f32[2], f32);
void _sulights_entrypoint_8(void);
void _sulights_entrypoint_9(void);

#endif
