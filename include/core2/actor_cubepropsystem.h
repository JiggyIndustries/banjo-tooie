#ifndef __CORE2_ACTOR_CUBEPROPSYSTEM_H__
#define __CORE2_ACTOR_CUBEPROPSYSTEM_H__

#include "common.h"
#include "core2/cubeprop.h"
#include "core2/actormodel.h"
#include "core2/actorlayer.h"
#include "AssetStructs.h"
#include "ba/playerstate.h"
#include "core1/trig.h"
#include "core2/model/modelbin.h"
#include "core2/gccube.h"
#include "core2/hudtimer.h"
#include "core2/asset.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "core2/actorlist.h"
#include "memory.h"
#include "vector.h"

struct Cube;

void func_800EB3D0(Unk80132ED0_2*, s32, s16*);
void func_800EB51C(s32, GraphicsBuffers*);
void func_800EB5E0(struct Cube *, GraphicsBuffers *);
void func_800EB70C(void);
void func_800EB750(void);
void func_800EB800(void);
s32 func_800EB854(void);
void func_800EB860(s32 (*)(Prop *, Actor *), Actor *);
void func_800EB874(void);
void func_800EB880(s32[3], s32, s32);
void func_800EB8C0(struct Cube *);
s32 func_800EBB30(struct Cube **, Prop **);
void func_800EBB5C(void);
void func_800EBB6C(void);
void func_800EBB94(void);
void func_800EBC04(void);
void func_800EBD2C(Unk80132ED0*, s32*, s32);
void func_800EBE24(Unk80132ED0*);
Unk80132ED0* func_800EBED4(s32*, s32, MarkerId, s32);
Unk80132ED0* func_800EBF8C(f32[3], s32, MarkerId, s32);
Unk80132ED0* func_800EBFD4(f32[3], s32, MarkerId);
void func_800EBFF4(Unk80132ED0*);
void func_800EC030(Unk80132ED0*, s32*);
void func_800EC058(s32[3], Unk80132ED0*);
void func_800EC0EC(f32[3], Unk80132ED0*);
void func_800EC124(f32*, Unk80132ED0*, f32*);
void func_800EC340(Unk80132ED0*, s32);
void func_800EC358(Unk80132ED0*, struct Unk800CD6B4 *(*)(void));
void func_800EC360(Unk80132ED0*, s32);
void func_800EC368(Unk80132ED0*, s32);
void func_800EC370(Unk80132ED0*, s16[3]);
void func_800EC398(Unk80132ED0*, f32*);
CallbackTable* func_800EC3C4(Unk80132ED0*);
ImageStruct* func_800EC3E8(Unk80132ED0*);
f32 func_800EC708(Unk80132ED0*);
f32 func_800EC75C(struct Unk80132ED0 *, f32*);
void func_800EC7D4(Unk80132ED0*, GraphicsBuffers*);
int func_800EC800(Unk80132ED0*);
void func_800EC828(void);
s32 func_800EC854(void);
#endif
