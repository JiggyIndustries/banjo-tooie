#include "buffers.h"
#include "core1/audio_manager.h"
#include "core1/display_list.h"
#include "core1/rarezip.h"

s32 rarezip_uncompress(u8 **, u8 **);
extern u8* D_8007E994;

// Loads a non-relocatable overlay
// func_80019EC0
void overlay_load(s32 overlay_index, u8* ovl_start, u8* ovl_end, u8* ovl_rom_start, u8* ovl_rom_end, u8* ovl_text_start, u8* ovl_text_end, u8* ovl_rodata_start, u8* ovl_data_end, u8* ovl_bss_start, u8* ovl_bss_end) {
    u8* compressed_data;
    s32 crc2;
    s32 crc1;
    s32* ovl_bss;

    // Synchronize the CPU cache and rdram in preparation for loading the overlay's data.
    osWritebackDCacheAll();
    osInvalDCache(ovl_start, ovl_end - ovl_start);
    osInvalICache(ovl_start, ovl_end - ovl_start);
    if (ovl_bss_start != NULL) {
        osInvalDCache(ovl_bss_start, ovl_bss_end - ovl_bss_start);
    }

    // Get the overlay's compressed rom start and end addresses.
    ovl_rom_start = gOverlayTable[overlay_index].rom_start;
    ovl_rom_end = gOverlayTable[overlay_index].rom_end;

    // Get the buffer to hold the compressed data. 
    if (overlay_index != 0) {
        core1_15B30_sendMesg3ToRenderThread();
        compressed_data = depthbuffer_getDataPtr();
    } else {
        compressed_data = D_8007E994;
    }
    
    // Load the overlay's compressed data.
    rom_dma_read(compressed_data, (uintptr_t) ovl_rom_start, ovl_rom_end - ovl_rom_start);

    // Decompress the overlay's .text section.
    rarezip_uncompress(&compressed_data, &ovl_start);
    
    // Get the overlay's .text section checksums.
    crc1 = func_8001C26C();
    crc2 = func_8001C28C();
    
    // Decompress the overlay's .data/.rodata sections.
    rarezip_uncompress(&compressed_data, &ovl_start);

    // Zero out the overlay's bss if it has a bss section.
    if (ovl_bss_start != NULL) {
        bzero(ovl_bss_start, ovl_bss_end - ovl_bss_start);
        osWritebackDCacheAll();
        ovl_bss = (s32*)ovl_bss_start;
        // Write the overlay's checksums to the start of its .bss section.
        *ovl_bss++ = crc1;
        *ovl_bss++ = crc2;
        ovl_bss_start += 2; // Needed to match
        *ovl_bss++ = func_8001C26C();
        *ovl_bss++ = func_8001C28C();
    }
}
