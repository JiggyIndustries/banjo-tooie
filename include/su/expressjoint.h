#ifndef __SU_EXPRESSJOINT_H__
#define __SU_EXPRESSJOINT_H__

#include "common.h"
#include "core2/1E875C0.h"
#include "core2/1EAEB40.h"
#include "core2/1EB2840.h"
#include "core2/1EBA250.h"
#include "core2/1ECA640.h"
#include "core2/1EDCA30.h"

typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 flags;
    /* 0x04 */ f32 (*shapes)[3][3];
} ExpressJointBone;

typedef struct {
    /* 0x00 */ ExpressJointBone* bones;
    /* 0x04 */ u8 (*presets)[4];
    /* 0x08 */ s16 id;
    /* 0x0A */ u8 defaultPreset;
    /* 0x0B */ u8 boneCount;
    /* 0x0C */ u8 shapeCount;
} ExpressJointInfo;

typedef struct {
    /* 0x00 */ f32 timer;
    /* 0x04 */ s16 id;
    /* 0x06 */ s16 index;
    /* 0x08 */ u8 amount;
    /* 0x0C */ f32 weights[4];
    /* 0x1C */ f32 total;
    /* 0x20 */ u8 levels[1];
} ExpressJoint;

s32 _suexpressjoint_entrypoint_0(s16);
void _suexpressjoint_entrypoint_1(ExpressJoint*, s16);
void _suexpressjoint_entrypoint_2(ExpressJoint*, s16);
void _suexpressjoint_entrypoint_3(Unk80132ED0 *, ExpressJoint*, s32);
void _suexpressjoint_entrypoint_4(ExpressJoint*, Actor*);

#endif
