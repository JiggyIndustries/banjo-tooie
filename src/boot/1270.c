#include "buffers.h"

extern u8 core2_compressed_ROM_END[];
extern u8 core2_compressed_ROM_START[];

// func_80000670
void overlaytable_init(void) {
    gOverlayTable[0].rom_start = core2_compressed_ROM_START;
    gOverlayTable[0].rom_end = core2_compressed_ROM_END;
}
