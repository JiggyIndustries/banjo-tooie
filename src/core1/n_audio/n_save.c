#include "core1/n_audio/n_mainbus.h"
#include "core1/seqevent.h"

extern AudioSynth* n_syn;

// func_800295D0
Acmd* n_alSavePull(s32 arg0, Acmd* cmdList) {
    Acmd* ptr = cmdList;

    ptr = n_alMainBusPull(arg0, ptr);
    {
        Acmd* _a = ptr++;
        _a->words.w0 = 0x0D000000;
    }
    {
        Acmd* _a = ptr++;
        _a->words.w0 = 0x062E0000;
        _a->words.w1 = (u32) n_syn->outputBuffer;
    }
    return ptr;
}
