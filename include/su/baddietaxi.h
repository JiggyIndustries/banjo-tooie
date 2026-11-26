#ifndef __SU_BADDIE_TAXI_H__
#define __SU_BADDIE_TAXI_H__

#include "common.h"

struct TaxiCallbacks;

// A passenger's flight (func_8010410C).
typedef struct TaxiFlight {
    /* 0x00 */ f32 start[3];
    /* 0x0C */ f32 target[3];
    /* 0x18 */ f32 scale;
    /* 0x1C */ f32 timer;
    /* 0x20 */ s16 unk20;
} TaxiFlight;

void _subaddietaxi_entrypoint_0(Actor*, s32, f32*, s32);
s32 _subaddietaxi_entrypoint_1(Actor*, s32);
s32 _subaddietaxi_entrypoint_2(Actor*, s32);
void _subaddietaxi_entrypoint_3(void);
void _subaddietaxi_entrypoint_4(void);
s32 _subaddietaxi_entrypoint_5(Actor*, s32);
void _subaddietaxi_entrypoint_7(Unk80132ED0 *);
void _subaddietaxi_entrypoint_9(Actor*, s32);
void _subaddietaxi_entrypoint_10(Actor*, s32, s32);
s32 _subaddietaxi_entrypoint_11(Actor*, s32);
s32 _subaddietaxi_entrypoint_12(Actor*, s32);
s32 _subaddietaxi_entrypoint_13(Actor*, s32, struct TaxiCallbacks *(*)(void), s32);
void _subaddietaxi_entrypoint_14(Actor*, s32);
s32 _subaddietaxi_entrypoint_15(Actor*, s32);
void _subaddietaxi_entrypoint_16(s32, Vec3f, f32, s32);

#endif
