#include "core1/1E43D60.h"
#include "core1/seqevent.h"

extern AudioSynth* D_800411F4;

// TU-NOTE: the .rodata below holds constants used by 1E3EDE0 (formerly part of its
// .rodata.s). They follow 1E3EDE0's literals in the ROM, so they cannot live in that file:
// IDO puts a file's const objects in front of its literals. This is the next file in link
// order without .rodata of its own.
const struct {
    f32 x;
} D_80041D10 = {3.1415927f};
const struct {
    f32 x;
} D_80041D14 = {1.4142137f};
const struct {
    f32 x;
} D_80041D18 = {1.0594631f};
const struct {
    f32 x;
} D_80041D1C = {0.9438743f};
const struct {
    f32 x;
} D_80041D20 = {26768.0f};
const struct {
    f32 x;
} D_80041D24 = {26768.0f};
const struct {
    f32 x;
    f32 pad[1];
} D_80041D28 = {173123.4f};

Acmd* func_800295D0(s32 arg0, Acmd* cmdList) {
    Acmd* ptr = cmdList;

    ptr = func_8002C230(arg0, ptr);
    {
        Acmd* _a = ptr++;
        _a->words.w0 = 0x0D000000;
    }
    {
        Acmd* _a = ptr++;
        _a->words.w0 = 0x062E0000;
        _a->words.w1 = D_800411F4->outputBuffer;
    }
    return ptr;
}
