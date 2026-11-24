#ifndef __ID_FLASH_H__
#define __ID_FLASH_H__

#include "common.h"
#include "gl/id.h"
#include "id/flasha.h"
#include "id/world.h"

typedef struct {
    /* 0x00 */ f32 intensity;
} IdFlash;

void _idflash_entrypoint_0(s32, Vtx*, Vtx*, s32, IdFlash*);

#endif
