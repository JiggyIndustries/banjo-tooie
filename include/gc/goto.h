#ifndef __GC_GOTO_H__
#define __GC_GOTO_H__

#include "common.h"
#include "maps.h"
#include "pl/camera.h"
#include "gc/cubesearch.h"
#include "core1/joy.h"
#include "ba/activeplayer.h"
#include "core2/health.h"
#include "core2/gameloop.h"
#include "core2/flags_bitfield.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/character.h"

#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "gs/propctrl.h"
#include "su/templeboss.h"

typedef struct
{
    /* 0x0 */ u8 unk0;
    /* 0x4 */ s32 unk4;
} UNKD_801275C0;

void _gcgoto_entrypoint_0(MapId*, s32*);
void gcgoto_entrypoint_0(MapId *, s32*);
void _gcgoto_entrypoint_1(u32, u32);
void _gcgoto_entrypoint_2(MapId, s32, s32);
void _gcgoto_entrypoint_3(Prop *, MapId, s32);
void gcgoto_entrypoint_4(s32, s32, f32, f32, s32);
void _gcgoto_entrypoint_5(s32, s32, f32);
void _gcgoto_entrypoint_8(Prop *, Unk80132ED0 *);
void _gcgoto_entrypoint_12(void);
void _gcgoto_entrypoint_13(void);
void _gcgoto_entrypoint_14(s32);
void gcgoto_entrypoint_14(s32);
s32 _gcgoto_entrypoint_15(void);
void func_808003D0_gcgoto(Prop *, s32);

#endif
