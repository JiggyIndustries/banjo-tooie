#include "core1/1E3E710.h"

extern AudioSynth* D_800411F4;

void func_80026BE0(SndHandle* snd, s16 value, s32 arg2) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = func_80021794();
        if (evt == NULL) {
            return;
        }
        evt->time = D_800411F4->time + snd->voice->delay;
        evt->type = 11;
        evt->value.i = value;
        evt->unk10w = func_80021928(arg2);
        evt->next = 0;
        func_8002B684(snd->voice, 3, evt);
    }
}
