#ifndef __SU_BADDIE_STORE_H__
#define __SU_BADDIE_STORE_H__

#include "common.h"
#include "memory.h"
#include "core2/anctrl.h"
#include "core2/1ED8C80.h"
#include "core2/1EDED00.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "gl/cutDll.h"

typedef struct {
    /* 0x0 */ s16 full_count;
    /* 0x2 */ s16 id_count;
} StoreHeader;

void _subaddiestore_entrypoint_1(void *, StoreHeader *);

#endif