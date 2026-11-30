#ifndef __CH_CREDITS_H__
#define __CH_CREDITS_H__

#include "common.h"
#include "core1/joy.h"
#include "core2/nc/cameranodelist.h"
#include "core2/fx/weather_snow.h"
#include "core2/screenfade.h"
#include "core2/vtx/gclights.h"
#include "core2/gamestate.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/string.h"
#include "core2/frame/framesetup.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "ca/pod.h"
#include "gc/frontend.h"
#include "gc/goto.h"
#include "gl/cutDll.h"
#include "gl/dbstring.h"
#include "gl/globalsettings.h"

typedef struct {
    /* 0x00 */ u8 index;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
} Unk80127610;

s32 _chcredits_entrypoint_1(void);

#endif
