#include "gl/eeprom.h"

/* anti-tamper word, 0xAD170014 on an intact ROM */
extern s32 D_8007DB50;

s32 gleeprom_entrypoint_0(void)
{
#if ANTI_TAMPER
    return D_8007DB50 ^ 0xBD1F0416;
#else
    return 0xAD170014 ^ 0xBD1F0416;
#endif
}

s32 gleeprom_entrypoint_1(s32 offset, u8* buffer, s32 size)
{
    OSMesgQueue* mq;
    s32 ret;

    func_80016934(3);
    mq = si_getReplyQueue();
    ret = osEepromLongWrite(mq, offset / 8, buffer, size);
    func_80016934(0);
    return ret;
}

s32 gleeprom_entrypoint_2(s32 offset, u8* buffer, s32 size)
{
    OSMesgQueue* mq;
    s32 ret;

    func_80016934(3);
    mq = si_getReplyQueue();
    ret = osEepromLongRead(mq, offset / 8, buffer, size);
    func_80016934(0);
    return ret;
}
