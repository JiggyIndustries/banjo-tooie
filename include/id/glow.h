#ifndef __ID_GLOW_H__
#define __ID_GLOW_H__

#include "common.h"
#include "core2/1EB2840.h"
#include "gl/id.h"

typedef struct {
    /* 0x00 */ f32 brightness;
    /* 0x04 */ f32 speed;
} IdGlow;

void _idglow_entrypoint_0(s32, Vtx*, Vtx*, s32, IdGlow*);

#endif
