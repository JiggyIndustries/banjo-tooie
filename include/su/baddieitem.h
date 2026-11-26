#ifndef __SU_BADDIE_ITEM_H__
#define __SU_BADDIE_ITEM_H__

#include "common.h"
#include "core2/1E691A0.h"
#include "core2/1EAAD80.h"
#include "core2/1EB2840.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDCA30.h"
#include "su/baddielink.h"

typedef struct BaddieItem {
    u8 state;
    u8 flags;
    u8 cost;
    u8 unk3;
    s16 item;
    s16 range;
    BaddieLink link;
    f32 timer;
} BaddieItem;

void _subaddieitem_entrypoint_0(BaddieItem *, s32, s32, s32);
void _subaddieitem_entrypoint_1(BaddieItem *, s32);
void _subaddieitem_entrypoint_2(BaddieItem *);
s32 _subaddieitem_entrypoint_3(Actor*, f32*, BaddieItem *);

#endif
