#include "co/sectionstor.h"
#include "gc/collectDLL.h"

extern u8 *_subaddiestore_entrypoint_0(u8 *, u8 *);
// The stored state of each map, from 0xA0.
extern u8 *D_80127198[0x10A];

void cosectionstor_entrypoint_3(s32 map_id);
void cosectionstor_entrypoint_4(s32 map_id);

void cosectionstor_entrypoint_0(void)
{
    s32 i;
    for (i = 0; i < 0x10A; i++)
    {
        D_80127198[i] = 0;
    }
}

void cosectionstor_entrypoint_1(void) {
    s32 i;

    for (i = 0; i < 0x10A; i++) 
    {
        if (D_80127198[i] != NULL) 
        {
            heap_free(D_80127198[i]);
            D_80127198[i] = NULL;
        }
    }
}

void cosectionstor_entrypoint_2(void) {
    s32 i;

    for (i = 0; i < 0x10A; i++)
    {
        if (D_80127198[i] != NULL)
        {
            D_80127198[i] = defrag(D_80127198[i]);
        }
    }
}

// On map exit: saves the game flags, collectible state and actor snapshot into the map's block.
// map_id becomes the slot index (map - 0xA0).
void cosectionstor_entrypoint_3(s32 map_id)
{
    u32 block_words;
    s32 bit_pos = 0;
    u32 *flags_ptr;
    s32 word_pos;

    if (map_id >= 0xA0) {
        map_id -= 0xA0;
        func_800FF44C();
        if (D_80127198[map_id]) {
            heap_free(D_80127198[map_id]);
        }
        block_words = 4;
        D_80127198[map_id] = heap_alloc(block_words * sizeof(u32));
        // Matching: empty block, so flags_ptr is reloaded from D_80127198 (uses up the temp the original uses).
        if (1) {
        }
        flags_ptr = (u32 *) D_80127198[map_id];
        *flags_ptr = flag_getBlock0();
        bit_pos += 8 * sizeof(u32);
        word_pos = bit_pos >> 5;
        D_80127198[map_id] = _gccollectDll_entrypoint_6((s32 *) D_80127198[map_id], &word_pos);
        D_80127198[map_id] = _subaddiestore_entrypoint_0(
            D_80127198[map_id],
            (u8 *) ((s32 *) D_80127198[map_id] + (((word_pos << 5) + 0x7F) >> 7) * 4));
    }
}

// On map start: restores the saved state and frees the map's block.
// map_id becomes the slot index (map - 0xA0).
void cosectionstor_entrypoint_4(s32 map_id)
{
    s32 bit_pos = 0;
    u32 *flags_ptr;
    s32 word_pos;

    if (map_id >= 0xA0) {
        map_id -= 0xA0;
        // BUG: tests the pointer's first 4 bytes. A 64-bit build skips a block whose low 32 address bits are 0.
#ifdef AVOID_UB
        if (D_80127198[map_id] != NULL) {
#else
        if (*(s32 *) &D_80127198[map_id]) {
#endif
            flags_ptr = (u32 *) D_80127198[map_id];
            flag_setBlock0(*flags_ptr);
            bit_pos += 8 * sizeof(u32);
            word_pos = bit_pos >> 5;
            D_80127198[map_id] = _gccollectDll_entrypoint_7((s16 *) D_80127198[map_id], &word_pos);
            _subaddiestore_entrypoint_1(
                D_80127198[map_id],
                (StoreHeader *) ((s32 *) D_80127198[map_id] + (((word_pos << 5) + 0x7F) >> 7) * 4));
            heap_free(D_80127198[map_id]);
            D_80127198[map_id] = NULL;
        }
    }
}
