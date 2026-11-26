#ifndef __CORE2_1ED9D70_H__
#define __CORE2_1ED9D70_H__

#include "common.h"
#include "core2/1EAF950.h"
#include "gl/packvtx.h"

struct ModelBin;
struct GlPackVtx;

void* func_80100480(s32, s32);
void func_8010052C(void);
void func_80100534(void);
void func_80100610(void);
void func_80100670(void);
struct VertexList *func_80100A74(s16, s32);
struct GlPackVtx *func_80100AC4(s16);
void func_80100B3C(void);
void func_80100B4C(void);
void func_80100C74(void);
s16 func_80100D24(struct ModelBin *, s32, s32, s32, s32, s32*);
void func_80100E18(s16);
void func_80100F0C(s16, void*);

#endif
