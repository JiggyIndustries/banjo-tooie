#ifndef __BA_PLAYERPOSITION_H__
#define __BA_PLAYERPOSITION_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "core2/ml.h"


s32 func_8009C030(void);

//Clear Position History
void func_8009C038(PlayerState*);

void func_8009C08C(PlayerState*);
void func_8009C0BC(PlayerState*, f32*);

//Set Player Coordinates
void player_setCoords(PlayerState*, f32[3]);

//Set Player Vertical
void player_setCoordVertical(PlayerState*, f32);

//Get_Player_Coordinates
void player_getCoords(PlayerState *, f32[3]);

//Get Player Vertical Coordinate
f32 player_getCoordVertical(PlayerState*);

void player_getPrevCoords(PlayerState*, f32[3]);

//Get Older Player Coordinates
void player_getOlderCoords(PlayerState*, f32*);

//Add Vertical to Player
void player_addVertical(PlayerState*, f32);
void func_8009C1CC(PlayerState*, f32*);
void func_8009C1F8(PlayerState *, f32[3]);

//Decay Position To Storage
void player_oldCoordsToStorage(PlayerState*);
void func_8009C25C(PlayerState*);

#endif // __BA_PLAYERPOSITION_H__
