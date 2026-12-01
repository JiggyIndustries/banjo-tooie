#ifndef __SU_SUBGAME__
#define __SU_SUBGAME__
#include "common.h"
#include "core2/1E82660.h"
#include "core2/hudtimer.h"
#include "core2/gamestate.h"
#include "core2/flags_bitfield.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/actorplayer.h"
#include "core2/nc/camera_nodemanager.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "nc/pod.h"
#include "su/baddiemarker.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} unkSubGameStruct;

typedef struct {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x08 */ f32 unk8[4];
} SubGame;

void _susubgame_entrypoint_0(Actor*, SubGame *, s32);
s32 _susubgame_entrypoint_2(Actor*, SubGame *);
s32 _susubgame_entrypoint_3(Actor*, SubGame*, s32, s32);
s32 _susubgame_entrypoint_4(Actor*, SubGame*);
void _susubgame_entrypoint_5(Actor*, SubGame*, s32, s32, s32);
void _susubgame_entrypoint_6(Actor*, SubGame*, s32, s32, Unk80132ED0*);
void _susubgame_entrypoint_8(Actor*, SubGame*, s32, s32, Unk80132ED0*);
s32 _susubgame_entrypoint_9(void);
s32 _susubgame_entrypoint_10(Actor *, s32, PropId, s32);
void _susubgame_entrypoint_11(s32);
void _susubgame_entrypoint_12(SubGame*, f32*);

void susubgame_entrypoint_5(Actor*, SubGame*, s32, s32, s32);
void susubgame_entrypoint_12(SubGame*, f32*);
#endif
