#ifndef __CORE2_1E6EC70_H__
#define __CORE2_1E6EC70_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"
#include "bs/state.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1EAD6C0.h"
#include "core2/1ECD170.h"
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

#endif // __CORE2_1E6EC70_H__
