#ifndef __CH_DOOR_H__
#define __CH_DOOR_H__

#include "common.h"
#include "core1/bamotor.h"
#include "core2/sfx/source.h"
#include "core2/time.h"
#include "core2/nc/camera_motor2.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/actorevent.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "gl/cutDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/deflect.h"

void _chdoor_update(Actor*);
s32 _chdoor_eventHandler(Actor*, s32, s32);

#endif
