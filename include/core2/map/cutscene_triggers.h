#ifndef __CORE2_MAP_CUTSCENE_TRIGGERS_H__
#define __CORE2_MAP_CUTSCENE_TRIGGERS_H__

#include "common.h"
#include "core2/sfx/source.h"
#include "core1/init.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"

#include "gc/goto.h"
#include "gc/cubesearch.h"

typedef struct {
    u8 unk0;
    s8 unk1;
} D_8012760C_unk;

typedef struct Struct_8011A8A0 {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ Prop* prop;
    /* 0x08 */ void (*unk8)(struct Struct_8011A8A0*);
    /* 0x0C */ void (*unkC)(struct Struct_8011A8A0*);
    /* 0x10 */ void (*unk10)(struct Struct_8011A8A0*);
} Struct_8011A8A0;

f32 func_800C71B0(Struct_8011A8A0*, f32);
void func_800C73A4(void);
void func_800C7494(void);
void func_800C7500(void);
void func_800C7574(s32, s32);
s32 func_800C75A0(s32);
void func_800C75E8(void);
void func_800C7618(s32, s32);
void func_800C76E8(void);
void func_800C775C(void);
void func_800C77DC(s32);
void func_800C78CC(u32);
void func_800C7900(void);
#endif // __CORE2_MAP_CUTSCENE_TRIGGERS_H__
