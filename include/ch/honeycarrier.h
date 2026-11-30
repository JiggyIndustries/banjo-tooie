#ifndef __CH_HONEY_CARRIER_H__
#define __CH_HONEY_CARRIER_H__

#include "common.h"
#include "core1/trig.h"

#include "core2/time.h"
#include "core2/flags_bitfield.h"

#include "core2/rand.h"
#include "core2/vtx/gclights.h"
#include "core2/collectable.h"

#include "core2/inventory.h"

#include "core2/ml.h"
#include "core2/character.h"

#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorspline.h"
#include "core2/actorcollision.h"

#include "su/dialog.h"

#include "fx/sparkle.h"
#include "fx/twinkle.h"

#include "gameflags.h"

void func_80800000_chhoneycarrier(Actor* arg0, Unk80132ED0* arg1);
s32 func_808000C4_chhoneycarrier(Actor*, s32, s32);
void func_80800210_chhoneycarrier(Actor*);
void func_80800260_chhoneycarrier(Actor*);
void func_80800380_chhoneycarrier(Actor*, GraphicsBuffers *);
#endif
