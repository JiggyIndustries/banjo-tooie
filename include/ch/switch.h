#ifndef __CH_SWITCH_H__
#define __CH_SWITCH_H__

#include "common.h"
#include "ba/activeplayer.h"
#include "core2/collider.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actorlist.h"
#include "core2/actorcollision.h"
#include "pl/su.h"
#include "gc/audiolist.h"



CallbackTable *_chswitch_entrypoint_0(void);
CallbackTable *_chswitch_entrypoint_1(void);
CallbackTable *_chswitch_entrypoint_2(void);
s32 _chswitch_entrypoint_3(Actor*, enum flag_e);
void _chswitch_entrypoint_4(Actor*);
s32 _chswitch_entrypoint_5(Actor*, s32, u32);
void _chswitch_update(Actor*);
s32 _chswitch_entrypoint_7(Actor*, enum flag_e);
void _chswitch_entrypoint_8(Actor*, s32);
void _chswitch_entrypoint_9(Actor*);
s32 _chswitch_entrypoint_10(Actor*, s32, s32);
void _chswitch_entrypoint_11(Actor*);
void _chswitch_entrypoint_12(Actor*, enum flag_e, enum flag_e);
void _chswitch_entrypoint_13(Actor*);
s32 _chswitch_entrypoint_14(Actor*, enum flag_e);

// Switch and door animations, defined in core2.
extern ActorAnimation D_8011A220[5];
extern ActorAnimation D_8011A298[5];
extern ActorAnimation D_8011A2C0[4];

#endif
