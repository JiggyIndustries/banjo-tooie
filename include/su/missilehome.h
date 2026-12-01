#ifndef __SU_MISSILEHOME_H__
#define __SU_MISSILEHOME_H__

#include "common.h"
#include "core2/time.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "su/baddielink.h"

typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    BaddieLink unkC;
} MissileHome;

void _sumissilehome_entrypoint_0(Actor*, MissileHome*);
void _sumissilehome_entrypoint_1(Actor*, MissileHome*, MarkerId);
void _sumissilehome_entrypoint_2(Actor*, MissileHome*, f32);
void _sumissilehome_entrypoint_3(Actor*, MissileHome*, s32);
void _sumissilehome_entrypoint_4(Actor*, MissileHome*, s32);
void _sumissilehome_entrypoint_5(Actor*, MissileHome*, f32, f32);
void _sumissilehome_entrypoint_6(Actor*, MissileHome*);

#endif
