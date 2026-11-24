#include "gl/record.h"

extern GlRecord D_8012D5B0;

s32 glrecord_entrypoint_0(OSContPad* pad, s32* arg1)
{
    GlRecordInput* input;
    s32 playing;

    input = &D_8012D5B0.inputs[D_8012D5B0.index++];
    playing = D_8012D5B0.index < D_8012D5B0.count;
    if (!playing) {
        input = &D_8012D5B0.end;
    }
    pad->stick_x = input->stick_x;
    pad->stick_y = input->stick_y;
    pad->button = input->button;
    *arg1 = input->unk4;
    return playing;
}

void glrecord_entrypoint_1(GlRecordInput* inputs, u32 size, s32 arg2)
{
    D_8012D5B0.inputs = inputs;
    D_8012D5B0.count = size / sizeof(GlRecordInput);
    D_8012D5B0.index = 0;
}

s32 glrecord_entrypoint_2(void)
{
    return D_8012D5B0.index * sizeof(GlRecordInput);
}

void glrecord_entrypoint_3(s32 arg0, s32 arg1)
{
    u32 size;

    if (D_8012D5B0.file != NULL) {
        glrecord_entrypoint_4();
    }
    D_8012D5B0.end.unk4 = 2;
    func_800D5B24();
    D_8012D5B0.file = (GlRecordFile*)func_800D5B34(_gcsectionDll_entrypoint_4(arg0) + arg1 * 13 + 0xC57);
    size = D_8012D5B0.file->size;
    glrecord_entrypoint_1(D_8012D5B0.file->inputs, size, 0);
}

void glrecord_entrypoint_4(void)
{
    if (D_8012D5B0.file != NULL) {
        func_800D56C4(D_8012D5B0.file);
        D_8012D5B0.file = NULL;
    }
}
