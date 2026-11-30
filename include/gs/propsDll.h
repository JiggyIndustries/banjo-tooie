#ifndef __GS_PROPS_DLL_H__
#define __GS_PROPS_DLL_H__

#include "common.h"
#include "core2/gccube.h"
#include "core2/gc/bound.h"
#include "core2/cubeprop.h"
#include "core2/ml.h"
#include "core2/1EDC7B0.h"
#include "core2/actorspawn.h"
#include "memory.h"
#include "gs/propmarker.h"

struct PropPropRecord;
struct Cube;

void _gspropsDll_entrypoint_0(struct Cube *, Prop**, s32*);
void _gspropsDll_entrypoint_1(Prop**, s32);
void _gspropsDll_entrypoint_2(struct Cube *, s32);
void _gspropsDll_entrypoint_3(Prop*);
void _gspropsDll_entrypoint_4(struct PropPropRecord *);

#endif