#include "core1/n_audio/n_syndelete.h"

extern AudioSynth* n_syn;

void func_80027200(void) {
    n_syn->head = 0;
}
