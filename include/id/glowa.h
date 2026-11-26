#ifndef __ID_GLOWA_H__
#define __ID_GLOWA_H__

#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "gl/id.h"

typedef struct IdGlowa {
    /* 0x00 */ s32 state;
    /* 0x04 */ f32 alpha;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 timer;
} IdGlowa;

void _idglowa_entrypoint_0(s32, Vtx*, Vtx*, s32, IdGlowa*);
f32 _idglowa_entrypoint_1(IdGlowa*);
void _idglowa_entrypoint_2(void *);
void _idglowa_entrypoint_3(IdGlowa *, s32, GlIdMake *, s32);
void _idglowa_entrypoint_4(IdGlowa *, GlIdMake *, s32);

#endif
