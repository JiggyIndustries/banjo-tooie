#ifndef __BA_FPCONTROL_H__
#define __BA_FPCONTROL_H__

#include "ba/playerstate.h"
#include "player.h"
#include "core1/trig.h"
#include "core2/playerutils.h"
#include "ba/activeplayer.h"
#include "ba/model.h"
#include "ba/interrupt.h"
#include "core2/pitch.h"
#include "ba/lookat.h"
#include "core2/bs/statemachine.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/1E7E9A0.h"
#include "core2/viewsettings.h"
#include "core2/abilityprogress.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/sfxchannel.h"
#include "core2/nc/dynamicCamera.h"
#include "ba/drone.h"
#include "ba/egg/aim.h"
#include "ba/egg/cursor.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/drone/look.h"
#include "nc/ba/1p.h"
#include "pl/camera.h"

typedef struct ba_fpctrl_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x18 */ f32 unk18;
} BaFpCtrl;

s32 bafpctrl_entrypoint_0(void);
// func_80800008_bafpctrl
// func_808000DC_bafpctrl
// func_80800114_bafpctrl
// func_8080022C_bafpctrl
// func_808002A4_bafpctrl
// func_808003BC_bafpctrl
// func_80800424_bafpctrl
// func_808005FC_bafpctrl
// func_8080064C_bafpctrl
// func_80800704_bafpctrl
// func_80800880_bafpctrl
// func_808008CC_bafpctrl
// func_80800904_bafpctrl
// func_80800970_bafpctrl
s32 _bafpctrl_entrypoint_1(PlayerState*);
s32 _bafpctrl_entrypoint_2(PlayerState*);
f32 bafpctrl_entrypoint_3(PlayerState*);
f32 _bafpctrl_entrypoint_3(PlayerState*);
s32 bafpctrl_entrypoint_4(PlayerState*);
s32 _bafpctrl_entrypoint_4(PlayerState *self);
s32 _bafpctrl_entrypoint_5(PlayerState *self);
s32 bafpctrl_entrypoint_6(PlayerState*);
s32 _bafpctrl_entrypoint_6(PlayerState*);
void _bafpctrl_entrypoint_7(PlayerState*);
void _bafpctrl_entrypoint_8(PlayerState*);
void bafpctrl_entrypoint_9(PlayerState*, s32);
void _bafpctrl_entrypoint_9(PlayerState *self, s32);
void bafpctrl_entrypoint_10(PlayerState*, s32);
void _bafpctrl_entrypoint_10(PlayerState *self, s32);
void _bafpctrl_entrypoint_11(PlayerState *self, s32, s32);
void _bafpctrl_entrypoint_12(PlayerState *, f32 *);
// bafpctrl_entrypoint_12
void bafpctrl_entrypoint_13(PlayerState*, s32);
void _bafpctrl_entrypoint_13(PlayerState*, s32);
void bafpctrl_entrypoint_14(PlayerState*, s32);
void _bafpctrl_entrypoint_14(PlayerState *self, s32);
// func_80800E30_bafpctrl
void _bafpctrl_entrypoint_15(PlayerState*); 
void _bafpctrl_entrypoint_16(PlayerState*, s32);
void _bafpctrl_entrypoint_17(PlayerState *self);
void _bafpctrl_entrypoint_18(PlayerState*, s32);
void _bafpctrl_entrypoint_19(PlayerState*);

#endif // __BA_FPCONTROL_H__
