#ifndef __BA_FALLDAMAGE_H__
#define __BA_FALLDAMAGE_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"
#include "bs/state.h"
#include "ba/playerposition.h"
#include "core2/bs/statemachine.h"
#include "core2/cheat.h"
#include "ba/playerapi.h"
#include "player.h"

typedef struct {
    s16 height;
    u8 damage;
    u8 state;
} unkStruct80095388;

// Code
s32 bafalldamage_getStructSize(void);
s32 __bafalldamage_lookup(s32*, s32, unkStruct80095388*, s32);
s32 __bafalldamage_get_damage(PlayerState*, s32*, s32);
void __bafalldamage_update(PlayerState*);
s32 bafalldamage_get_damage(PlayerState*, s32*);
f32 bafalldamage_get_distance_fallen(PlayerState*);
s32 bafalldamage_get_state(PlayerState *);
void bafalldamage_set_state(PlayerState*, s32);
void bafalldamage_init(PlayerState*);
void bafalldamage_update(PlayerState*);
void bafalldamage_start(PlayerState *);

#endif // __BA_FALLDAMAGE_H__
