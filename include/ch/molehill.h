#ifndef __CH_MOLEHILL_H__
#define __CH_MOLEHILL_H__

#include "common.h"
#include "ch/moley.h"
#include "ch/baddiesetup.h"
#include "core1/trig.h"
#include "ba/activeplayer.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/anim/animtexturecache.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorplayer.h"
#include "core2/anctrl.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"

void _chmolehill_entrypoint_1(Actor*, s32);
void chmolehill_entrypoint_1(Actor*, s32);
void chmolehill_entrypoint_2(Actor*, s32);
void _chmolehill_entrypoint_2(Actor*, s32);
s32 _chmolehill_entrypoint_3(Actor*);
void _chmolehill_entrypoint_4(Actor*, Unk80132ED0 *);
Unk80132ED0* _chmolehill_entrypoint_5(Actor*);
#endif
