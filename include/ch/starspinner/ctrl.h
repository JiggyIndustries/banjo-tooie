#ifndef __CH_STARSPINNER_CTRL_H__
#define __CH_STARSPINNER_CTRL_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core1/1E2F380.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECBCC0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "ch/powerhut.h"
#include "gl/cutDll.h"
#include "gl/id.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"

void chstarspinnerctrl_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);
void _chstarspinnerctrl_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);
s32 chstarspinnerctrl_entrypoint_3(Actor* this, f32 position[3]);
s32 _chstarspinnerctrl_entrypoint_3(Actor* this, f32 position[3]);
s32 chstarspinnerctrl_entrypoint_4(Actor* this, f32 position[3], s32 light);
s32 _chstarspinnerctrl_entrypoint_4(Actor* this, f32 position[3], s32 light);

#endif
