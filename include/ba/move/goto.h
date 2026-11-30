#ifndef __BA_MOVE_GOTO_H__
#define __BA_MOVE_GOTO_H__

#include "common.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/playerposition.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"

extern void _bamovegoto_entrypoint_0(PlayerState *self);
extern void _bamovegoto_entrypoint_1(PlayerState *self);
extern f32 _bamovegoto_entrypoint_3(PlayerState*);
extern s32 _bamovegoto_entrypoint_4(PlayerState *self);
extern void _bamovegoto_entrypoint_5(PlayerState*);
extern void _bamovegoto_entrypoint_6(PlayerState*);
extern void _bamovegoto_entrypoint_7(PlayerState *self, f32);
extern void _bamovegoto_entrypoint_8(PlayerState*, f32);
extern void _bamovegoto_entrypoint_9(PlayerState*, s32);
extern void _bamovegoto_entrypoint_10(PlayerState*, s32);
extern void _bamovegoto_entrypoint_11(PlayerState*, f32 (*)(PlayerState*, f32), void (*)(PlayerState*, f32[3], f32));
extern void _bamovegoto_entrypoint_12(PlayerState *self, f32 *);
extern void _bamovegoto_entrypoint_13(PlayerState *self);
void _bamovegoto_entrypoint_14(PlayerState*);
#endif // __BA_MOVE_GOTO_H__
