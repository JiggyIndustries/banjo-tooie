#ifndef __BA_FLAMELINE__
#define __BA_FLAMELINE__


#include <ultra64.h>
#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E68670.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/rand.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "ba/playerstate.h"

typedef struct ba_flameline_s {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ Emitter *unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x24 */ s32 unk24;
} BaFlameline;

s32 baflameline_entrypoint_0(void);
void _baflameline_entrypoint_1(PlayerState*);
// func_80800184_baflameline
void _baflameline_entrypoint_2(PlayerState*);
void _baflameline_entrypoint_3(PlayerState*);
void _baflameline_entrypoint_4(PlayerState*, f32[3]);
void _baflameline_entrypoint_5(PlayerState*, f32[3]);
void _baflameline_entrypoint_6(PlayerState*, f32);
void _baflameline_entrypoint_7(PlayerState*);

#endif // __BA_FLAMELINE__
