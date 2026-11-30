#ifndef __BA_DUO_H__
#define __BA_DUO_H__

#include "ba/playerstate.h"
#include "pl/su.h"
#include "ba/babykaz.h"
#include "ba/kaztorpedo.h"
#include "ba/drone.h"
#include "ba/duo.h"
#include "ba/packctrl.h"
#include "ba/physics.h"
#include "ba/shoes.h"
#include "ba/yaw.h"
#include "bs/firstp.h"
#include "bs/state.h"
#include "bs/statue.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/health.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/1E82660.h"
#include "core2/transformation.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actorevent.h"
#include "core2/nc/camera_nodemanager.h"
#include "core2/nc/dynamicCamera.h"
#include "pl/su.h"
#include "su/dialog.h"
#include "su/restart.h"

s32 _duo_getOtherCharacter(PlayerState*);
s32 _baduo_entrypoint_3(PlayerState*);
s32 _baduo_entrypoint_4(PlayerState*);
void _baduo_entrypoint_5(PlayerState*);
void _baduo_entrypoint_6(PlayerState*);
extern void _baduo_entrypoint_7(PlayerState *self, s32);
void _baduo_entrypoint_8(PlayerState* self, f32* arg1);
void _baduo_entrypoint_10(PlayerState *, s32);
void _baduo_entrypoint_11(PlayerState *, s32);
extern void _baduo_entrypoint_12(PlayerState *self);
void _baduo_entrypoint_13(PlayerState*);
void _baduo_entrypoint_14(PlayerState *, f32 *);
void _baduo_entrypoint_15(PlayerState *, f32 *);
void _baduo_entrypoint_16(PlayerState*);
void _baduo_entrypoint_17(PlayerState *, f32 *);
void _baduo_entrypoint_18(PlayerState *, f32 *);
void _baduo_entrypoint_19(PlayerState *);
void _baduo_entrypoint_21(PlayerState*);

#endif // __BA_DUO_H__
