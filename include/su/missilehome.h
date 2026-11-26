#ifndef __SU_MISSILEHOME_H__
#define __SU_MISSILEHOME_H__

#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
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
void _sumissilehome_entrypoint_1(Actor*, MissileHome*, s32);
void _sumissilehome_entrypoint_2(Actor*, MissileHome*, f32);
void _sumissilehome_entrypoint_3(Actor*, MissileHome*, s32);
void _sumissilehome_entrypoint_4(Actor*, MissileHome*, s32);
void _sumissilehome_entrypoint_5(Actor*, MissileHome*, f32, f32);
void _sumissilehome_entrypoint_6(Actor*, MissileHome*);

#endif
