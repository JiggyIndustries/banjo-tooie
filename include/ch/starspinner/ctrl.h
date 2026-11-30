#ifndef __CH_STARSPINNER_CTRL_H__
#define __CH_STARSPINNER_CTRL_H__

#include "common.h"
#include "core1/init.h"
#include "core1/bamotor.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlmtxf.h"
#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/1EDC7B0.h"
#include "core2/actorlist.h"
#include "core2/actorcollision.h"
#include "ch/powerhut.h"
#include "gl/cutDll.h"
#include "gl/id.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"

void chstarspinnerctrl_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);
void _chstarspinnerctrl_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);
s32 chstarspinnerctrl_entrypoint_3(Actor* this, f32 position[3]);
s32 _chstarspinnerctrl_entrypoint_3(Actor* this, f32 position[3]);
s32 chstarspinnerctrl_entrypoint_4(Actor* this, f32 position[3], s32 light);
s32 _chstarspinnerctrl_entrypoint_4(Actor* this, f32 position[3], s32 light);

#endif
