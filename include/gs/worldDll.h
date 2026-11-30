#ifndef __GS_WORLDDLL_H__
#define __GS_WORLDDLL_H__

#include "common.h"
#include "core1/display_list.h"
#include "core2/1E7E9A0.h"
#include "core2/nc/camera_position.h"
#include "core2/nc/cameranodelist.h"
#include "core2/1E7F3A0.h"
#include "core2/spawnqueue.h"
#include "core2/1E837B0.h"
#include "core2/vtx/listutils.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particleemittermanager.h"
#include "core2/font/print.h"
#include "core2/reflection.h"
#include "core2/gccube.h"
#include "core2/map/mapModel.h"
#include "core2/propModelList.h"
#include "core2/gc/sky.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/collision/raycast.h"
#include "core2/collision/dispatch.h"
#include "core2/map/cutscene_triggers.h"
#include "core2/spline.h"
#include "core2/vtx/gclights.h"
#include "core2/gc/bound.h"
#include "core2/mapfog.h"
#include "core2/map/warp_dispatch.h"
#include "core2/asset.h"
#include "core2/collision/polydetect.h"
#include "core2/flags_bitfield.h"
#include "core2/anim/animtexturecache.h"
#include "core2/nc/camera_motor2.h"
#include "core2/inflate.h"
#include "core2/depthprobe.h"
#include "core2/1EC2350.h"
#include "core2/cubeprop.h"
#include "core2/map/gsworld.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/character.h"
#include "core2/hudslots.h"
#include "core2/theme.h"
#include "core2/actor_array.h"
#include "core2/vtxcache.h"
#include "core2/sfxchannel.h"
#include "ca/dbio.h"
#include "ch/bounce.h"
#include "gc/collectDLL.h"
#include "gc/goto.h"
#include "gc/sectionDll.h"
#include "gc/statusDll.h"
#include "gc/water.h"
#include "gl/cutDll.h"
#include "gl/dialog.h"
#include "gl/hittabledll.h"
#include "gl/introsyncDll.h"
#include "gs/maker.h"
#include "id/worldmake.h"
#include "su/baddierouteDll.h"
#include "su/fade.h"
#include "su/lights.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u16 map;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u16 unkE;
} GsWorldState;

void _gsworldDll_entrypoint_1(GsWorldState*);
void _gsworldDll_entrypoint_2(GsWorldState*, s32, s32, s32);
void _gsworldDll_entrypoint_3(GsWorldState*, s32);
void _gsworldDll_entrypoint_4(GsWorldState*);

#endif
