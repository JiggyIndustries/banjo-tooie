#ifndef __ID_LIGHT_H__
#define __ID_LIGHT_H__

#include "common.h"
#include "core2/rand.h"
#include "gl/id.h"

typedef struct {
    /* 0x00 */ f32 brightness;
} IdLight;

void _idlight_entrypoint_0(s32, Vtx*, Vtx*, s32, IdLight*);
void _idlight_entrypoint_1(void *);
void _idlight_entrypoint_2(IdLight *, s32, GlIdMake *, s32);
void _idlight_entrypoint_3(IdLight *, GlIdMake *, s32);

#endif
