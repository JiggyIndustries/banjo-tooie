#ifndef __ID_WORLDMAKE_H__
#define __ID_WORLDMAKE_H__

#include "common.h"
#include "vector.h"
#include "core2/1EC7E20.h"
#include "gl/idmake.h"

typedef struct {
    /* 0x00 */ void (*init)(void*, s32, s32, s32, s32);
    /* 0x04 */ void (*free)(void*);
} IdWorldMakeType;

void _idworldmake_entrypoint_0(s32, s32);
void _idworldmake_entrypoint_1(s32, s32, s32, s32);
void _idworldmake_entrypoint_3(void);
void _idworldmake_entrypoint_4(void);
void _idworldmake_entrypoint_5(s32, s32);
void _idworldmake_entrypoint_6(s32, s32, s32);
void _idworldmake_entrypoint_7(s32, s32, s32);

#endif
