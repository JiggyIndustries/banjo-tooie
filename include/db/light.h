#ifndef __DB_LIGHT_H__
#define __DB_LIGHT_H__

#include "common.h"
#include "core2/1E8A670.h"
#include "core2/1EA1DA0.h"
#include "db/vtxnormal.h"

/* a model's lit-vertex list: unk14 vertex indices (s16) after unk10 words of header data */
typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    s32 unk14;
    s32 unk18[1];
} DbLightGroup;

#endif
