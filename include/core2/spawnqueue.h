#ifndef __CORE2_SPAWNQUEUE_H__
#define __CORE2_SPAWNQUEUE_H__

#include "common.h"
#include "core2/actorspawn.h"
#include "core2/map/gsworld.h"
#include "core2/actor_array.h"
#include "gc/collectDLL.h"
#include "memory.h"
#include "core1/1E35920.h"
#include "core1/heap.h"
#include "core2/gccube.h"
#include "core2/actorplayer.h"
#include "co/sectionstor.h"
#include "su/baddietaxi.h"

typedef struct {
    /* 0x00 */ void (*func)();
    /* 0x04 */ s32 arg[6];
    /* 0x1C */ s32 argc;
} BaddieQueuedCall;

typedef struct {
    /* 0x00 */ BaddieQueuedCall *calls; // room for 22
    /* 0x04 */ u8 count;
    /* 0x05 */ u8 unk5;
} BaddieCallQueue;

void func_800A5BE0(void);
void func_800A5C04(void);
void func_800A5C28(void);
void func_800A5C94(void);
void func_800A5CC4(void);
void func_800A5CF0(s32);
void func_800A5CFC(void);
void func_800A5D1C(void);
BaddieCallQueue* func_800A5D60(void);
void func_800A5D6C(void);

#endif
