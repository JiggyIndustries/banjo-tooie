#ifndef __ID_TWINKLEA_H__
#define __ID_TWINKLEA_H__

#include "common.h"
#include "gl/id.h"
#include "id/twinkle.h"
#include "id/world.h"

typedef struct {
    /* 0x00 */ IdTwinklePoint* begin;
    /* 0x04 */ IdTwinklePoint* end;
} IdTwinklea;

void _idtwinklea_entrypoint_0(IdTwinklea *, s32, GlIdMake *, s32);
void _idtwinklea_entrypoint_1(void *);
void _idtwinklea_entrypoint_2(IdTwinklea *, GlIdMake *, s32);
void _idtwinklea_entrypoint_3(s32, Vtx*, Vtx*, s32, IdTwinklea*);

#endif
