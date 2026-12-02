#ifndef __CORE2_SFX_SOURCE_H__
#define __CORE2_SFX_SOURCE_H__

#include "common.h"
#include "core2/theme.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/gc/dialog.h"
#include "core2/time.h"
#include "ba/playerstate.h"

#include "core2/sfx/instruments.h"
#include "core2/rand.h"
#include "core2/nc/camera_nodemanager.h"
#include "pl/su.h"

struct SndState;

typedef void (*unkFunc800C3CE8)(u8, s32);

typedef struct {
    f32 position[3];
    f32 fade_inner_radius_sqr;
    f32 fade_outer_radius_sqr;
    f32 unk14; // pan, 64 = center
    s16 unk18; // volume at and beyond the outer radius
    s8 unk1A; // smooth the pan when set
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    s32 unk20;
    s32 unk24;
    f32 unk28; // pitch ramp rate
    f32 unk2C; // pitch target, or the range minimum
    f32 unk30; // pitch random walk step
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    s16 unk4C;
    s16 unk4E;
    f32 unk50;
    f32 unk54;
    s16 sfx_uid;
    // BK: sample_rate
    s16 volume;
    s16 unk5C;
    s16 unk5E;
    u8 unk60; // fx mix
    u8 unk61;
    u8 unk62;
    u8 unk63;
    unkFunc800C3CE8 callback;
    s32 unk68;
    f32 unk6C; // pitch
    f32 unk70; // volume factor while the listener is above water
    f32 unk74; // volume factor while the listener is under water
    u8 busy;
    u8 unk79; // voice slot, 1-based
    u32 unk7A_13 : 3; // end behavior: 1 free when done, 2 callback, 3 keep
    u32 unk7A_10 : 3; // state: 0 idle, 1 playing, 2 stopped, 3 finished
    u32 unk7A_6 : 4; // pitch mode
    u32 unk7B_5 : 1;
    u32 unk7B_4 : 1;
    u32 unk7B_3 : 1;
    u32 unk7B_2 : 1;
    u32 unk7B_1 : 1;
    u32 unk7B_0 : 1;
    u16 flags;
} SfxSource;

typedef struct struct46s {
    struct SndState *unk0;
    s32 unk4;
} struct46s;

typedef struct {
    f32 unk0;
    s16 unk4;
    s16 unk6;
} unkStructD_8012A990;

void func_800C1070(f32*, void*);
s32 func_800C1104(SfxSource*);
void sfxSource_setunk43_7(SfxSource*, s32);
void func_800C1210(SfxSource*, s32);
s32 func_800C122C(s32, s32, s32, s32);
void sfxsource_setFlag(SfxSource*, s32);
void sfxsource_clearFlag(SfxSource*, s32);
s32 sfxsource_isFlagSet(SfxSource*, s32);
s32 sfxsource_isFlagCleared(SfxSource*, s32);
SfxSource* sfxsource_at(u8);
struct46s* func_800C1430(s32);
struct SndState *func_800C1448(s32);
u8 sfxsource_getNewIndex(void);
void func_800C1568(s32);
s32 func_800C15BC(void);
void sfxsource_free(u8);
void func_800C16F8(SfxSource*, s32);
void func_800C1860(SfxSource*);
void func_800C18C8(s32, s32, s32, s32, s32);
void func_800C191C(s32, s32);
void func_800C1950(s32, f32);
void func_800C1984(s32, s32, s32);
s32 func_800C19E4(SfxSource*, s32);
void func_800C1AA4(SfxSource*);
s32 func_800C1CCC(SfxSource*, s32);
s32 func_800C1D80(u8);
void func_800C2000(u8);
s32 func_800C269C(u8);
void func_800C2718(void);
void func_800C2840(SfxId, f32, s32, s32, s32);
void func_800C28D8(void);
void func_800C2900(void);
void func_800C2A08(void);
void func_800C2A5C(s32 arg0, s32 arg1);
void func_800C2A68(void);
void func_800C2A90(void);
void func_800C2AB8(void);
void func_800C2B80(void);
void func_800C2C4C(u8 id);
u8 sfxsource_createSfxsourceAndReturnIndex(void);
void func_800C2E40(u8);
s32 sfxsource_freeSfxsourceByIndex(u8 id);
void sfxsource_setSfxId(u8 id, SfxId);
void sfxsource_setVolume(u8 id, s32);
void func_800C30B8(u8, s32, f32*, f32, f32);
void func_800C316C(u8, s32, s32, f32);
void sfxsource_setPitch(u8 id, f32);
void func_800C3224(u8, f32, f32, f32);
void func_800C32C4(u8 id, s32);
void sfxSource_setunk43_7ByIndex(u8 id, s32);
void func_800C334C(u8 id, s32);
void sfxSource_setCallbackByIndex(u8 id, unkFunc800C3CE8 arg1, s32 arg2);
void func_800C33DC(u8 id, s32);
void func_800C3418(u8 id, s32);
void func_800C34CC(u8 id, s32);
void sfxsource_set_fade_distances(u8, f32, f32);
void sfxsource_set_position(u8, f32 *);
void func_800C368C(u8 id, s32);
void func_800C36F4(u8 id, s32);
void func_800C3730(u8 id, f32, f32, f32);
void func_800C3798(u8 id, f32, f32);
// func_800C37E0
void func_800C37E0(u8 id, f32, f32, f32);
// func_800C3868
void func_800C3868(u8 id, f32, f32, f32, f32);
// sfxsource_getSfxId
s16 sfxSource_getVolume(u8);
f32 func_800C395C(u8);
s32 sfxSource_getunk43_7ByIndex(u8 id);
s32 func_800C39D0(SfxSource*);
void func_800C3A40(u8, f32, f32, f32);
void func_800C3AE0(u8 id, f32);
void func_800C3B8C(u8 id, s32);
void func_800C3BDC(u8 id);
void sfxSource_triggerCallbackByIndex(u8 id);
int func_800C3D78(u8);
s32 sfxsource_isPlaying(SfxId);
void func_800C3EB8(SfxId);
void func_800C3F48(u32);
void gcsfx_playWithPitch(SfxId, f32, s32);
void func_800C3FF0(SfxId, f32, s32);
void sfx_play(SfxId, f32, s32, f32*, f32, f32, s32);
void func_800C4104(SfxId, f32, s32, f32*, f32, f32);
void sfx_playFadeShorthand(u32, f32*, u32);
void func_800C4208(SfxId, f32, s32, f32*, f32, f32);
void func_800C4244(SfxId, f32, u32, f32*, f32, f32);
void func_800C427C(void);
s32 sfx_isHeldUntilStopped(SfxId);
void func_800C4308(f32, f32);
void func_800C431C(u8 id, s32);
u8 sfxsource_runCommandList(u8, f32*, s16*);
void sfx_playCommandList(f32 *, s16 *);
void func_800C4B64(f32);
void func_800C4B70(s32);
void func_800C4B7C(SfxId);
s32 func_800CBBE0(s32);
s32 func_800CBC00(s32);
s32 func_800CCEF4(f32 *, s32 *, s32 *, s32, s32);
void viewport_getRotation_vec3f(f32 *);
void func_800EF7B0(f32 *, f32 *, f32, f32, f32);
s32 func_800A5490(void);
void func_800C3528(u8, s32);
u8 func_800C429C(SfxId, s32);
s32 character_getCount(void);
s32 func_800F5D18(s32);

#endif // __CORE2_SFX_SOURCE_H__