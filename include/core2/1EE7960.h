#ifndef __CORE2_1EE7960_H__
#define __CORE2_1EE7960_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/1E8A670.h"
#include "core2/1E8CC00.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "gl/packvtx.h"

struct ModelRenderState;

void func_8010E070(void);
void func_8010E204(struct ModelRenderState *, s32, f32 *);
void func_8010E2C4(struct ModelRenderState *, s32, Unk800B3310*, f32 *);
void func_8010E334(void);
void func_8010E358(void);
void func_8010E390(void);
Unk800B3310* func_8010E3B8(void);
void func_8010E3C4(MtxF*, s32*, f32*);
void func_8010E4C4(MtxF*, s32*, s32);
void func_8010E7F4(void);

#endif
