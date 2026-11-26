#ifndef __SU_BADDIE_ROUTE_DLL_H__
#define __SU_BADDIE_ROUTE_DLL_H__

#include "common.h"

typedef struct {
    /* 0x0 */ s16 position[3];
    /* 0x6 */ u16 flags;
    /* 0x8 */ Unk80132ED0 *marker;
} RouteResult;

void _subaddierouteDll_entrypoint_0(void);
void _subaddierouteDll_entrypoint_1(Actor*);
void _subaddierouteDll_entrypoint_3(Actor*, RouteResult *, f32*);
s32 _subaddierouteDll_entrypoint_4(Actor*);
void _subaddierouteDll_entrypoint_5(Actor*, RouteResult *, s32, f32, f32, f32);
s32 _subaddierouteDll_entrypoint_6(Actor*, RouteResult *, u32, s32, f32, s32, s32);
s32 _subaddierouteDll_entrypoint_7(Actor*, RouteResult *, f32, f32, f32, s32);
#endif
