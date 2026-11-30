#ifndef __CORE2_HEALTH_H__
#define __CORE2_HEALTH_H__

#include "common.h"

#include <ultra64.h>

#include "ba/playerstate.h"
#include "ba/timer.h"
#include "gc/sectionDll.h"
#include "ba/activeplayer.h"
#include "core2/bs/storedState.h"
#include "core2/health.h"
#include "ba/stepfx.h"
#include "core2/vtx/gclights.h"
#include "core2/hudtimer.h"
#include "core2/huditem.h"
#include "core2/gamestate.h"
#include "core2/cheat.h"
#include "core2/transformation.h"
#include "core2/flags_bitfield.h"
#include "core2/character.h"
#include "core2/deathmatchhealth.h"
#include "core2/musicplayer.h"

void player_setCurrentHealth(PlayerState *, s32);
void func_800A1240(TransformationId);
void player_updateHealthHud(s32);
void func_800A1364(void);
void func_800A13A0(void);
void func_800A13B0(s32);
void func_800A1450(void);
void func_800A1618(s32);
void func_800A1624(s32);
void func_800A1658(s32);
void func_800A1694(void);
u8 func_800A16A4(void);
void func_800A16BC(s32);
void func_800A16F4(PlayerState*);
void func_800A18C8(PlayerState *, s32);
s32 player_getCurrentHealth(PlayerState *);
s32 player_getMaxHealth(PlayerState*);
void player_affectCurrentHealth(PlayerState *, s32);
void func_800A18E8(PlayerState*);
#endif // __CORE2_HEALTH_H__
