#ifndef __ID_SCROLL_H__
#define __ID_SCROLL_H__

#include "common.h"
#include "core2/1EB2840.h"
#include "gl/id.h"

typedef struct {
    /* 0x00 */ f32 offset;
    /* 0x04 */ s16 scrollT;
    /* 0x08 */ f32 speed;
} IdScroll;

void _idscroll_entrypoint_0(s32, Vtx*, Vtx*, s32, IdScroll*);
void _idscroll_entrypoint_1(void *);
void _idscroll_entrypoint_2(IdScroll *, s32, GlIdMake *, s32);
void _idscroll_entrypoint_3(IdScroll *, GlIdMake *, s32);

#endif
