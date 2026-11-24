#ifndef __VP_LIGHT_H__
#define __VP_LIGHT_H__

#include "common.h"
#include "memory.h"
#include "core1/heap.h"
#include "core2/1EA1DA0.h"
#include "db/vpl.h"

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 count;
    /* 0x02 */ u8 ids[14];
} VpLight;

#endif
