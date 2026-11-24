#include "core1/1E43D60.h"

extern AudioSynth* D_800411F4;
extern u8 D_8007EA33[];
extern u8 D_8007EA34[];

// TU-NOTE: this .rodata holds constants used by 1E42810 (formerly part of its
// .rodata.s). They follow 1E42810's literals in the ROM, so they cannot live in that file:
// IDO puts a file's const objects in front of its literals. This is the next file in link
// order without .rodata of its own (1E440D0 and 1E440F0 would fit as well).
const struct {
    f32 x;
    f32 pad[3];
} D_80041D90 = {26755.0f};

Acmd* func_8002C230(s32 arg0, Acmd* cmdList) {
    Acmd* ptr = cmdList;
    s32 i;

    {
        Acmd* _a = ptr++;
        _a->words.w0 = 0x020004E0;
        _a->words.w1 = 0x2E0;
    }
    for (i = 0; i < D_800411F4->unk3C; i++) {
        ptr = D_800411F4->unk30->handler(arg0, ptr, i);
        if (D_8007EA33[i]) {
            if (D_8007EA34[i]) {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0C008000;
                _a->words.w1 = 0x07C004E0;
            } else {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0C007FFF;
                _a->words.w1 = 0x07C00650;
            }
        } else {
            if (D_8007EA34[i]) {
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
        if (D_800411F4->unk34[i].unk44->unk2 > 0) {
            PoleFilter* filter = D_800411F4->unk34[i].unk44;

            if (filter->unk28) {
                func_80028C04(filter, D_800411F4->unk40);
            }
            {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0B000020;
                _a->words.w1 = osVirtualToPhysical(filter->unk8);
            }
            {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0E0004E0;
                _a->words.w1 = osVirtualToPhysical(filter->unk2C) & 0xFFFFFF & 0xFFFFFF;
            }
            {
                Acmd* _a = ptr++;
                _a->words.w0 = 0x0E000650;
                _a->words.w1 = osVirtualToPhysical(filter->unk30) & 0xFFFFFF & 0xFFFFFF;
            }
            filter->unk28 = 0;
        }
    }
    return ptr;
}
