#include "core1/1E38AA0.h"
#include "core1/1E42810.h"

extern AudioSynth* D_800411F4;

void func_80026DE0(SndHandle* snd, u8 value) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = func_80021794();
        if (evt == NULL) {
            return;
        }
        evt->time = D_800411F4->time + snd->voice->delay;
        evt->type = 12;
        evt->value.i = value;
        evt->next = 0;
        func_8002B684(snd->voice, 3, evt);
    }
}

void func_80026E90(SndHandle* snd, f32 value) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = func_80021794();
        if (evt == NULL) {
            return;
        }
        evt->time = D_800411F4->time + snd->voice->delay;
        evt->type = 7;
        evt->value.f = value;
        evt->next = 0;
        func_8002B684(snd->voice, 3, evt);
    }
}

void func_80026F40(SndHandle* snd, u8 value) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = func_80021794();
        if (evt == NULL) {
            return;
        }
        evt->time = D_800411F4->time + snd->voice->delay;
        evt->type = 16;
        evt->value.i = value;
        evt->next = 0;
        func_8002B684(snd->voice, 3, evt);
    }
}

void func_80026FF0(SndHandle* snd) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        evt = func_80021794();
        if (evt == NULL) {
            return;
        }
        evt->time = D_800411F4->time + snd->voice->delay;
        evt->type = 15;
        evt->next = 0;
        func_8002B684(snd->voice, 3, evt);
    }
}

void func_80027090(SndHandle* snd) {
    SndEvent* evt;

    if (snd->voice != NULL) {
        if (snd->voice->delay != 0) {
            evt = func_80021794();
            if (evt == NULL) {
                return;
            }
            evt->time = D_800411F4->time + snd->voice->delay;
            evt->type = 0;
            evt->value.p = snd->voice;
            func_8002B684(snd->voice, 3, evt);
        } else {
            func_80021884(snd->voice);
        }
        snd->voice = NULL;
    }
}
