#include "core1/n_audio/n_synthesizer.h"
#include "core1/n_audio/n_env.h"

s32 func_8002ABE0(Seq *seq, u32* outDelta) {
    u32 i;
    u32 minDelta = -1;
    u32 elapsed = seq->lastDeltaTicks;

    if (seq->validTracks == 0) {
        return 0;
    }
    for (i = 0; i < seq->base->trackCount; i++) {
        if ((seq->validTracks >> i) & 1) {
            if (seq->deltaFlag) {
                seq->evtDeltaTicks[i] -= elapsed;
            }
            if (seq->evtDeltaTicks[i] < minDelta) {
                minDelta = seq->evtDeltaTicks[i];
            }
        }
    }
    seq->deltaFlag = 0;
    *outDelta = minDelta;
    return 1;
}
