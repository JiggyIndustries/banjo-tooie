#ifndef __CORE2_ACTORRESPAWN_H__
#define __CORE2_ACTORRESPAWN_H__

#include "common.h"
#include "freelist.h"
#include "gc/cubesearch.h"
#include "su/baddievolume.h"

struct Unk80105494;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s16 unk4[3];
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u32 unkC_20 : 12;
    /* 0x0C */ u32 unkC_8 : 12;
    /* 0x0C */ u32 padC_0 : 8;
    /* 0x10 */ u8 pad10[0x2];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 pad16[0x2];
} Unk80136F00Entry;

typedef struct Unk80107388Entry {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
} Unk80107388Entry;

extern Unk80107388Entry D_80124550[];
extern Unk80107388Entry D_80124564[];

void func_80106DF0(void);
void func_80106E18(void);
void func_80106E50(void);
struct Unk80105494 *func_80106E88(Actor*);
void func_80106EE0(Actor*);
Unk80136F00Entry* func_80106F30(Actor*);
void func_80106F70(Actor*);
s32 func_80107070(Actor*, s32);
void func_80107200(Actor*);
s32 func_801072A8(Actor*);
s32 func_801072E4(Actor*);
struct Unk80105494 *func_80107320(Actor*);
Unk80107388Entry* func_80107388(Actor*);
void actorRespawn_setState(Actor*, s32);
s32 func_801073F8(Actor*, s32, s32);
void func_80107448(Actor*, Unk80136F00Entry*);
void func_8010754C(Actor*, Unk80136F00Entry*);
void func_801075E4(Actor*, Unk80136F00Entry*);
void func_80107750(Actor*, Unk80136F00Entry*);
s32 func_80107784(Actor*, Unk80136F00Entry*);
s32 func_80107858(Actor*, Unk80136F00Entry*);
s32 func_801078AC(Actor*, Unk80136F00Entry*);
s32 func_801078DC(Actor*, s16*);
f32 func_80107A80(void);
s32 func_80107B70(Actor*, f32[3]);
void func_80107BB0(void);
f32 func_80107C00(void);

#endif
