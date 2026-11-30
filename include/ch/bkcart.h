#ifndef __CH_BKCART_H__
#define __CH_BKCART_H__

#include "common.h"
#include "core2/sfx/source.h"
#include "core2/inventory.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "ch/bounce.h"
#include "gc/dialogcamera.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddierouteDll.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 routeIndex;
    /* 0x14 */ f32 targetSpeed;
} BkCartData;

#define BKCART_DATA(a) ((BkCartData*)((a)->actorData))


#endif
