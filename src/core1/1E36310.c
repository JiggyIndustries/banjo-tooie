#include "common.h"
#include "core1/heap.h"
#include "core1/1E29B60.h"

u8 *func_8001E7E0(void) {
    return (u8 *) 0x80400000;
}

char* D_8007E990;
u8* D_8007E994;
u8 *D_8007E998;

void func_8001E7E8(void) {

    D_8007E998 = func_8001E7E0();
    D_8007E994 = (u8 *) (D_8007E990 = (char *) (D_8007E998 - func_8001E830()));
}


s32 func_8001E830(void) 
{
    return 0x2C8800;
}
