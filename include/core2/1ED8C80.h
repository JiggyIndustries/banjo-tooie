#ifndef __CORE2_1ED8C80_H__
#define __CORE2_1ED8C80_H__

#include "common.h"
#include "su/baddiefade.h"
#include "core2/1EAF950.h"
#include "core2/1EBCFC0.h"
#include "core2/1EDC7B0.h"
#include "ch/bounce.h"
#include "core1/1E2B200.h"
#include "core1/1E32FE0.h"
#include "core2/1E97EF0.h"
#include "core2/1EB45C0.h"
#include "core2/1EB57A0.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDDA60.h"
#include "core2/1EDDC40.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE0310.h"
#include "core2/1EE06E0.h"
#include "core2/1EE1500.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE73D0.h"
#include "core2/anctrl.h"
#include "overlays.h"
#include "su/autobaddies.h"
#include "su/baddieaudioloop.h"
#include "su/baddiezone.h"

struct BaddieItem;

void func_800FF390(void);
void func_800FF44C(void);
void func_800FF4A4(Actor*);
void actorList_unloadAll(void);
void func_800FF62C(void);
void actorMarker_mark_delete(Unk80132ED0*);
void actor_mark_delete(Actor*);
void func_800FFB74(void);
void func_800FFBE4(void);
void func_800FFBEC(void);
void func_800FFC14(void);
void func_800FFC3C(void);
void func_800FFC90(void);
void func_800FFD10(s32);
void func_800FFDBC(void);
void func_800FFE08(void);
void* __actor_reallocAdditionalMem(Actor*, u32, u32);
void *actor_reallocAdditionalMem(Actor*, s32, u32);
void* actor_getAdditionalMem(Actor*, u32);
struct BaddieItem *actor_getOrAllocAdditionalMem(Actor*, s32, s32);
void func_80100120(Actor*);
void func_801002C0(void);

//Get ActorData for given actor
ActorData* actor_getActorData(Actor*);
int actor_shouldUpdate(Actor*, f32[3]);

#endif
