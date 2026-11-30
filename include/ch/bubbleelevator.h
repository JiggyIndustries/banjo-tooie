#ifndef __CH_BUBBLE_ELEVATOR_H__
#define __CH_BUBBLE_ELEVATOR_H__

#include "common.h"
#include "maps.h"

#include "core1/vimgr.h"

#include "core2/sfx/source.h"

#include "core2/cheat.h"
#include "core2/time.h"

#include "core2/flags_bitfield.h"
#include "core2/viewport.h"

#include "core2/mlscalar.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlangle.h"
#include "core2/character.h"

#include "core2/musicplayer.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"

#include "core2/actorplayer.h"

#include "ca/pod.h"

#include "ch/bubble.h"

#include "su/jiggy.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/deflect.h"

#include "gl/cutDll.h"
#include "gc/cubesearch.h"
#include "gc/goto.h"

#include "gs/propctrl.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
}BubbleElevatorActorData;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u32 entranceId;
    u32 mapId;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} BubbleWarpData;

void func_808004DC_chbubbleelevator(Actor*, s32);
void func_808008A8_chbubbleelevator(Actor* arg0);

#endif
