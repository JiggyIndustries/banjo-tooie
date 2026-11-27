#ifndef __CORE2_1E8EFC0_H__
#define __CORE2_1E8EFC0_H__

#include "common.h"
#include "fx/sparkle.h"
#include "core2/1E8DFA0.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"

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
