#include "common.h"
#include "core1/heap.h"
#include "core1/1E29B60.h"

// Returns the end of the 4 MB of RDRAM the game uses.
u8 *func_8001E7E0(void) {
    return (u8 *) 0x80400000;
}

// Heap start.
char* D_8007E990;
// Heap start, which holds the compressed core2 while overlay_load unpacks it.
u8* D_8007E994;
// End of RDRAM, where the heap ends.
u8 *D_8007E998;

// Places the heap at the top of RDRAM.
void func_8001E7E8(void) {
    D_8007E998 = func_8001E7E0();
    D_8007E994 = (u8 *) (D_8007E990 = (char *) (D_8007E998 - heap_get_size()));
}


// func_8001E830
s32 heap_get_size(void) 
{
    return 0x2C8800;
}
