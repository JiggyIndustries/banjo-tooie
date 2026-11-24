#include "gl/dialog.h"

extern GlDialogState D_801275E0;

extern s32 D_80127600[];
typedef struct {
    u8 pad_0[0x20];
    u8 *data;
    s32 asset_id;
} DialogAsset59;

s32 gldialog_entrypoint_0(void)
{
    return 0;
}

int gldialog_entrypoint_1(u8* text)
{
    return text[0] == 0xFD && text[1] == 0x6A;
}

// Reset the per-world dialog state.
void gldialog_entrypoint_2(void)
{
    D_80127600[0] = 0;
    D_80127600[1] = -1;
}

void gldialog_entrypoint_3(void) {
}

u8* gldialog_entrypoint_4(s32 assetId)
{
    u8* ptr;
    s32 offset;
    u8* ret;

    D_801275E0.text = asset_load(assetId);
    func_800D70D0(1);
    func_800D71F4(1);
    ptr = D_801275E0.text;
    ptr++;
    ptr += gldialog_entrypoint_0() * 2;
    offset = *ptr++;
    offset += *ptr << 8;
    ret = D_801275E0.text + offset;
    D_801275E0.assetId = assetId;
    return ret;
}

// Release the dialog asset and reset the dialog state.
void gldialog_entrypoint_5(s32 unk_0)
{
    func_800D721C((*(DialogAsset59 *)&D_801275E0).asset_id, 0);
    func_800D70F8((*(DialogAsset59 *)&D_801275E0).asset_id, 0);
    func_800D6CEC((*(DialogAsset59 *)&D_801275E0).asset_id);
    D_80127600[0] = 0;
    D_80127600[1] = -1;
}
