#ifndef __CH_HANDCART_H__
#define __CH_HANDCART_H__

#include "common.h"
#include "maps.h"

#include "core1/trig.h"

#include "core1/joy.h"

#include "core2/model/modelRender.h"

#include "ba/activeplayer.h"
#include "core2/bs/storedState.h"
#include "core2/1E7E9A0.h"

#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"

#include "core2/collectable.h"
#include "core2/asset.h"
#include "core2/time.h"

#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/anim/boneoverride.h"

#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"

#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actor_array.h"

#include "core2/actorevent.h"
#include "core2/actordraw.h"

#include "core2/actoranim.h"
#include "core2/actorrotation.h"

#include "core2/actormodel.h"

#include "core2/actorspline.h"
#include "core2/actorlist.h"

#include "core2/actorspawn.h"
#include "core2/actorplayer.h"
#include "core2/gc/dialog.h"
#include "core2/sprite/render.h"

#include "ca/pod.h"

#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gc/level.h"
#include "gc/goto.h"
#include "gc/introtext.h"

#include "gl/cutDll.h"
#include "gl/splinefind.h"

#include "su/deflect.h"
#include "su/baddieaudioquick.h"
#include "su/expression.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"
#include "su/splinet.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
}HandcartActorData;


typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
}unk80804D84;


typedef struct {
    u16 unk0;
    u16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC[0xB4][0x3];
    u8 unk87C[0x78];
    u8 unk8F4;
    u8 unk8F5;
    u8 unk8F6;
    u8 unk8F7;
    u8 unk8F8;
    u8 unk8F9;
    u8 unk8FA;
    u8 unk8FB;
    f32 unk8FC;
    f32 unk900;
    f32 unk904;
    f32 unk908;
    f32 rewardSpawn[3]; //0x90C Reward Spawn Location
    f32 unk918;
    f32 unk91C;
    f32 unk920;
    u8 unk924;
    u8 unk925;
    u8 unk926;
    u8 unk927;
    f32 unk928[3];
    f32 unk934[3];
} HandcartMemory;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u16 unkC;
    u8 unkE;
    u8 RaceState; //The state the race is in 0 = Default, 1 = Racing, 2 = Won
    u8 unk10[0x14];
    u8 unk24;
    u8 unk25[0x62];
    f32 CameraPosition[3]; //0x38
    f32 CameraRotation[3];
    f32 CameraZoom;
    u16 unk72;
    u8 unk74[0x86];
    u8 unkFA;
    u8 unkFB[0x5];
    u8 unk100;
} CanaryMaryMemory;

typedef struct {
    f32 unk0[4];
    s16 unk10;
    s16 unk12;
}unk80804B84;

s32 func_80800000_chhandcart(void);
s32 func_80800090_chhandcart(void);
void func_808000B4_chhandcart(Actor* arg0);
s32 func_80800194_chhandcart(Actor* arg0);
void func_808002B8_chhandcart(Actor*, s32);
void func_80800528_chhandcart(Actor*);
void func_808007F0_chhandcart(Actor* arg0);
void func_80800998_chhandcart(Actor*, u32, u32, Unk80132ED0*);
void func_80800B00_chhandcart(Actor*);
void func_80800CD0_chhandcart(Actor*);
void func_80800FA0_chhandcart(Actor*, s32);
void func_80801290_chhandcart(Actor*);
void func_808014D8_chhandcart(Actor*, u32);
f32 func_8080115C_chhandcart(f32* arg0, f32 arg1);
void func_80801638_chhandcart(Actor*, s32);
f32 func_8080169C_chhandcart(Actor*, u32, f32*);
void func_80801850_chhandcart(Actor*);
void func_80801CBC_chhandcart(Actor*);
void func_80801FFC_chhandcart(Actor*);
void func_80802394_chhandcart(Actor*);
void func_808023B4_chhandcart(Actor* arg0, u32 arg1, u32 arg2);
void func_80802400_chhandcart(Actor*, s32);
void func_80802CE8_chhandcart(Actor*, s32);
void func_808031D0_chhandcart(Actor* arg0, s32 arg1);

f32 _chhandcart_entrypoint_1(Unk80132ED0 *marker);

#endif
