#ifndef __CORE1_INIT_H__
#define __CORE1_INIT_H__

#include "common.h"
#include "core2/assetcache.h"
#include "core1/audio_manager.h"
#include "core2/spawnqueue.h"
#include "core2/vtx/gclights.h"
#include "threads.h"
#include "overlays.h"
#include "core1/crc.h"
#include "core1/heap.h"
#include "core1/vimgr.h"
#include "core1/joy.h"
#include "core1/bamotor.h"
#include "core1/display_list.h"
#include "core1/rarezip.h"
#include "core1/1E35920.h"
#include "core1/heaparea.h"
#include "core2/gameloop.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/inflate.h"
#include "core2/romhuft.h"
#include "co/section.h"
#include "gc/statusDll.h"
#include "core1/overlay.h"

void core1_main(s32); 
void func_8001207C(void);
void mainLoop_setState(s32);
s32 globalTimer_getTimeMasked(s32);
s32 globalTimer_getTime(void);
void globalTimer_reset(void);
void func_800121D0(void);
void func_800123BC(void);
void mainLoop(void);
void mainLoop_requestState(s32);
s32 mainLoop_getState(void);
void setBootMap(s32);
void mainThread_create(void);
OSThread *mainThread_get(void);


extern s32 sMainLoopState;
typedef struct {
    /* 0x0000 */ u8 pad0[0x400];
    /* 0x0400 */ s32 unk400; // with unk404, an overflow marker
    /* 0x0404 */ s32 unk404;
    /* 0x0408 */ u8 pad408[0x1FF8];
} MainThreadStack;

extern MainThreadStack sMainThreadStack;
extern s32 gGlobalTimer;
extern s32 sRamSize;
extern u64 D_800459D8;
extern u8 core2_VRAM[]; // core2 start
extern u8 core2_VRAM_END[]; // core2 end
extern u8 core2_ROM_START[]; // core2 decompressed rom start
extern u8 core2_ROM_END[]; // core2 decompressed rom end
extern u8 core2_TEXT_START[]; // core2 text start
extern u8 core2_TEXT_END[]; // core2 text end
extern u8 core2_RODATA_START[]; // core2 rodata start
extern u8 core2_DATA_START[];
extern u8 core2_DATA_END[]; // core2 data end
extern u8 core2_RODATA_END[];
extern u8 core2_BSS_START[]; // core2 bss start
extern u8 core2_BSS_END[]; // core2 bss end


#endif // __CORE1_INIT_H__
