#ifndef __BS_BEE_H__
#define __BS_BEE_H__

#include <ultra64.h>

#include "common.h"

#include "ba/playerstate.h"
#include "ba/flag.h"
#include "ba/roll.h"
#include "ba/stick.h"

#include "ba/model.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "core2/bs/statemachine.h"

// Code
void _bsbee_entrypoint_0(PlayerState *);
void bsbee_entrypoint_0(PlayerState*);
void bsbee_entrypoint_1(PlayerState*);
void _bsbee_entrypoint_2(PlayerState*);

#endif // __BS_BEE_H__
