#ifndef __CORE2_1EDED00_H__
#define __CORE2_1EDED00_H__

#include "common.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"
#include "core2/1EAF950.h"
#include "core2/1EBE020.h"
#include "core2/1ED8C80.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "gl/id.h"

struct IdFlasha;

struct GlIdMake;

typedef struct Unk80105494 {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 pad1[0x1];
    /* 0x02 */ s16 pad2_11 : 5;
    /* 0x02 */ s16 unk2_1 : 10;
    /* 0x02 */ u16 unk2_0 : 1;
    /* 0x04 */ u8 pad4[0xC - 0x4];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u32 unk18_31 : 1;
    /* 0x18 */ u32 unk18_30 : 1;
    /* 0x18 */ u32 pad18_0 : 30;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u32 pad24_16 : 16;
    /* 0x24 */ u32 unk24_15 : 1;
    /* 0x24 */ u32 unk24_14 : 1;
    /* 0x24 */ u32 unk24_13 : 1;
    /* 0x24 */ u32 unk24_9 : 4;
    /* 0x24 */ u32 unk24_6 : 3;
    /* 0x24 */ u32 unk24_5 : 1;
    /* 0x24 */ u32 pad24_0 : 5;
    /* 0x28 */ u32 unk28_29 : 3;
    /* 0x28 */ u32 pad28_26 : 3;
    /* 0x28 */ u32 unk28_18 : 8;
    /* 0x28 */ u32 pad28_16 : 2;
    /* 0x28 */ u32 unk28_7 : 9;
    /* 0x28 */ u32 unk28_6 : 1;
    /* 0x28 */ u32 unk28_0 : 6;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ u32 unk40_23 : 9;
    /* 0x40 */ u32 unk40_14 : 9;
    /* 0x40 */ u32 unk40_5 : 9;
    /* 0x40 */ u32 pad40_0 : 5;
    /* 0x44 */ u32 unk44_31 : 1;
    /* 0x44 */ u32 unk44_29 : 2;
    /* 0x44 */ u32 unk44_20 : 9;
    /* 0x44 */ u32 pad44_0 : 20;
} Unk80105494;

typedef struct {
    /* 0x00 */ struct GlIdMake* unk0;
    /* 0x04 */ Vector* unk4;
} Unk80136ED0Entry;

typedef struct {
    /* 0x00 */ struct GlIdMake* unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8[0xA0];
} Unk80106320;

void func_80105410(void);
void func_80105438(void);
void func_8010545C(void);
Unk80105494 *func_80105494(Actor*);
s32 func_801054D4(Actor*);
Unk80105494* func_8010556C(Actor*);
void func_80105634(Actor*);
s32 func_8010568C(Actor*, s32);
void func_801056EC(Actor*, f32);
void func_8010573C(Actor*, f32);
void func_80105834(Actor*);
void func_80105854(Actor*);
void func_8010588C(Actor *);
void func_801058C4(Actor*, s32, f32, u32);
s32 func_80105998(Actor*, f32); 
s32 func_80105A5C(Actor*);
void func_80105A9C(Actor*, f32);
void func_80105BAC(Actor*);
void func_80105C20(void);
void func_80105C48(void);
void func_80105CD0(void);
f32 func_80105AE8(Actor*);
void func_80105BE0(Actor *, s32);
void func_80105DFC(Actor*);
void func_801060E4(s16);
void func_80106138(Actor*);
void func_801061D8(Actor*);
Unk80132ED0 *func_80106314(void);
Unk80106320* func_80106320(Actor*, s32, s32, s32, s32);
Unk80136ED0Entry* func_801063C0(Actor*);
void func_801063EC(s16, struct GlIdMake*);
void func_8010647C(Actor*, struct GlIdMake *);
void *func_8010649C(Actor *, s32);
struct IdFlasha *func_80106520(s32);
struct GlIdMake *func_801065A4(Actor *);

#endif
