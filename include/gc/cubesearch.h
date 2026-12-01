#ifndef __GC_CUBESEARCH_H__
#define __GC_CUBESEARCH_H__

#include "common.h"
#include "props.h"
#include "gs/propmarker.h"
#include "core2/gccube.h"
#include "core2/cubeprop.h"
#include "core2/ml.h"

Prop* _gccubesearch_entrypoint_0(PropId, Actor*);
Prop* _gccubesearch_entrypoint_1(PropId, f32[3]);
s32 _gccubesearch_entrypoint_2(PropId, s32[3]);
s32 _gccubesearch_entrypoint_3(PropId, f32[3]);
Prop* _gccubesearch_entrypoint_5(s32*, f32[3]);
Prop* _gccubesearch_entrypoint_6(s32*, f32[3]);
s32 _gccubesearch_entrypoint_7(s32*, Prop**, s32);
//Find all props of type
s32 _gccubesearch_entrypoint_9(PropId, Prop**, s32);
s32 _gccubesearch_entrypoint_10(PropId, u32);
s32 _gccubesearch_entrypoint_12(f32[3], PropId, f32[3]);
s32 _gccubesearch_entrypoint_13(f32[3], PropId, f32[3]);
Prop* _gccubesearch_entrypoint_14(PropId, s32[3]);
Prop* _gccubesearch_entrypoint_15(PropId, s32, f32[3]);
s32 _gccubesearch_entrypoint_16(s32 *, struct Cube **, Prop **, s32, s32);
Prop *_gccubesearch_entrypoint_17(s32, struct Cube **);

#endif
