#ifndef __SU_BADDIE_STORE_H__
#define __SU_BADDIE_STORE_H__

#include "common.h"
#include "memory.h"
#include "core2/anctrl.h"
#include "core2/actor_array.h"
#include "core2/actorspline.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "gl/cutDll.h"

typedef struct {
    /* 0x0 */ s16 full_count;
    /* 0x2 */ s16 id_count;
} StoreHeader;

void _subaddiestore_entrypoint_1(void *, StoreHeader *);

#endif