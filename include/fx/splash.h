#ifndef __FX_SPLASH_H__
#define __FX_SPLASH_H__

#include "common.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "fx/ripple.h"

struct Emitter;

struct Emitter *fxsplash_entrypoint_2(f32*, f32);

void _fxsplash_entrypoint_0(Emitter *, f32*);
void _fxsplash_entrypoint_1(f32*);
struct Emitter *_fxsplash_entrypoint_2(f32*, f32);

#endif
