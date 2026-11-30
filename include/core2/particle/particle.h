#ifndef __CORE2_PARTICLE_PARTICLE_H__
#define __CORE2_PARTICLE_PARTICLE_H__

#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x6];
    /* 0x06 */ s16 unk6[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8 pad20[0xC];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u8 pad2E[0x2];
    /* 0x30 */ s16 unk30;
    /* 0x32 */ u8 pad32[0x6];
    /* 0x38 */ u16 pad38_8 : 8;
    /* 0x38 */ u16 unk38_7 : 1;
    /* 0x38 */ u16 pad38_0 : 7;
    /* 0x3A */ u8 pad3A[0x2];
} unkStruct800BA198Entry;

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s16 unk20[3];
    /* 0x26 */ s16 unk26[3];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
    /* 0x38 */ u16 unk38 : 8;
    /* 0x38 */ u16 active : 1;
    /* 0x38 */ u16 low : 7;
} Particle;

typedef struct Emitter {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 pad6[0x1];
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ s16 unkC[3];
    /* 0x12 */ s16 unk12[3];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s16 unk28[3];
    /* 0x2E */ s16 unk2E[3];
    /* 0x34 */ s16 unk34[3];
    /* 0x3A */ s16 unk3A[3];
    /* 0x40 */ s16 unk40[3];
    /* 0x46 */ s16 unk46[3];
    /* 0x4C */ s16 unk4C[3];
    /* 0x52 */ u8 unk52;
    /* 0x53 */ u8 unk53;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ f32 unk60[3];
    /* 0x6C */ f32 unk6C[3];
    /* 0x78 */ f32 unk78;
    /* 0x7C */ f32 unk7C;
    /* 0x80 */ u8 unk80[4];
    /* 0x84 */ s16 unk84;
    /* 0x86 */ s16 unk86;
    /* 0x88 */ struct IdWater *unk88;
    /* 0x8C */ Particle *unk8C;
    /* 0x90 */ Particle *unk90;
    /* 0x94 */ Particle *unk94;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ s16 unkA2;
    /* 0xA4 */ s16 unkA4;
    /* 0xA6 */ u8 padA6[0x2];
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ s16 unkAA;
    /* 0xAC */ s16 unkAC;
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ f32 unkB0;
    /* 0xB4 */ f32 unkB4;
    /* 0xB8 */ f32 unkB8;
    /* 0xBC */ s32 unkBC;
    /* 0xC0 */ void (*unkC0)(struct Emitter *, f32 *);
    /* 0xC4 */ s16 unkC4[3];
    /* 0xCA */ s16 unkCA[3];
    /* 0xD0 */ f32 unkD0;
} Emitter;

#include "core2/particle/particleupdate.h"
#include "core2/ml.h"
#include "assets.h"

struct IdWater;

void func_800B9B50(Emitter *, Particle *);
s32 func_800BA198(Emitter *);
void func_800BA1D0(Emitter *, f32*, f32*, s32);
void func_800BA22C(Emitter *, s32);
int func_800BA28C(Emitter*);
Emitter *func_800BA2C4(Emitter*);
Emitter* func_800BA2E8(s32);
void func_800BA3FC(Emitter *, AssetId);
void func_800BA450(Emitter *, s16, s16, s16, s16, s16, s16);
void func_800BA4B0(Emitter *, s32);
void func_800BA4D0(Emitter*, s16);
void func_800BA544(Emitter*, void (*)(Emitter *, f32 *));
void func_800BA568(Emitter*, s16);
void func_800BA594(Emitter*, f32, f32);
void func_800BA5A8(Emitter *, s32);
void func_800BA5B0(Emitter*, s32, s32);
void func_800BA5BC(Emitter*, f32, f32);
void func_800BA5D0(Emitter *, s16);
void func_800BA610(Emitter *, s16, s16);
void func_800BA660(Emitter*, struct IdWater *, s16);
void func_800BA670(Emitter*, s32);
void func_800BA6B0(Emitter *, s16, s16, s16, s16, s16, s16);
void func_800BA714(Emitter*, s16, s16);
void func_800BA730(Emitter*, s16, s16, s16, s16);
void func_800BA75C(Emitter *, f32*);
void func_800BA77C(Emitter *, s16, s16, s16);
void func_800BA7C4(Emitter*, f32, f32);
void func_800BA7FC(Emitter*, f32, f32);
void func_800BA834(Emitter*, s16, s16, s16, s16, s16, s16);
void func_800BA8F8(Emitter*, f32, f32);
void func_800BA930(Emitter*, s16, s16, s16, s16, s16, s16);
void func_800BA994(Emitter*, s16, s16, s16, s16, s16, s16);
void func_800BAA60(Emitter*, f32*, s16, s16);
void func_800BAB60(Emitter *, u8*);
void func_800BAB80(Emitter *, u8 *); 
void func_800BABA0(Emitter*, f32);
Emitter *func_800BABB8(Emitter *, f32[3], f32[3], f32, s16*);
Emitter *func_800BBCB8(f32[3], f32[3], f32, s32, s16*);

#endif // __CORE2_PARTICLE_PARTICLE_H__
