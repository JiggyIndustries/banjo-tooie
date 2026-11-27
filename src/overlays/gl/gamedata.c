#include "gl/gamedata.h"

extern s32 _glsavegame_entrypoint_5(void);
extern void _glsavegame_entrypoint_6(u8 *);
extern s32 func_800DAFC4(void);
extern void func_800DB67C(u8 *, u32);
extern void func_800DAFCC(u8 *);
extern s32 func_800D1C70(void);
extern void func_800D1C78(u8 *, u32);
extern void func_800D1DFC(u8 *);
extern s32 func_800D2140(void);
extern void func_800D2148(u8 *, u32);
extern void func_800D2188(u8 *);
extern s32 flag_getFileProgressSize(void);
extern void flag_loadFileProgress(u8 *, s32);
extern void flag_saveFileProgress(u8 *);

s32 func_80800000_glgamedata(void);
void func_80800008_glgamedata(u8* buffer);

GlGameDataSection D_808004F0_glgamedata[7] = {{NULL, NULL, NULL}, {func_80800000_glgamedata, NULL, func_80800008_glgamedata},
    {_glsavegame_entrypoint_5, NULL, _glsavegame_entrypoint_6}, {func_800DAFC4, func_800DB67C,
    func_800DAFCC}, {func_800D1C70, func_800D1C78, func_800D1DFC}, {func_800D2140,
    func_800D2148, func_800D2188}, {flag_getFileProgressSize, (void (*)(u8 *, u32)) flag_loadFileProgress, flag_saveFileProgress}};
GlGameDataSection D_80800544_glgamedata[1] = {{NULL, NULL, NULL}};

s32 func_80800000_glgamedata(void)
{
    return 0x2;
}

void func_80800008_glgamedata(u8* buffer)
{
    *buffer = 0x1E;
}

void glgamedata_entrypoint_0(void)
{
    s32 i;
    s32 total = 4;

    for (i = 0; i < 7; i++) {
        s32 size = (D_808004F0_glgamedata[i].size != NULL) ? D_808004F0_glgamedata[i].size() : 0;

        total += size;
        total += 2;
    }
}

s32 func_80800084_glgamedata(s32* buffer)
{
    *buffer = 0x4B484A43;
    return 4;
}

void func_80800098_glgamedata(u8* buffer, s32* offset, u8 id)
{
    s32 size = (D_808004F0_glgamedata[id].size != NULL) ? D_808004F0_glgamedata[id].size() : 0;
    u8* ptr = buffer + *offset;

    *ptr++ = id;
    *ptr++ = size;
    if (D_808004F0_glgamedata[id].save != NULL) {
        D_808004F0_glgamedata[id].save(ptr);
    }
    *offset += size + 2;
}

s32 glgamedata_entrypoint_1(u8* buffer)
{
    s32 i;
    s32 offset = 0;

    glgamedata_entrypoint_6(buffer);
    offset = func_80800084_glgamedata((s32*)buffer);
    for (i = 1; i < 7; i++) {
        func_80800098_glgamedata(buffer, &offset, i);
    }
    func_80800098_glgamedata(buffer, &offset, 0);
    return _glcrc_entrypoint_0(buffer, 0x1C0);
}

s32 func_808001E4_glgamedata(u8* buffer)
{
    return 4;
}

s32 func_808001F0_glgamedata(u8* buffer, s32* offset)
{
    s32 size;
    u8* ptr = buffer + *offset;
    u8 id = *ptr++;

    size = *ptr++;
    if (D_808004F0_glgamedata[id].load != NULL) {
        D_808004F0_glgamedata[id].load(ptr, size);
    }
    *offset += size + 2;
    return id;
}

void glgamedata_entrypoint_2(u8* buffer)
{
    s32 offset = func_808001E4_glgamedata(buffer);

    while (func_808001F0_glgamedata(buffer, &offset)) {
    }
}

s32 func_808002CC_glgamedata(s32* buffer)
{
    return (*buffer == 0x4B484A43) ? 4 : 0;
}

s32 glgamedata_entrypoint_3(u8* buffer, u8 id, s32* offset, u32* length)
{
    u8* ptr;
    u8 cur;

    *offset = func_808002CC_glgamedata((s32*)buffer);
    if (*offset == 0) {
        return 0;
    }
    do {
        ptr = buffer + *offset;
        cur = *ptr++;
        *length = *ptr;
        *offset += 2;
        if (cur == id) {
            return 1;
        }
        *offset += *length;
    } while (cur != 0);
    return 0;
}

s32 glgamedata_entrypoint_4(u8* buffer)
{
    s32 offset;
    u32 length;

    if (glgamedata_entrypoint_3(buffer, 1, &offset, &length)) {
        return buffer[offset] == 0x1E;
    }
    return 0;
}

s32 glgamedata_entrypoint_5(u8* buffer)
{
    s32 offset;
    u8* ptr;
    u8 id;
    s32 size;

    offset = func_808002CC_glgamedata((s32*)buffer);
    if (offset == 0) {
        return 2;
    }
    do {
        ptr = buffer + offset;
        id = *ptr++;
        if (id >= 7) {
            return 2;
        }
        size = (D_808004F0_glgamedata[id].size != NULL) ? D_808004F0_glgamedata[id].size() : 0;
        if (size != *ptr) {
            return 1;
        }
        offset += *ptr + 2;
    } while (id != 0);
    return 0;
}

void glgamedata_entrypoint_6(u8* buffer)
{
    s32 i;

    for (i = 0; i < 0x1C0; i++) {
        buffer[i] = 0;
    }
}
