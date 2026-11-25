#ifndef __NC_BA_1P_H__
#define __NC_BA_1P_H__

#include "common.h"
#include "player.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEF790.h"
#include "pl/camera.h"

typedef struct nc_ba_1p_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 rotation[3];
    /* 0x18 */ f32 zoomedInPosition[3];
    /* 0x24 */ f32 zoomedInRotation[3];
    /* 0x30 */ f32 zoomedOutPosition[3];
    /* 0x3C */ f32 zoomedOutRotation[3];
    /* 0x48 */ f32 transitionTimer;
    /* 0x4C */ s32 state;
    /* 0x50 */ u8 unk50;
    /* 0x51 */ u8 unk51;
} NcBa1p;

void _ncba1p_entrypoint_2(PlayerState *);
void _ncba1p_entrypoint_3(PlayerState *, f32[3], f32[3]);
void ncba1p_entrypoint_3(PlayerState*, f32[3], f32[3]);
void _ncba1p_entrypoint_4(PlayerState*, s32);
void _ncba1p_entrypoint_5(PlayerState *, s32);
void ncba1p_entrypoint_5(PlayerState*, s32);
extern void _ncba1p_entrypoint_6(PlayerState *self, f32[3]);
extern void _ncba1p_entrypoint_7(PlayerState *self, f32[3]);
void _ncba1p_entrypoint_8(PlayerState*, f32*);
extern s32 _ncba1p_entrypoint_10(PlayerState* self);
f32 _ncba1p_entrypoint_11(PlayerState*);
void _ncba1p_entrypoint_12(PlayerState*, f32);
void _ncba1p_entrypoint_13(PlayerState *, f32[3], f32[3]);

#endif // __NC_BA_1P_H__
