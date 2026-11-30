#ifndef __SU_MOLE__
#define __SU_MOLE__

#include "common.h"

#include "core2/sfx/source.h"
#include "core2/huditem.h"

#include "gl/cutDll.h"
#include "ca/pod.h"
#include "ch/bounce.h"
#include "ch/molehill.h"
#include "ch/appearfx.h"

#include "ch/introtext.h"
#include "ch/baddiesetup.h"

#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "su/baddiefind.h"

#include "su/baddiedialog.h"
#include "su/baddieDll.h"

#include "nc/poddialog.h"
#include "gs/propctrl.h"

#include "core2/gc/dialog.h"
#include "core2/abilityprogress.h"
#include "core2/collectable.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/actorevent.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorlayer.h"
#include "core2/actorplayer.h"

typedef struct {
	f32 unk0[3];
	f32 unkC;
	f32 unk10;
	f32 unk14;
	f32 unk18;
	f32 unk1C;
}MoleActorData;

typedef struct {
	AllowedTransformation charactersAllowed;
	u16 CannotAffordDialog;
	s16 MoveTutorialDialog;
	u16 AlreadyLearnedDialog;
	s8 AbilityToLearn;
	u8 unk11;
	u16 price;
	u8 titleToShow;
	u8 unkF;
} MoveData;
void _sumole_entrypoint_0(Actor*, s32);
s32 _sumole_entrypoint_1(Actor *, s32, u32, s32);
void sumole_entrypoint_2(Actor*, s32);
s32 _sumole_eventHandler(Actor*, s32, s32, MoveData*);
void _sumole_entrypoint_4(Actor*, MoveData*);
s32 _sumole_entrypoint_17(Actor *, s16, s32, s32);
void _sumole_entrypoint_19(Actor *, s32);
s32 sumole_entrypoint_5(Actor*, AllowedTransformation, s32, s32); 
void sumole_entrypoint_7(Actor*);
s32 sumole_entrypoint_8(Actor*, s32);
void sumole_entrypoint_9(Actor*);
s32 sumole_entrypoint_10(Actor*, s32);
void sumole_entrypoint_11(Actor*);
s32 sumole_entrypoint_12(Actor*);
void sumole_entrypoint_13(Actor*);
s32 sumole_entrypoint_14(Actor*);
s32 sumole_entrypoint_15(Actor*, s32, s32);
void sumole_entrypoint_16(Actor*, s32);
void sumole_entrypoint_18(Actor*, f32);
void sumole_entrypoint_19(Actor*, s32);
s32 sumole_entrypoint_20(Actor*, s32, s32);
#endif
