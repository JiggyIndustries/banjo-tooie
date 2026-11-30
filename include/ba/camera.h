#ifndef __BA_CAMERA_H__
#define __BA_CAMERA_H__

#include <ultra64.h>

#include "core2/nc/dynamicCamera.h"
#include "ba/floorregion.h"
#include "core2/1E82660.h"
#include "core2/nc/camera_nodemanager.h"
#include "core2/view.h"
#include "core2/nc/camera_distance.h"
#include "ba/stepfx.h"
#include "ba/playerapi.h"
#include "ba/sfx.h"
#include "core2/nc/camdistance.h"
#include "core2/1E7F3A0.h"
#include "core2/bs/list.h"
#include "core2/nc/cameranodelist.h"
#include "core2/float_asm.h"
#include "ba/timer.h"
#include "nc/ba/dolly.h"
#include "nc/ba/fixpos.h"
#include "nc/ba/spiral.h"
#include "nc/ba/spline.h"
#include "ca/dbfunc.h"

struct DynCam;
struct Unk8010FB34;

void func_800A3B78(PlayerState*, s32);
void func_800A3BA8(PlayerState*, s32);
void func_800A3D78(PlayerState*, s32, s32);
void func_800A3DB8(PlayerState*, s32, s32, s32, s32);
void func_800A3EC8(PlayerState*, s32);
void func_800A3F14(PlayerState*, s32);
void func_800A4030(PlayerState*);
void func_800A4074(PlayerState*, s32);
void func_800A4160(PlayerState*);
void func_800A4168(PlayerState*);
void func_800A4190(PlayerState*);
s32 func_800A4338(PlayerState* arg0);
s32 func_800A4878(PlayerState*);
s32 func_800A4978(PlayerState*);
void func_800A4A74(PlayerState*);
void func_800A4AD0(PlayerState*);
void func_800A4B08(PlayerState*);
View *func_800A4C48(PlayerState*);
s32 func_800A4C68(PlayerState*);
struct Unk8010FB34 *func_800A4C88(PlayerState*);
struct DynCam *func_800A4CA8(PlayerState *);
void func_800A4CE8(PlayerState*, f32*);
s32 func_800A4D40(PlayerState*);
void func_800A4D6C(PlayerState*, f32, f32);
void func_800A4DA4(PlayerState *, s32);
void func_800A4DFC(PlayerState *, s32);
void func_800A4E30(PlayerState *);
void func_800A4E74(PlayerState *);
void func_800A4E94(PlayerState*);
void func_800A4EC8(PlayerState*);
void func_800A5004(PlayerState *);
void func_800A5044(PlayerState *);
View *func_800A5090(PlayerState *);
void func_800A509C(PlayerState *);

#endif // __BA_CAMERA_H__
