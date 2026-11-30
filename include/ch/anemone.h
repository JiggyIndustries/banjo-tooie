#ifndef __CH_ANEMONE_H__
#define __CH_ANEMONE_H__

#include "common.h"
#include "core1/trig.h"
#include "core2/model/volumelist.h"
#include "core2/collider.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/anim/boneoverride.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiecustomhits.h"
#include "su/baddiesect.h"
#include "su/deflect.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ f32 unk1C;
} AnemoneData;

struct Unk800CD6B4 *_chanemone_entrypoint_1(void);

#endif
