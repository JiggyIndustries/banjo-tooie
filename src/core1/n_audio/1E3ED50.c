#include "core1/1E3ED50.h"

extern AudioSynth* n_syn;

ReverbFx *func_80027220(s16 index, AudioSynthConfig* arg1, ALHeap* arg2) {
    n_alFxNew(n_syn->auxBus[index].unk24, arg1, index, arg2);
    return n_syn->auxBus[index].unk24[0];
}
