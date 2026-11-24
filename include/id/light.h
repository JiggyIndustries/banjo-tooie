#ifndef __ID_LIGHT_H__
#define __ID_LIGHT_H__

#include "common.h"
#include "core2/rand.h"
#include "gl/id.h"

typedef struct {
    /* 0x00 */ f32 brightness;
} IdLight;

void _idlight_entrypoint_0(s32, Vtx*, Vtx*, s32, IdLight*);

#endif
