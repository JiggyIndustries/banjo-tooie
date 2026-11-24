#include "core1/1E3DBE0.h"

s32 func_800260B0(SeqPlayer* seqp) {
    if (seqp->unk18 == NULL) {
        return 0;
    }
    return seqp->unk24 / seqp->unk18->unk8;
}
