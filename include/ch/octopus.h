#ifndef __CH_OCTOPUS_H__
#define __CH_OCTOPUS_H__

#include "common.h"
#include "core2/model/volumelist.h"
#include "core2/collider.h"
#include "core2/time.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/mlmtxf.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiecustomhits.h"
#include "su/baddiesect.h"
#include "su/expression.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s32 unk18;
} OctopusData;

struct Unk800CD6B4 *_choctopus_entrypoint_1(void);

#endif
