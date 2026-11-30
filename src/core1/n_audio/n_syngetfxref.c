#include "core1/n_audio/n_syngetfxref.h"

extern AudioSynth* n_syn;

// func_8002A940
ReverbFx *n_alSynGetFXRef(s16 bus) {
    AudioSynthBus* m = n_syn->unk30;

    if (m->handler == n_alFxPull) {
        return n_syn->auxBus[bus].fx;
    } else {
        return NULL;
    }
}

// func_8002A9B8
PoleFilter* n_alSynGetFilterRef(s16 bus) {
    AudioSynthBus* m = n_syn->unk30;

    if (m->handler == n_alFxPull) {
        return n_syn->auxBus[bus].filter;
    } else {
        return NULL;
    }
}
