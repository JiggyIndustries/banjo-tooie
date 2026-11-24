#ifndef __CH_BANJOCURRENT_H__
#define __CH_BANJOCURRENT_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E691A0.h"
#include "core2/1E8BFE0.h"
#include "core2/1E97EF0.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"

typedef struct {
    /* 0x00 */ u16 vtxIndex[3];
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ u32 flags;
} BanjoCurrentTri;

#endif
