#ifndef __CORE2_1EDDC40_H__
#define __CORE2_1EDDC40_H__

#include "common.h"
#include "freelist.h"
#include "core2/1E83B90.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA0210.h"
#include "core2/1EAD060.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECBCC0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE7080.h"

typedef struct {
    /* 0x00 */ s8 unk0[3];
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4[3][3];
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18[3][4];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 unk28;
} Unk801043D8;

void func_80104350(void);
void func_80104378(void);
void func_801043A0(void);
Unk801043D8* func_801043D8(Actor*);
Unk801043D8* func_80104410(Actor*);
void func_80104460(Actor*);
void func_80104504(Actor*);
int func_80104544(Actor*);
void func_80104580(Actor*);
void func_801045AC(Actor*, f32*, f32*, s32);
s32 func_80104668(Actor*, f32*, f32*, f32*, f32*);
f32 func_8010473C(Actor*, f32*);
void func_80104780(Actor*);
void func_8010486C(Unk801043D8*, f32*);
void func_801048E4(Unk801043D8*, f32*);
void func_80104958(Unk801043D8*);
void func_801049B4(Unk801043D8*, f32*, s32*);
void func_80104D80(s32*, s32);
void func_80104E24(s32*, s32*);
s32 func_80104E78(Actor*);
void func_80104F2C(Actor*, s32, s32);
s32 func_80105010(Actor*);
s32 func_80105138(Actor*, f32*, f32, f32, f32*);
s32 func_8010518C(Actor*);
s32 func_801051C8(Actor*, f32*);
s32 func_80105230(Actor*, f32*);
void func_80105390(s32*, s32*);
s32 func_801053D4(Actor*);

#endif
