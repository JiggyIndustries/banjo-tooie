#ifndef __CH_TIMETABLE_H__
#define __CH_TIMETABLE_H__

#include "common.h"
#include "core2/gc/dialog.h"
#include "core2/flags_bitfield.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/1EDC7B0.h"
#include "core2/actorplayer.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "gs/propctrl.h"
#include "su/baddiedialog.h"

typedef struct {
    /* 0x00 */ s32 map;
    /* 0x04 */ s32 flag;
    /* 0x08 */ s32 textId;
    /* 0x0C */ s32 visitFlag;
    /* 0x10 */ s32 requiredFlag;
} TimetableEntry;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 padC;
    /* 0x10 */ f32 unk10[3];
} TimetableData;

#endif
