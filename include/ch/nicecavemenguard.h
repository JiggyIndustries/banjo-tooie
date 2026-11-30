#ifndef __CH_NICECAVEMENGUARD_H__
#define __CH_NICECAVEMENGUARD_H__

#include "common.h"
#include "core2/sfx/source.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorspline.h"
#include "ca/pod.h"
#include "gl/cutDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/deflect.h"
#include "su/expression.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} NiceCavemenGuardData;

typedef struct {
    f32 unk0[3];
} NiceCavemenGuardF32x3;

void func_8080080C_chnicecavemenguard(Actor* arg0);

#endif
