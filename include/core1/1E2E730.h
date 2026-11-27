#ifndef __CORE1_1E2E730_H__
#define __CORE1_1E2E730_H__

#include "common.h"
#include "core1/1E2A0E0.h"
#include "core1/1E39740.h"
#include "core1/1E3C9C0.h"
#include "core1/1E3CA10.h"
#include "core1/1E3D9B0.h"
#include "core1/1E3DAA0.h"
#include "core2/1EAED30.h"
#include "core2/1EAF950.h"
#include "core2/1EC2350.h"
#include "core2/1ED4E30.h"
#include "core1/1E2F380.h"
#include "core1/1E39CE0.h"

void musicInstruments_init(void);
void musicTrack_load(s32, s32);
void musicTrack_release(s32);
void musicTrack_releaseAll(void);
void musicSlot_stopAll(void);
void func_800174C0(u8, s32);
u16 gcMusic_getDefaultVolumeForTrack(s32);
int musicSlot_hasStopped(s32);
SeqPlayer* musicSlot_getCSeqp(s32);

#endif // __CORE1_1E2E730_H__
