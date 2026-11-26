#include "core1/1E3ED50.h"

extern AudioSynth* D_800411F4;

ReverbFx *func_80027220(s16 index, AudioSynthConfig* arg1, ALHeap* arg2) {
    func_80028DF0(D_800411F4->unk34[index].unk24, arg1, index, arg2);
    return D_800411F4->unk34[index].unk24[0];
}
