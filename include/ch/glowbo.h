#ifndef __CH_GLOWBO_H__
#define __CH_GLOWBO_H__

#include "common.h"
#include "ch/baddiesetup.h"
#include "fx/sparkle.h"
#include "fx/twinkle.h"

#include "su/baddiefade.h"
#include "su/baddieDll.h"
#include "su/baddierouteDll.h"
#include "su/baddiesect.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/dialog.h"

#include "core1/trig.h"

#include "ba/activeplayer.h"
#include "core2/particle/particle.h"

#include "core2/vtx/gclights.h"
#include "core2/collectable.h"
#include "core2/inventory.h"

#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"

#include "core2/mlangle.h"
#include "ba/playerapi.h"


#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"

#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
}GlowboActorData;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u16 unk14;
    u8 unk16;
    u8 unk17;
}glowboStruct;

typedef struct {
    u32 unk0;
    u16 unk4;
    u16 unk6;
}glowboStruct2;


void func_80800000_chglowbo(Actor* arg0);
void func_80801258_chglowbo(Actor*);
Actor* _chglowbo_entrypoint_4(void);
Actor* _chglowbo_entrypoint_5(void);
void _chglowbo_entrypoint_6(void);

#endif
