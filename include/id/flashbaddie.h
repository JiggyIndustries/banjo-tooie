#ifndef __ID_FLASHBADDIE_H__
#define __ID_FLASHBADDIE_H__

#include "common.h"
#include "core2/actorspline.h"
#include "gl/id.h"
#include "id/flasha.h"

typedef struct {
    /* 0x00 */ f32 intensity;
} IdFlashBaddie;

void _idflashbaddie_entrypoint_0(s32, Vtx*, Vtx*, s32, IdFlashBaddie*);

#endif
