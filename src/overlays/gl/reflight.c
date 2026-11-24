#include "common.h"

/* anti-tamper word, 0xAD090010 on an intact ROM */
extern s32 D_8007DB54;

s32 glreflight_entrypoint_0(void)
{
#if ANTI_TAMPER
    return D_8007DB54 ^ 0xACC903EE;
#else
    return 0xAD090010 ^ 0xACC903EE;
#endif
}
