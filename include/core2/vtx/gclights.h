#ifndef __CORE2_VTX_GCLIGHTS_H__
#define __CORE2_VTX_GCLIGHTS_H__

#include "common.h"
#include "memory.h"
#include "gc/transitionDll.h"
#include "core2/ml.h"
#include "core2/mlmtxf.h"
#include "core2/sfx/source.h"
#include "core2/anctrl.h"
#include "core2/1E7EAB0.h"
#include "ba/activeplayer.h"
#include "ba/playerstate.h"
#include "su/baddiedialog.h"

#include "vector.h"
#include "gc/lightsDll.h"
#include "core2/1E7EDB0.h"
#include "core2/gc/transition.h"

struct file_s;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} unkStruct800C84B0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 padD[3];
    f32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 unk19;
    u8 pad1A[2];
} unkStruct800C85A0;

typedef struct {
    /* 0x00 */ Vector* unk0;
    /* 0x04 */ s32 unk4[3];
    /* 0x10 */ s32 unk10[3];
    /* 0x1C */ s32 unk1C[3];
    /* 0x28 */ f32 unk28[3];
} UnkD_8012AB00;

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
} unkStruct800C9B30;

s32 func_800C84B0(s32);
s32 func_800C8760(s32, s32);
s32 func_800C878C(s32, s32, s32);
void func_800C87B8(s32*);
void func_800C87DC(s32*);
void func_800C8800(s32, f32*);
void func_800C883C(s32, f32*);
void func_800C8898(s32, f32*);
void func_800C8900(s32, s32*);
void func_800C8960(s32*, f32*);
u8 func_800C89A8(s32);
u8 func_800C89D8(s32);
void func_800C8A08(void);
s32 light_createNew(void);
void func_800C8B84(s32);
s32 func_800C8C18(void);
void func_800C8C90(s32*);
void light_setPosition(s32, f32[3]);
void func_800C8D4C(s32, f32*);
void func_800C8E54(s32, f32, f32);
void light_setColors(s32, s32[3]);
void func_800C8F08(s32*, f32*);
void func_800C8F64(s32, s32);
void func_800C8FB0(s32, u32, u32, u32);
void func_800C8FE0(s32, s32);
s32 func_800C9044(s32);
void func_800C90AC(void);
void func_800C90D0(void);
void func_800C90F4(struct file_s *);
Vector** func_800C911C(void);
s32 func_800C9128(f32 *);
extern u8 D_8012AB54;

#endif // __CORE2_VTX_GCLIGHTS_H__
