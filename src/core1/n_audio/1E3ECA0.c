#include "core1/1E3ECA0.h"

extern AudioSynth* D_800411F4;
extern f32 D_80041CD0; /* 1.0005777f, 2^(1/1200) */
extern f32 D_80041CD4; /* its reciprocal */

// Cents to frequency ratio helper shared by the sound player, sequence player and oscillators.
// alCents2Ratio: pitch ratio from cents via exponentiation by squaring.
f32 func_80027170(s32 cents)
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
    D_800411F4->unk0 = 0;
}
