#include "core1/n_audio/n_mainbus.h"
#include "core1/seqevent.h"

extern AudioSynth* n_syn;

// TU-NOTE: the .rodata below holds constants used by n_reverb.c. They follow n_reverb.c's literals in the ROM, so they
// cannot live in that file: IDO puts a file's const objects in front of its literals. This is the next file in link
// order without .rodata of its own.
const ConstF32 D_80041D10 = {3.1415927f};
const ConstF32 D_80041D14 = {1.4142137f};
const ConstF32 D_80041D18 = {1.0594631f};
const ConstF32 D_80041D1C = {0.9438743f};
const ConstF32 D_80041D20 = {26768.0f};
const ConstF32 D_80041D24 = {26768.0f};
const ConstF32 D_80041D28 = {173123.4f};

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
