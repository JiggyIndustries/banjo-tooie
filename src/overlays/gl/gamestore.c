#include "gl/gamestore.h"

extern u64 sJoyThreadStack[];

u8 B_80800270_glgamestore[4];

s32 func_80800000_glgamestore(u8* buffer, s32 size)
{
    s32 ret;

    ret = _glcrc_entrypoint_1(buffer, size);
    if (ret != 0) {
        ret = 3;
    }
    return ret;
}

s32 func_80800030_glgamestore(s32 slot)
{
    return slot * 0x80;
}

s32 func_80800038_glgamestore(s32 slot)
{
    return func_80800030_glgamestore(2) + slot * 0x1C0;
}

s32 func_8080006C_glgamestore(s32 offset, u8* buffer, s32 size)
{
    s32 ret = 0;

    if (_gleeprom_entrypoint_2(offset, buffer, size)) {
        ret = 2;
    }
    if (ret == 0) {
        ret = func_80800000_glgamestore(buffer, size);
    }
    return ret;
}

s32 glgamestore_entrypoint_0(s32 slot, u8* buffer)
{
    return func_8080006C_glgamestore(func_80800038_glgamestore(slot), buffer, 0x1C0);
}

s32 glgamestore_entrypoint_1(s32 slot, u8* buffer)
{
    s32 ret;

    ret = func_8080006C_glgamestore(func_80800030_glgamestore(slot), buffer, 0x80);
    if (ret == 0 && !_glglobaldata_entrypoint_1(buffer)) {
        ret = 2;
    }
    return ret;
}

s32 func_8080013C_glgamestore(s32 offset, u8* buffer, s32 size)
{
    s32 ret = 0;

    /* the joy thread's eeprom_type local, read through its stack: 2 (EEPROM_TYPE_16K) with the game's EEPROM */
#if ANTI_TAMPER
    if (((s32 *) sJoyThreadStack)[0x7B] == 2 && _gleeprom_entrypoint_1(offset, buffer, size)) {
#else
    if (_gleeprom_entrypoint_1(offset, buffer, size)) {
#endif
        ret = 1;
    }
    return ret;
}

s32 glgamestore_entrypoint_2(s32 slot, u8* buffer)
{
    return func_8080013C_glgamestore(func_80800038_glgamestore(slot), buffer, 0x1C0);
}

s32 glgamestore_entrypoint_3(s32 slot, u8* buffer)
{
    return func_8080013C_glgamestore(func_80800030_glgamestore(slot), buffer, 0x80);
}

s32 func_808001E0_glgamestore(s32 offset)
{
    s32 ret = 0;

    if (_gleeprom_entrypoint_1(offset, B_80800270_glgamestore, 8)) {
        ret = 1;
    }
    return ret;
}

s32 glgamestore_entrypoint_4(s32 slot)
{
    return func_808001E0_glgamestore(func_80800038_glgamestore(slot));
}

s32 glgamestore_entrypoint_5(s32 slot)
{
    return func_808001E0_glgamestore(func_80800030_glgamestore(slot));
}
