#ifndef __CH_BOUNCYCASTLE_H__
#define __CH_BOUNCYCASTLE_H__

#include "common.h"
#include "AssetStructs.h"
#include "jiggies.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/gc/bound.h"
#include "core2/collectable.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "core2/mlscalar.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actoranctrl.h"
#include "core2/actorspline.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "core2/anctrl.h"
#include "ca/pod.h"
#include "ch/appearfx.h"
#include "gl/cutDll.h"
#include "gl/idmake.h"
#include "su/baddieaudioquick.h"
#include "su/baddiemarker.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ MarkerRecord unk4;
} BouncyCastleData;

void _chbouncycastle_entrypoint_4(Actor*);
void chbouncycastle_entrypoint_4(Actor*);

#endif
