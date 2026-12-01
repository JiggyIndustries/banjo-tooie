#ifndef __SU_BADDIE_ITEM_H__
#define __SU_BADDIE_ITEM_H__

#include "common.h"
#include "ba/activeplayer.h"
#include "core2/inventory.h"
#include "core2/time.h"
#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actormodel.h"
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

void _subaddieitem_entrypoint_0(BaddieItem *, PropId, s32, s32);
void _subaddieitem_entrypoint_1(BaddieItem *, s32);
void _subaddieitem_entrypoint_2(BaddieItem *);
s32 _subaddieitem_entrypoint_3(Actor*, f32*, BaddieItem *);

#endif
