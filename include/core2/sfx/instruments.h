#ifndef __CORE2_SFX_INSTRUMENTS_H__
#define __CORE2_SFX_INSTRUMENTS_H__

#include "common.h"
#include "core1/audio_manager.h"
#include "core1/n_audio/audio_soundplayer.h"
#include "core2/1EC2350.h"

struct SndState;
struct struct46s;

void func_800DC380(void);
void func_800DC3D4(s32, f32, u16, u8, u8, struct struct46s *);
void func_800DC42C(struct SndState *, f32);
void func_800DC454(struct SndState *, u16);
void func_800DC48C(struct SndState *, s32);
void func_800DC4B0(struct SndState *, s32);
void func_800DC4D4(struct SndState *);
s32 func_800DC548(s32, s32);

#endif
