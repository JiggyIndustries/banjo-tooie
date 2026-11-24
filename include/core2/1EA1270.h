#ifndef __CORE2_1EA1270_H__
#define __CORE2_1EA1270_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "gl/introsyncDll.h"
#include "ml/spline.h"

typedef struct Unk800C7A68 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 pad5[0xC - 0x5];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[0x14 - 0x10];
    /* 0x14 */ f32 unk14[][3];
} Unk800C7A68;

void (*func_800C7980(Unk800C7A68*))(f32, s32, f32[][3], f32[3]);
void (*func_800C79EC(Unk800C7A68 *))(f32, s32, f32[][3], f32[3]);
void func_800C7A58(void);
void func_800C7A60(void);
void func_800C7A68(Unk800C7A68*, f32, f32[3]);
f32 func_800C7AE4(Unk800C7A68*, f32, f32);
f32 func_800C7B28(Unk800C7A68*, f32, f32, s32);
f32 func_800C7B7C(Unk800C7A68 *, f32, f32, f32);
f32 func_800C7BCC(Unk800C7A68*, f32[3]);
f32 func_800C7E28(Unk800C7A68*);
f32 func_800C7FD4(Unk800C7A68 *, f32, f32);
f32 func_800C8070(Unk800C7A68*, f32, f32, s32*);
void func_800C810C(Unk800C7A68 *, f32, f32[3], f32[3]);
f32 func_800C8198(Unk800C7A68*, f32[3], f32, f32, f32);
f32 func_800C82CC(Unk800C7A68 *, f32[3]);
void func_800C84A4(Unk800C7A68*, s32);

#endif
