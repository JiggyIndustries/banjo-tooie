#ifndef __CORE2_INFLATE_H__
#define __CORE2_INFLATE_H__

#include <common.h>
#include "ba/anim.h"
#include "ba/key.h"
#include "core1/heap.h"
#include "core2/inventory.h"
#include "core2/actorlist.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"
#include "core2/romhuft.h"
#include "core2/rominflate_asm.h"

struct ModelBin;

s32 func_800E4730(s32);
s32 func_800E488C(s32);
s32 func_800E4AF0(s32);
void func_800E4B1C(s32);
struct ModelBin *func_800E4BF4(s32);
void func_800E4C7C(void);
void func_800E4CE8(void);
void func_800E692C(void);
struct ModelBin *func_800E6950(s32, s32, struct ModelBin *);
s32 func_800E6A00(void);

#endif
