#ifndef __SU_EGG_MOVE_H__
#define __SU_EGG_MOVE_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED4440.h"
#include "core2/1ED8C80.h"
#include "core2/1EDFED0.h"

struct CollisionTri;

void _sueggmove_entrypoint_0(Unk80132ED0*, Unk80132ED0*);
Unk80132ED0* _sueggmove_entrypoint_1(Unk80132ED0*);
s32 _sueggmove_entrypoint_2(Unk80132ED0*);
void _sueggmove_entrypoint_4(Actor *);
void _sueggmove_entrypoint_5(Actor*, s32);
void _sueggmove_entrypoint_6(Actor*, f32, f32);
void _sueggmove_entrypoint_7(Actor*, f32*);
void _sueggmove_entrypoint_9(Actor *);
void sueggmove_entrypoint_8(Actor*, s32);
struct CollisionTri *_sueggmove_entrypoint_10(f32 *, f32 *);

#endif
