#include "gl/dbstring.h"

u8* gldbstring_entrypoint_0(u8* text, s32 assetId)
{
    text = asset_load(assetId);
    func_800D70D0(1);
    func_800D71F4(1);
    return text + 1;
}

char *gldbstring_entrypoint_1(u8* text, s16 index)
{
    u8* ptr;
    s32 count;
    s32 i;
    s32 id;
    s32 len;
    s32 offset;
    s32 slot;

    slot = _gldialog_entrypoint_0() * 2;
    offset = text[slot];
    offset += text[slot + 1] << 8;
    ptr = text + offset;
    count = ptr[-1];
    for (i = 0; i < count; i++) {
        id = *ptr++;
        len = *ptr++;
        if (id == index + 0x80) {
            return (char *) ptr;
        }
        ptr += len;
    }
    return NULL;
}

// gldbstring_entrypoint_2
void gldbstring_free(s32 assetId)
{
    func_800D721C(assetId, 0);
    func_800D70F8(assetId, 0);
    func_800D6CEC(assetId);
}
