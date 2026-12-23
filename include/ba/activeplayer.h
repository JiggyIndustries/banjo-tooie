#ifndef __BA_ACTIVEPLAYER_H__
#define __BA_ACTIVEPLAYER_H__

#include "common.h"
#include "transformations.h"
#include "core2/character.h"
#include "core2/anctrl.h"

struct Unk8010FB34;

void func_8008F8B0(void);
void func_8008F8D8(s32);
void func_8008F904(s32 (*)(), ActorMarker *);
void func_8008F938(s32);
void func_8008F964(f32*);
void func_8008F990(void *, f32);
void func_8008F9F8(f32*, f32);
s32 func_8008FA2C(s32, s32);
s32 func_8008FA60(s32, s32);
void func_8008FA94(f32[3], f32[3]);
void func_8008FAC8(f32[3], f32, f32, f32);
s32 func_8008FB10(f32*, f32, f32, f32);
s32 func_8008FB58(f32[3], f32, f32);
void activePlayer_decrementCurrentHealth(void);
void func_8008FBE0(u32 a0);
s32 activePlayer_getCurrentHealth(void);
s32 activePlayer_getMaxHealth(void);
void activePlayer_incrementCurrentHealth(void);
void func_8008FC70(s32);
void func_8008FC9C(s32);
s32 func_8008FCC8(ActorMarker *);
s32 func_8008FCF4(ActorMarker *);
AnimCtrl* func_8008FD20(void);
TransformationId activePlayer_getTransformation(void);
s32 activePlayer_getTransformationBit(void);
s32 activePlayer_getFloorProperties(void);
ActorMarker* activePlayer_getHeldMarker(void);
s32 activePlayer_getHeldProp(void);
void activePlayer_getCoords(f32*);
void func_8008FE94(s32, f32*);
f32 func_8008FEF0(void);
s32 func_8008FF18(void);
void activePlayer_getRotation(f32*);
s32 func_8008FF6C(void);
s32 func_8008FF94(void);
void activePlayer_get_velocity_vec3f(f32*);
struct Unk8010FB34 *func_8008FFE8(void);
f32 activePlayer_getYaw(void);
void func_80090038(Prop *, ActorMarker*);
s32 func_80090080(void);
void func_800900D0(PropId);
s32 func_80090128(void);
s32 func_80090150(void);
//Does the current character match given transformation
s32 activePlayer_includedInTransformMask(s32); 
s32 func_800901CC(f32*, f32);
s32 func_80090200(void);
s32 activePlayer_isStable(void);
s32 func_80090270(void);
s32 func_80090298(void);
s32 func_800902E4(f32*, f32, PropId, Actor**);
void func_8009032C(s32);
void func_80090358(f32*, f32, void*, ActorMarker *);
s32 func_800903D0(f32[3]);
s32 func_800903F8(f32*, f32, f32);
void func_80090434(s32);
void func_80090494(s32, f32[3]);
void func_800904C8(s32);
void func_800904F4(s32, ActorMarker*);
s32 func_8009055C(s32, s32);
void func_80090590(s32, f32*);
void func_80090658(s32);
void func_80090684(s32);
void func_800906B0(f32 *);
void activePlayer_setRotation(f32[3]);
void func_80090708(s32);
void func_80090734(s32, f32[3]);
void func_80090768(void*);
void func_80090794(f32*);
void func_800907C0(f32[3]);
void func_800907EC(TransformationId);
s32 func_80090818(void);
void func_80090840(f32 *);
void func_8009086C(s32);
#endif
