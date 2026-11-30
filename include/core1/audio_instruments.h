#ifndef __CORE1_AUDIO_INSTRUMENTS_H__
#define __CORE1_AUDIO_INSTRUMENTS_H__

#include "common.h"
#include "core1/audio_manager.h"
#include "core1/n_audio/oscillator.h"
#include "core1/n_audio/n_cspstop.h"
#include "core1/n_audio/n_csq.h"
#include "core1/n_audio/n_cspsetseq.h"
#include "core1/n_audio/n_cspsetfxmix.h"
#include "core2/assetcache.h"
#include "core2/asset.h"
#include "core2/1EC2350.h"
#include "core2/musicplayer.h"
#include "core1/bamotor.h"
#include "core1/n_audio/n_csplayer.h"

void musicInstruments_init(void);
void musicTrack_load(s32, s32);
void musicTrack_release(s32);
void musicTrack_releaseAll(void);
void musicSlot_stopAll(void);
void func_800174C0(u8, s32);
u16 gcMusic_getDefaultVolumeForTrack(s32);
int musicSlot_hasStopped(s32);
SeqPlayer* musicSlot_getCSeqp(s32);

#endif // __CORE1_AUDIO_INSTRUMENTS_H__
