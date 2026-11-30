#ifndef __ID_WORLDMAKE_H__
#define __ID_WORLDMAKE_H__

#include "common.h"
#include "vector.h"
#include "core2/worldeffect.h"
#include "gl/idmake.h"

struct GlIdMake;

typedef struct {
    /* 0x00 */ IdInitFunc init;
    /* 0x04 */ IdFreeFunc free;
} IdWorldMakeType;

void _idworldmake_entrypoint_0(struct GlIdMake *, s32);
void _idworldmake_entrypoint_1(struct GlIdMake *, s32, s32, s32);
void _idworldmake_entrypoint_3(void);
void _idworldmake_entrypoint_4(void);
void _idworldmake_entrypoint_5(struct GlIdMake *, s32);
void _idworldmake_entrypoint_6(struct GlIdMake *, s32, s32);
void _idworldmake_entrypoint_7(struct GlIdMake *, s32, s32);

#endif
