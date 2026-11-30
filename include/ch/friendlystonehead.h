#ifndef __CH_FRIENDLYSTONEHEAD_H__
#define __CH_FRIENDLYSTONEHEAD_H__

#include "common.h"
#include "jiggies.h"
#include "core2/gc/dialog.h"
#include "core2/collectable.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actorplayer.h"
#include "ca/pod.h"
#include "gc/dialogcamera.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 textId;
} FriendlyStoneheadText;

#endif
