#ifndef __CH_CLOCKWORK_MOUSE_H__
#define __CH_CLOCKWORK_MOUSE_H__

#include "common.h"

#include "ca/pod.h"

#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddieDll.h"
#include "su/deflect.h"
#include "su/expression.h"
#include "su/splinet.h"


#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gc/goto.h"
#include "gc/introtext.h"

#include "gl/cutDll.h"
#include "gl/splinefind.h"

#include "gs/propctrl.h"

#include "core1/joy.h"

#include "ba/activeplayer.h"

#include "core2/bs/storedState.h"
#include "core2/1E7E9A0.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/spline.h"
#include "core2/collectable.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/quaternion.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/anim/bonetransformlist.h"
#include "core2/sprite/render.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/baddiemem.h"
#include "core2/actorspline.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorplayer.h"

typedef struct
{
    u8 unk0[0xF];
    u8 unkF;
    u8 unk10[0x14];
    u8 unk24;
    u8 unk25[0x4C];
    u16 unk72;
    u8 unk74[0x86];
    u8 unkFA;
    u8 unkFB[0x5];
    u8 unk100;
} objectMemory;

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
}ClockworkActorData;

// size: 0x14
typedef struct Unk80803CD8 {
    f32 unk0[3];
    f32 unkC;
    s16 unk10;
    s16 unk12;
} Unk80803CD8;

// size: 0x10
typedef struct Unk80803E08  {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
} Unk80803E08;

// size: unknown
typedef struct Unk80100094 {
    union {
        struct {
            s16 unk0;
            s16 pad2;
        } shorts;
        f32 f;
    } unk0;
    f32 unk4;
    f32 unk8;
    union {
        u8 bytes[0x84 - 0xC];
        s16 shorts[(0x84 - 0xC) / 2];
        Vec3f vecs[10];
    } unkC;
    f32 unk84[10];
    f32 unkAC[10];
    f32 unkD4;
    f32 unkD8;
    f32 unkDC;
    u8 unkE0[10];
    u8 padEA;
    u8 padEB;
    f32 unkEC;
    u8 unkF0[10];
    u8 unkFA;
    u8 unkFB;
    u8 unkFC;
    u8 unkFD;
    u8 unkFE;
    u8 unkFF;
    u8 unk100;
    f32 unk104;
    f32 unk108;
    f32 unk10C;
    f32 unk110;
    f32 unk114;
} Unk80100094;

void func_808022E4_chclockworkmouse(Actor *, s32);
void func_808026E0_chclockworkmouse(Actor*, s32);

#endif
