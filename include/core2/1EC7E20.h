#ifndef __CORE2_1EC7E20_H__
#define __CORE2_1EC7E20_H__

#include "common.h"
#include "memory.h"
#include "vector.h"
#include "id/bounce.h"

struct GlIdMake;

typedef struct {
    struct GlIdMake *unk0;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8[0xA8 - 0x8]; // the data of its type
} unkStruct800EE530;

void func_800EE55C(IdBounceData *);
struct GlIdMake *func_800EE5D8(struct GlIdMake *);
void func_800EE718(void);
void func_800EE748(void);

#endif