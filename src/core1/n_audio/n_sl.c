#include "core1/n_audio/n_sl.h"

// D_800411F0
AudioSynth* n_alGlobals = NULL;
// D_800411F4
AudioSynth* n_syn = NULL;

// func_80020D80
void n_alInit(AudioSynth *g, ALSynConfig* c) {
    if (n_alGlobals == NULL) {
        n_alGlobals = g;
        if (n_syn == NULL) {
            n_syn = n_alGlobals;
            n_alSynNew((AudioSynthConfig*)c);
        }
    }
}

// func_80020DEC
void n_alClose(void* g) {
    if (n_alGlobals != NULL) {
        func_80027200();
        n_alGlobals = NULL;
        n_syn = NULL;
    }
}
