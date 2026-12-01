#ifndef __SU_BADDIEMARKER__
#define __SU_BADDIEMARKER__
#include "common.h"
#include "core2/ml.h"
#include "gc/cubesearch.h"
#include "gs/propmarker.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s32 type;
    /* 0x10 */ f32 rotation;
    /* 0x14 */ f32 value;
} MarkerRecord;

s32 _subaddiemarker_entrypoint_0(Actor *, PropId, MarkerRecord*, s32);
s32 _subaddiemarker_entrypoint_1(Actor *, PropId, s32, MarkerRecord*, s32);

#endif
