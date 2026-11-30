#ifndef __CORE2_PARTICLE_PARTICLEEMITTERMANAGER_H__
#define __CORE2_PARTICLE_PARTICLEEMITTERMANAGER_H__

#include "common.h"
#include "fx/sparkle.h"
#include "core2/particle/particleupdate.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/time.h"

Emitter *pem_getEmitterByIndex(u8);
u8 pem_newEmitter(s32);
void pem_freeAll(void);
void pem_setAllInactive(void);
void pem_free(u8);
void pem_updateAll(void);
void pem_freeEmitters(void);
void pem_freeDependencies(void);
void pem_initDependencies(void);

#endif
