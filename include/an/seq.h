#ifndef __AN_SEQ_H__
#define __AN_SEQ_H__

#include "common.h"
#include "types.h"
#include "vector.h"

#include "core2/anctrl.h"

void _anseq_entrypoint_0(s16*);
void _anseq_entrypoint_2(s16*, f32, void (*)(), s32, s32);
void _anseq_entrypoint_3(s16*, f32, void (*)(), s32, s32, s32);
void _anseq_entrypoint_5(s16);
s16 _anseq_entrypoint_6(void);
void _anseq_entrypoint_7(s16 *, s32);
void _anseq_entrypoint_8(s16*, AnimCtrl*);
s16* _anseq_entrypoint_9(s16);

#endif // __AN_SEQ_H__
