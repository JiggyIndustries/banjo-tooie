#include "core1/n_audio/n_cents2ratio.h"

extern AudioSynth* n_syn;

// func_80027170
f32 n_alCents2Ratio(s32 cents)
{
    f32 base;
    f32 ratio = 1.0f;

    if (cents >= 0) {
        base = 1.0005778f; // 2^(1/1200)
    } else {
        base = 0.99942255f; // 2^(-1/1200)
        cents = -cents;
    }

    while (cents) {
        if (cents & 1)
            ratio *= base;
        base *= base;
        cents = cents >> 1;
    }

    return ratio;
}

void func_80027200(void) {
    n_syn->head = 0;
}
