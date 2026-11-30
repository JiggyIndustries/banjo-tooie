#ifndef __CH_PICKUPS_H__
#define __CH_PICKUPS_H__

#include "common.h"

#include "ba/activeplayer.h"
#include "core2/time.h"
#include "core2/actorcollision.h"
#include "core2/actormodel.h"
#include "core2/ml.h"
#include "core2/actoranim.h"
#include "core2/actor_array.h"
#include "core2/musicplayer.h"
#include "core2/character.h"
#include "core2/actorevent.h"

#include "fx/sparkle.h"
#include "su/baddieaudioquick.h"

#include "ch/doubloon.h"
#include "su/deflect.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10[3];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
}PickupsData;

ActorData *_chpickups_entrypoint_0(void);
ActorData *_chpickups_entrypoint_1(void);
ActorData *_chpickups_entrypoint_2(void);
ActorData *_chpickups_entrypoint_3(void);
ActorData *_chpickups_entrypoint_4(void);
ActorData *_chpickups_entrypoint_5(void);
ActorData *_chpickups_entrypoint_6(void);
ActorData *_chpickups_entrypoint_7(void);
ActorData *_chpickups_entrypoint_8(void);
ActorData *_chpickups_entrypoint_9(void);
ActorData *_chpickups_entrypoint_10(void);

void func_80800110_chpickups(Actor* arg0);

#endif
