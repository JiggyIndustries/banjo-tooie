#ifndef __NC_BA_FLY_H__
#define __NC_BA_FLY_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"

#include "core1/1E2B200.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEBA50.h"
#include "core2/1EEC090.h"
#include "core2/1EEEC40.h"
#include "core2/1EEEF00.h"
#include "core2/1EEF790.h"

// ncbafly_entrypoint_1
void ncbafly_entrypoint_2(DynCam *arg0);
void func_808000A4_ncbafly(DynCam*, f32*);
// ncbafly_entrypoint_3
void ncbafly_entrypoint_4(DynCam*, f32, f32, f32);
void _ncbafly_entrypoint_4(DynCam*, f32, f32, f32);
void ncbafly_entrypoint_5(); // callers pass a second argument it doesn't take
void _ncbafly_entrypoint_5(DynCam *, s32);

#endif
