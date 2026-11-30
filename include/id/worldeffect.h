#ifndef __ID_WORLDEFFECT_H__
#define __ID_WORLDEFFECT_H__

#include "common.h"
#include "core2/meshtween.h"

struct GlIdMake;

// An effect the world holds: unk6 is its kind and unk8 the state of that kind.
// A world effect slot: the model's GlIdMake, a kind, the mesh id and the kind's state inline (unk8).
typedef struct {
    /* 0x00 */ struct GlIdMake *unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8[sizeof(unkStruct800ECD60)]; // the largest state, 0xA0 on the N64
} unkStruct800EE530;

#endif
