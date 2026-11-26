#ifndef __GC_MAP_DLL_H__
#define __GC_MAP_DLL_H__

#include "common.h"

struct MapSects;

void _gcmapDll_entrypoint_1(struct MapSects *);
void _gcmapDll_entrypoint_3(struct MapSects *);
void _gcmapDll_entrypoint_4(struct MapSects *);
s32 _gcmapDll_entrypoint_5(void);
void _gcmapDll_entrypoint_6(struct MapSects *, s32);

#endif
