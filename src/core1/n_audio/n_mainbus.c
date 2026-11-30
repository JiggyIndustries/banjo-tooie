#include "core1/n_audio/n_mainbus.h"

extern AudioSynth* n_syn;
extern u8 gFxBusStereo[];
#ifdef AVOID_UB
#define gFxBusInverted (gFxBusStereo + 1)
#else
extern u8 gFxBusInverted[];
#endif

// TU-NOTE: this .rodata holds constants used by n_env.c. They follow n_env.c's literals in the ROM, so they cannot
// live in that file: IDO puts a file's const objects in front of its literals. This is the next file in link order
// without .rodata of its own (n_synsetpriority.c and n_adpcm.c would fit as well).
const ConstF32 D_80041D90 = {26755.0f};

// func_8002C230
Acmd* n_alMainBusPull(s32 arg0, Acmd* cmdList) {
    Acmd* ptr = cmdList;
    s32 i;

    {
        Acmd* _a = ptr++;
        _a->words.w0 = 0x020004E0;
        _a->words.w1 = 0x2E0;
    }
    for (i = 0; i < n_syn->maxAuxBusses; i++) {
        ptr = n_syn->unk30->handler(arg0, ptr, i);
        if (gFxBusStereo[i]) {
            if (gFxBusInverted[i]) {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0C008000;
                _a->words.w1 = 0x07C004E0;
            } else {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0C007FFF;
                _a->words.w1 = 0x07C00650;
            }
        } else {
            if (gFxBusInverted[i]) {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0C008000;
                _a->words.w1 = 0x07C00650;
            } else {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0C007FFF;
                _a->words.w1 = 0x07C00650;
            }
            {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0C007FFF;
                _a->words.w1 = 0x07C004E0;
            }
        }
        if (n_syn->auxBus[i].filter->unk2 > 0) {
            PoleFilter* filter = n_syn->auxBus[i].filter;

            if (filter->flags) {
                _init_resonantLpfilter(filter, n_syn->outputRate);
            }
            // The bus filter: its coefficients as the POLEF table, then a POLEF biquad on main L and on main R.
            {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0B000020;
                _a->words.w1 = osVirtualToPhysical(filter->coef);
            }
            {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0E0004E0;
                _a->words.w1 = osVirtualToPhysical(filter->stateL) & 0xFFFFFF & 0xFFFFFF;
            }
            {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0E000650;
                _a->words.w1 = osVirtualToPhysical(filter->stateR) & 0xFFFFFF & 0xFFFFFF;
            }
            filter->flags = 0;
        }
    }
    return ptr;
}
