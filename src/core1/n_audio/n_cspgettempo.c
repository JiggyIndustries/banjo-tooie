#include "core1/n_audio/n_cspgettempo.h"

s32 func_800260B0(SeqPlayer* seqp) {
    if (seqp->unk18 == NULL) {
        return 0;
    }
    return seqp->unk24 / seqp->unk18->unk8;
}
