#ifndef __GC_COLLECT_DLL_H__
#define __GC_COLLECT_DLL_H__

#include "common.h"
#include "props.h"
#include "memory.h"
#include "collectableTypes.h"

#include "gc/gamefix.h"
#include "gl/reflight.h"

#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC3810.h"

#include "core2/1EC8070.h"

#include "core2/1EE27C0.h"
#include "core2/1EE1510.h"

struct Cube;



void gccollectDll_entrypoint_0(CollectableId);
void gccollectDll_entrypoint_1(void);
void _gccollectDll_entrypoint_2(void);
void _gccollectDll_entrypoint_3(void);
void _gccollectDll_entrypoint_4(void);
void _gccollectDll_entrypoint_5(void);
void *_gccollectDll_entrypoint_6(s32 *, s32 *);
void *_gccollectDll_entrypoint_7(s16*, s32*);
void _gccollectDll_entrypoint_8(struct Cube *);

s16 *func_808003E0_gccollectDll(s32*, s32*);
void func_808005BC_gccollectDll(u32, Prop*);
s16 *func_80800660_gccollectDll(s16*, s32*);
void func_808007D8_gccollectDll(Prop*);
#endif
