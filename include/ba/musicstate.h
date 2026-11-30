#ifndef __BA_MUSICSTATE_H__
#define __BA_MUSICSTATE_H__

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

s32 func_800C75A0(s32);
void func_800C75E8(void);
void func_800C7618(s32, s32);
void func_800C76E8(void);
void func_800C775C(void);
void func_800C77DC(s32);
void func_800C78CC(u32);
void func_800C7900(void);
#endif // __BA_MUSICSTATE_H__
