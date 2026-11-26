#include "gl/dialog.h"

extern GlDialogState D_80127600;

s32 gldialog_entrypoint_0(void)
{
    return 0;
}

int gldialog_entrypoint_1(char* text)
{
    return text[0] == 0xFD && text[1] == 0x6A;
}

// Reset the per-world dialog state.
void gldialog_entrypoint_2(void)
{
    D_80127600.text = NULL;
    D_80127600.assetId = -1;
}

void gldialog_entrypoint_3(void) {
}

u8* gldialog_entrypoint_4(s32 assetId)
{
    u8* ptr;
    s32 offset;
    u8* ret;

    D_80127600.text = asset_load(assetId);
    func_800D70D0(1);
    func_800D71F4(1);
    ptr = D_80127600.text;
    ptr++;
    ptr += gldialog_entrypoint_0() * 2;
    offset = *ptr++;
    offset += *ptr << 8;
    ret = D_80127600.text + offset;
    D_80127600.assetId = assetId;
    return ret;
}

// Release the dialog asset and reset the dialog state.
void gldialog_entrypoint_5(s32 unk_0)
{
    func_800D721C(D_80127600.assetId, 0);
    func_800D70F8(D_80127600.assetId, 0);
    func_800D6CEC(D_80127600.assetId);
    D_80127600.text = NULL;
    D_80127600.assetId = -1;
}
