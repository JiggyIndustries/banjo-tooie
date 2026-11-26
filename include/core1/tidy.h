#ifndef __CORE1_TIDY_H__
#define __CORE1_TIDY_H__

#include "common.h"

void defragthread_init(void);
void defragthread_free(void);
s32 func_80013474(void);
void defragthread_resume(void);
void defragthread_pause(void);
void defragthread_setPriority(OSPri pri);

#endif
