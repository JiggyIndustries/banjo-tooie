#ifndef __CORE2_MINIGAMERECORDS_H__
#define __CORE2_MINIGAMERECORDS_H__

#include "common.h"
#include "memory.h"
#include "records.h"
#include "core2/gamestate.h"
#include "core2/flags_bitfield.h"

s16* minigameRecords_getPtr(s32);
void minigameRecords_clear(void);
s32 minigameRecords_submit(s32, s32, s32);
s32 minigameRecords_get(s32);
s32 minigameRecords_getSaveSize(void);
void minigameRecords_load(u8 *, u32);
void minigameRecords_save(u8 *);
void minigameRecords_getReplaySizeAndPtr(s32*, u8 **);
#endif
