#ifndef __CORE2_1EF01E0_H__
#define __CORE2_1EF01E0_H__

#include "common.h"

typedef struct HuftEntry_s {
    /* 0x00 */ u8 e;
    /* 0x01 */ u8 b;
    /* 0x04 */ union {
        u16 n;
        struct HuftEntry_s* t;
    } v;
} HuftEntry;

void func_801168F0(void);

#endif
