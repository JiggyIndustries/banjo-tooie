#include <ultra64.h>
#include "memory.h"
#include "core1/init.h"
#include "core2/flags_bitfield.h"

void _gldbDll_entrypoint_1(void);
void _gldbDll_entrypoint_2(void);

// .data
// D_8011B990
u32 sFlagBlock0 = 0;
s32 D_8011B994 = 0x6C9;

// .bss
// Blocks 1 and 2, set up with each game, and 3, set up with each level.
// D_8012C770
u8* sFlagBlocks[3];
// D_8012C780
u8 sGlobalFlags[12];
// D_8012C78C
u8 sFlagBlock5[6];

#define FLAG_BLOCK1_SIZE (1408 / 8)
#define FLAG_BLOCK2_SIZE (176 / 8)
#define FLAG_BLOCK3_SIZE (256 / 8)

// Returns a single bit from a byte array
s32 bitfield_get_bit(u8 *array, s32 index) {
    s32 ret;
    if (array[index / 8] & (1 << (index & 7))) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

// Extracts an integer of the given number of bits from a byte array at the starting bit index
s32 bitfield_get_n_bits(u8 *array, s32 startIndex, s32 length) {
    s32 ret = 0;
    s32 i;

    for (i = 0; i < length; i++) {
        ret |= (bitfield_get_bit(array, startIndex + i) << i);
    }
    return ret;
}

// Sets or clears a single bit in a byte array
void bitfield_set_bit(u8 *array, s32 index, s32 set) {
    if (set) {
        array[index / 8] |=  (1 << (index & 7));
    } else {
        array[index / 8] &= ~(1 << (index & 7));
    }
}

// Sets or clears a range of bits in a byte array
void bitfield_set_n_bits(u8 *array, s32 startIndex, s32 set, s32 length) {
    s32 i;

    for (i = 0; i < length; i++) {
        bitfield_set_bit(array, startIndex + i, (1 << i) & set);
    }
}

void func_800D9FFC(void) {
    s32 i;
    s32 sp28[1];
    sp28[0] = D_8011B994;
    for (i = 0; i < ARRLEN(sp28); i++) {
        flag_setValueFalse(sp28[i]);
    }
}

// func_800DA048
void flag_clearBlock0(void) {
    sFlagBlock0 = 0;
}

// func_800DA054
void __flag_initBlock(s32 arg0, s32 length) {
    if (sFlagBlocks[arg0] == NULL) {
        sFlagBlocks[arg0] = heap_alloc_sided(length, 0);
    }
    rare_memset(sFlagBlocks[arg0], 0, length);
}

// func_800DA0B4
void flag_initBlock1(void) {
    __flag_initBlock(0, FLAG_BLOCK1_SIZE);
}

// func_800DA0D8
void flag_initBlock2(void) {
    __flag_initBlock(1, FLAG_BLOCK2_SIZE);
    _gldbDll_entrypoint_2();
}

// func_800DA104
void flag_initBlock3(void) {
    __flag_initBlock(2, FLAG_BLOCK3_SIZE);
    _gldbDll_entrypoint_1();
}

void func_800DA130(void) {
    if (globalTimer_getTimeMasked(0x3FF) == 0x3FF) {
        _gldbDll_entrypoint_2();
    }
    else if (globalTimer_getTimeMasked(0x7FF) == 0x7FF) {
        // Unreachable? If the 0x3FF check fails, then the 0x7FF check will fail too. 
        _gldbDll_entrypoint_1();
    }
}

// func_800DA188
void flag_freeBlocks(void) {
    s32 i;
    
    for (i = 0; i < ARRLEN(sFlagBlocks); i++) {
        if (sFlagBlocks[i] != NULL) {
            heap_free(sFlagBlocks[i]);
            sFlagBlocks[i] = NULL;
        }
    }
}

// func_800DA1E0
void flag_defragBlocks(void) {
    s32 i;
    
    for (i = 0; i < ARRLEN(sFlagBlocks); i++) {
        if (sFlagBlocks[i] != NULL) {
            sFlagBlocks[i] = defrag(sFlagBlocks[i]);
        }
    }
}

// func_800DA238
void flag_clearGlobalFlags(void) {
    s32 i;
    
    for (i = 0; i < ARRLEN(sGlobalFlags); i++) {
        sGlobalFlags[i] = 0;
    }
}

// func_800DA268
void flag_clearBlock5(void) {
    s32 i;
    
    for (i = 0; i < ARRLEN(sFlagBlock5); i++) {
        sFlagBlock5[i] = 0;
    }
}

//Get Flag Value
s32 flag_getValue(GameFlag index) {
    if ((index >= 0) && (index < 0x20)) {
        return ((1 << index) & sFlagBlock0) ? 1 : 0;
    }
    if ((index > 0x28) && (index < 0x5A5)) {
        return bitfield_get_bit(sFlagBlocks[0], index - 0x28);
    }
    if ((index > 0x640) && (index < 0x6ED)) {
        return bitfield_get_bit(sFlagBlocks[1], index - 0x640);
    }
    if ((index > 0x9C4) && (index < 0xAC4)) {
        return bitfield_get_bit(sFlagBlocks[2], index - 0x9C4);
    }
    if ((index > 0xBB8) && (index < 0xC16)) {
        return bitfield_get_bit(sGlobalFlags, index - 0xBB8);
    }
    if ((index > 0xD48) && (index < 0xD75)) {
        return bitfield_get_bit(sFlagBlock5, index - 0xD48);
    }
    return 0;
}

//Set Flag Value
void flag_setValue(GameFlag index, s32 set) {
    //Flag Block 0
    if ((index >= 0) && (index < 0x20)) {
        if (set != 0) {
            sFlagBlock0 |= 1 << index;
        }
        else {
            sFlagBlock0 &= ~(1 << index);
        }
    }
    //Flag Block 1
    else if ((index > 0x28) && (index < 0x5A5)) {
        bitfield_set_bit(sFlagBlocks[0], index - 0x28, set);
    }
    //Flag Block 2
    else if ((index > 0x640) && (index < 0x6ED)) {
        bitfield_set_bit(sFlagBlocks[1], index - 0x640, set);
    }
    //Flag Block 3
    else if ((index > 0x9C4) && (index < 0xAC4)) {
        bitfield_set_bit(sFlagBlocks[2], index - 0x9C4, set);
    }
    //Global Flags
    else if ((index > 0xBB8) && (index < 0xC16)) {
        if (bitfield_get_bit(sGlobalFlags, index - 0xBB8) != set) {
            flag_setValueTrue(FLAG5_D54_IF_GLOBALFLAGS_CHANGED);
        }
        bitfield_set_bit(sGlobalFlags, index - 0xBB8, set);
    }
    //Flag Block 5
    else if ((index > 0xD48) && (index < 0xD75)) {
        bitfield_set_bit(sFlagBlock5, index - 0xD48, set);
    }
}

//Set Flag False
void flag_setValueFalse(GameFlag index) 
{
    flag_setValue(index, 0);
}

//Set Flag True
void flag_setValueTrue(GameFlag index) 
{
    flag_setValue(index, 1);
}

//Get Number of True flags in range
s32 flag_getMultipleValue(GameFlag startIndex, s32 length) {
    if ((startIndex >= 0) && (startIndex < 0x20)) {
        s32 ret = 0;
        s32 i;

        for (i = 0; i < length; i++) {
            ret |= ((sFlagBlock0 & (1 << (startIndex + i))) ? 1 : 0) << i;
        }
        return ret;
    }
    else if ((startIndex > 0x28) && (startIndex < 0x5A5)) {
        return bitfield_get_n_bits(sFlagBlocks[0], startIndex - 0x28, length);
    }
    else if ((startIndex > 0x640) && (startIndex < 0x6ED)) {
        return bitfield_get_n_bits(sFlagBlocks[1], startIndex - 0x640, length);
    }
    else if ((startIndex > 0x9C4) && (startIndex < 0xAC4)) {
        return bitfield_get_n_bits(sFlagBlocks[2], startIndex - 0x9C4, length);
    }
    else if ((startIndex > 0xBB8) && (startIndex < 0xC16)) {
        return bitfield_get_n_bits(sGlobalFlags, startIndex - 0xBB8, length);
    }
    else if ((startIndex > 0xD48) && (startIndex < 0xD75)) {
        return bitfield_get_n_bits(sFlagBlock5, startIndex - 0xD48, length);
    }
    else {
        return 0;
    }
}

//Set Flags Value
void flag_setMultipleValue(GameFlag startIndex, s32 set, s32 length) {
    if ((startIndex >= 0) && (startIndex < 0x20)) {
        s32 i = 0;
        for (i = 0; i < length; i++) {
            flag_setValue(startIndex + i, (1 << i) & set);
        }
    } else if ((startIndex > 0x28) && (startIndex < 0x5A5)) {
        bitfield_set_n_bits(sFlagBlocks[0], startIndex - 0x28, set, length);
    }
    else if ((startIndex > 0x640) && (startIndex < 0x6ED)) {
        bitfield_set_n_bits(sFlagBlocks[1], startIndex - 0x640, set, length);
    }
    else if ((startIndex > 0x9C4) && (startIndex < 0xAC4)) {
        bitfield_set_n_bits(sFlagBlocks[2], startIndex - 0x9C4, set, length);
    }
    else if ((startIndex > 0xBB8) && (startIndex < 0xC16)) {
        if (bitfield_get_n_bits(sGlobalFlags, startIndex - 0xBB8, length) != set) {
            flag_setValueTrue(FLAG5_D54_IF_GLOBALFLAGS_CHANGED);
        }
        bitfield_set_n_bits(sGlobalFlags, startIndex - 0xBB8, set, length);
    }
    else if ((startIndex > 0xD48) && (startIndex < 0xD75)) {
        bitfield_set_n_bits(sFlagBlock5, startIndex - 0xD48, set, length);
    }
}

// func_800DA944
s32 flag_incrementMultipleValue(GameFlag startIndex, s32 length) {
    s32 ret = flag_getMultipleValue(startIndex, length) + 1;
    flag_setMultipleValue(startIndex, ret, length);
    return ret;
}

// func_800DA980
s32 flag_countTrue(GameFlag startIndex, s32 length) {
    s32 ret = 0;
    s32 i;

    for (i = 0; i < length; i++) {
        ret += flag_getValue(i + startIndex);
    }

    return ret;
}

//Return Previous Flag State and Set New Flag State
// func_800DA9E4
s32 flag_getAndSetValue(GameFlag index, s32 set) {
    s32 ret = flag_getValue(index);
    flag_setValue(index, set);
    return ret;
}

// func_800DAA1C
s32 flag_getBlock0(void) {
    return sFlagBlock0;
}

// func_800DAA28
BAD_RETURN(s32) flag_setBlock0(s32 val) {
    sFlagBlock0 = val;
}

typedef struct {
    s32 num_bits;
    u32 data[];
} BitFieldBuffer;

// func_800DAA34
void bitfield_new(s32 num_bits) {
    BitFieldBuffer* ret = heap_alloc(((num_bits + 31) >> 5) * sizeof(u32) + sizeof(BitFieldBuffer));
    ret->num_bits = num_bits;
}

// func_800DAA6C
void bitfield_free(BitFieldBuffer* bitfield) {
    heap_free(bitfield);
}

// Sets the bit count and clears the words of a caller-owned bitfield.
// func_800DAA8C
void bitfield_init(BitFieldBuffer* bitfield, s32 arg1, s32 length) {
    s32 i;

    bitfield->num_bits = arg1;
    for (i = 1; i < length; i++) {
        bitfield->data[i - 1] = 0;
    }
}

// func_800DAAF8
void bitfield_setBit(BitFieldBuffer* bitfield, s32 index, s32 set) {
    if (set) {
        bitfield->data[index >> 5] |= 1 << (index & 0x1F);
    }
    else {
        bitfield->data[index >> 5] -= (bitfield->data[index >> 5] & (1 << (index & 0x1F)));
    }
}

// func_800DAB54
s32 bitfield_getBit(BitFieldBuffer* bitfield, s32 index) {
    return (bitfield->data[index >> 5] & (1 << (index & 0x1F))) ? 1 : 0;
}

// func_800DAB8C
void bitfield_setAll(BitFieldBuffer* bitfield, s32 set) {
    s32 i;
    for (i = 0; i < bitfield->num_bits; i++) {
        bitfield_setBit(bitfield, i, set);
    }
}

// func_800DABF0
void flag_getGlobalFlagsSizeAndPtr(s32* arg0, u8** arg1) {
    *arg0 = ARRLEN(sGlobalFlags);
    *arg1 = sGlobalFlags;
}

// func_800DAC08
s32 flag_getFileProgressSize(void) {
    return FLAG_BLOCK1_SIZE;
}

// func_800DAC10
void flag_loadFileProgress(u8* src, s32 length) {
    s32 length_clamped;
    length_clamped = MIN(FLAG_BLOCK1_SIZE, length);
    rare_memcpy(sFlagBlocks[0], src, length_clamped);
}

// func_800DAC50
void flag_saveFileProgress(u8* dst) {
    rare_memcpy(dst, sFlagBlocks[0], FLAG_BLOCK1_SIZE);
}

// func_800DAC78
s32 flag_getValueFromSaveData(u8* arg0, s32 arg1) {
    s32 sp1C;
    u32 sp18;
    if (_glgamedata_entrypoint_3(arg0, 6, &sp1C, &sp18)) {
        return bitfield_get_bit(arg0 + sp1C, arg1 - 0x28);
    }
    else {
        return -1;
    }
}
