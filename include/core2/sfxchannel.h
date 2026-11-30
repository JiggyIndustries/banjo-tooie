#ifndef __CORE2_SFXCHANNEL_H__
#define __CORE2_SFXCHANNEL_H__

#include "common.h"
#include "core1/init.h"
#include "core2/sfx/source.h"
#include "core2/abilityprogress.h"

typedef struct {
    /* 0x0 */ u8 id;
    /* 0x4 */ s32 time;
} Unk80136F90;

void func_8010D790(void);
void func_8010D7EC(void);
void func_8010D89C(void);
s32 func_8010D930(s32, s32, f32*, s16*);
void func_8010DA30(Unk80136F90*);
Unk80136F90* func_8010DA70(s32);

#endif
