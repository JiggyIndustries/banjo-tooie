#include "gl/eeprom.h"

extern s32 D_8007DB50;

s32 gleeprom_entrypoint_0(void)
{
    return D_8007DB50 ^ 0xBD1F0416;
}

s32 gleeprom_entrypoint_1(s32 offset, u8* buffer, s32 size)
{
    OSMesgQueue* mq;
    s32 ret;

    func_80016934(3);
    mq = func_80016928();
    ret = osEepromLongWrite(mq, offset / 8, buffer, size);
    func_80016934(0);
    return ret;
}

s32 gleeprom_entrypoint_2(s32 offset, u8* buffer, s32 size)
{
    OSMesgQueue* mq;
    s32 ret;

    func_80016934(3);
    mq = func_80016928();
    ret = osEepromLongRead(mq, offset / 8, buffer, size);
    func_80016934(0);
    return ret;
}
