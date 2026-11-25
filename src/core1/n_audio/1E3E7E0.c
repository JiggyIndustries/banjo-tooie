#include "core1/1E3E7E0.h"

extern AudioSynth* D_800411F4;

void func_80026CB0(SndHandle* snd, SndWaveTable *arg1, f32 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, f32 arg7, u8 arg8, s32 arg9) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = func_80021794();
        if (evt == NULL) {
            return;
        }
        evt->time = D_800411F4->time + snd->voice->delay;
        evt->next = 0;
        evt->type = 13;
        evt->unkA = snd->unk1A;
        evt->unk12 = arg4;
        evt->unk10 = arg3;
        evt->unk13 = arg5;
        evt->value.f = arg2;
        evt->unk14 = arg8;
        evt->unk15 = arg6;
        evt->unk18 = arg7;
        evt->unk1C = func_80021928(arg9);
        evt->unk20 = arg1;
        func_8002B684(snd->voice, 3, evt);
    }
}
