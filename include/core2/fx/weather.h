#ifndef __CORE2_FX_WEATHER_H__
#define __CORE2_FX_WEATHER_H__

#include "common.h"
#include "core2/sprite/render.h"
#include "core2/1E8A640.h"
#include "core2/particle/particleemittermanager.h"
#include "core2/font.h"
#include "core2/asset.h"
#include "core2/rand.h"
#include "core2/string.h"
#include "fx/leaves.h"
#include "fx/rain.h"
#include "vector.h"
#include "core2/fx/weather_snow.h"
#include "core2/renderstate.h"

struct FxLeaves;
struct FxRain;

void func_800B7BB0(void);
struct FxLeaves *func_800B7C10(void);
struct FxRain *func_800B7C54(void);
struct FxRain *func_800B7C98(void);
void func_800B7CA4(void);
void func_800B7CC4(void);
void func_800B7D14(void);
void func_800B7D28(void);
void func_800B7DC8(void);
void func_800B7E38(void);

#endif // __CORE2_FX_WEATHER_H__
