#ifndef __CORE2_1E66990_H__
#define __CORE2_1E66990_H__

#include <ultra64.h>

#include "common.h"
#include "overlays/ba/playerstate.h"

int player_canBeakBomb(PlayerState *);
int player_canFly(PlayerState *);
s32 player_canFullJump(PlayerState *);
int player_canSwap(PlayerState *);
s32 func_8008DE24(PlayerState *);
int func_8008DF18(PlayerState *);
s32 func_8008DD04(PlayerState *);
int func_8008DF8C(PlayerState *, s32);
int func_8008E0E8(PlayerState *);
s32 func_8008E124(PlayerState *);
s32 player_isSplitUp(PlayerState *);
s32 func_8008E260(PlayerState *);
int func_8008E39C(PlayerState *);
s32 player_wearingTurboTrainers(PlayerState *);
s32 player_wearingSpringyStep(void);


#endif // __CORE2_1E66990_H__
