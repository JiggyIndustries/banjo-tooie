#ifndef __CH_JINJO_H__
#define __CH_JINJO_H__

#include "common.h"
#include "maps.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/huditem.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "fx/twinkle.h"
#include "gl/cutDll.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"
#include "su/baddieskeleton.h"
#include "su/expression.h"

s16 _chjinjo_entrypoint_0(s32);
void _chjinjo_entrypoint_1(s32, u32);
s16 _chjinjo_entrypoint_2(MapId);
s16 _chjinjo_entrypoint_3(s32);
void _chjinjo_entrypoint_4(Unk80132ED0 *, s32, s32);

#endif
