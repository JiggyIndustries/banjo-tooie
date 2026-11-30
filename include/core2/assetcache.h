#ifndef __CORE2_ASSETCACHE_H__
#define __CORE2_ASSETCACHE_H__

#include "common.h"
#include "core1/display_list.h"
#include "core2/inflate.h"
#include "gl/dbDll.h"

struct ModelBin;

s32 func_800D56C4(void*);
struct ModelBin *func_800D5804(struct ModelBin *, s32);
void func_800D58AC(void);
void func_800D58CC(void);
s32 func_800D58FC(s32);
s32 func_800D5944(void);
s32 func_800D5950(s32 id);
s32 func_800D59C0(s32);
u32 func_800D5A6C(s32 id);
void func_800D5B24(void);
void *func_800D5B34(s32);
void func_800D5D70(void);
s32 func_800D5DB8(s32 id);
void func_800D5E54(struct ModelBin *);
void func_800D5E74(void);
s32 func_800D5E94(struct ModelBin *);
s32 func_800D5EB4(s32, struct ModelBin *, s32);
void func_800D5FDC(s32);

#endif
