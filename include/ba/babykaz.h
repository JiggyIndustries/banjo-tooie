#ifndef __BA_BABYKAZ_H__
#define __BA_BABYKAZ_H__

#include "ba/playerstate.h"
#include <ultra64.h>
#include "common.h"
#include "player.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/stick.h"
#include "ba/timer.h"
#include "core2/playerutils.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "core2/bs/storedState.h"
#include "ba/stepfx.h"
#include "core2/map/cutscene_triggers.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/gc/dialog.h"

typedef struct ba_babykaz_s {
    u8 unk0;
    u8 unk1;
    // u8 pad2[0x2];
    f32 unk4;
} BaBabyKaz;

void _bababykaz_entrypoint_1(PlayerState*);
void _bababykaz_entrypoint_2(PlayerState*);
s32 _bababykaz_entrypoint_3(PlayerState*);
s32 _bababykaz_entrypoint_4(PlayerState*);
s32 _bababykaz_entrypoint_5(PlayerState*);
void _bababykaz_entrypoint_6(PlayerState*);
void _bababykaz_entrypoint_7(PlayerState*, s32);
void _bababykaz_entrypoint_8(PlayerState*);
void _bababykaz_entrypoint_9(PlayerState*);
void _bababykaz_entrypoint_10(PlayerState*, s32);
void _bababykaz_entrypoint_11(PlayerState*);
void _bababykaz_entrypoint_13(PlayerState*);

s32 _bababykaz_entrypoint_12(PlayerState *);
void _bababykaz_entrypoint_14(PlayerState *);
s32 bababykaz_entrypoint_0(void);
void bababykaz_entrypoint_1(PlayerState *self);
void bababykaz_entrypoint_2(PlayerState *self);
s32 bababykaz_entrypoint_3(PlayerState *self);
s32 bababykaz_entrypoint_4(PlayerState *self);
s32 bababykaz_entrypoint_5(PlayerState *self);
void bababykaz_entrypoint_6(PlayerState *self);
void bababykaz_entrypoint_7(PlayerState *self, s32 arg1);
void bababykaz_entrypoint_8(PlayerState *self);
void bababykaz_entrypoint_9(PlayerState *self);
void bababykaz_entrypoint_10(PlayerState *self, s32 arg1);
void bababykaz_entrypoint_11(PlayerState *self);
s32 bababykaz_entrypoint_12(PlayerState *self);
void bababykaz_entrypoint_13(PlayerState *self);
void bababykaz_entrypoint_14(PlayerState *self);
#endif // __BA_BABYKAZ_H__
