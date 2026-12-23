#include "gl/dbDll.h"

extern u64 sJoyThreadStack[];

void func_80800000_gldbDll(u8* response, s32 seed)
{
    OSMesgQueue* mq = si_getReplyQueue();
    u8 challenge[0x10];
    s32 i;

    for (i = 0; i < 14; i += 2) {
        u16 value = (seed >> i) | (seed << (16 - i));

        challenge[i] = value;
        challenge[i + 1] = value & 0xFF00;
    }
    challenge[14] = 0;
    challenge[15] = 2;
    for (i = 0; i < 0x10; i++) {
        response[i] = 0;
    }
    func_80016934(5);
    cic_send_challenge(challenge, mq);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    cic_read_response(mq);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    func_8001E170(response);
    func_80016934(0);
}

void func_808000E8_gldbDll(u8* data, s32 seed, s32 size)
{
    u8 key[0x10];
    s32 i;

    func_80800000_gldbDll(key, seed);
    for (i = 0; i < size; i++) {
        data[i] = data[i] ^ key[i % 14];
    }
}

// Asset loader for encrypted assets: reads and decrypts the asset, unpacks it into
// a new heap buffer and stores the unpacked size in *out_size.
void *gldbDll_entrypoint_0(s32 asset_id, s32 *out_size)
{
    s32 *data;
    s32 aligned_size;
    s32 size;
    u8 *out;

    aligned_size = func_800D5DB8(asset_id);
    size = aligned_size;
    if (aligned_size & 1) {
        aligned_size++;
    }
    data = heap_alloc(aligned_size);
    rom_dma_read(data, func_800D5A6C(asset_id), aligned_size);
    func_808000E8_gldbDll((u8 *) data, asset_id - 0x955, size);
    size = *data;
    size = (size >> 16) * 0x10;
    *out_size = size;
    out = heap_alloc(size);
    rarezip_inflate((u8 *) data, out);
    heap_free(data);
    return out;
}

void gldbDll_entrypoint_1(void)
{
    s32 i;

    for (i = 0; i < 32; i += 8) {
        flag_setValueTrue(((_gleeprom_entrypoint_0() & (0xFF << i)) >> i) - 1 + FLAG3_9C5_ANTI_TAMPER_MUMBO_1);
    }
    for (i = 0; i < 32; i += 8) {
        flag_setValueTrue(((_glreflight_entrypoint_0() & (0xFF << i)) >> i) - 1 + FLAG3_9C5_ANTI_TAMPER_MUMBO_1);
    }
}

void gldbDll_entrypoint_2(void)
{
    s32 eeprom = _gleeprom_entrypoint_0();
    /* the joy thread's eeprom_type local, read through its stack: 2 (EEPROM_TYPE_16K) with the game's EEPROM */
#if ANTI_TAMPER
    u32 bits = ((s32 *) sJoyThreadStack)[0x7B] | _glreflight_entrypoint_0() | eeprom;
#else
    u32 bits = 2 | _glreflight_entrypoint_0() | eeprom;
#endif
    s32 i;

    for (i = 0; i < 8; i++) {
        flag_setValue(FLAG2_648_ANTI_TAMPER_ROYSTEN_1 + i, ((1 << i) & bits) >> i);
    }
    for (i = 8; i < 16; i++) {
        flag_setValue(FLAG2_660_ANTI_TAMPER_JAMJARS + (i - 8), ((1 << i) & bits) >> i);
    }
    for (i = 16; i < 24; i++) {
        flag_setValue(FLAG2_680_ANTI_TAMPER_JADE_TOTEM + (i - 16), ((1 << i) & bits) >> i);
    }
    for (i = 24; i < 32; i++) {
        flag_setValue(FLAG2_698_ANTI_TAMPER_UNUSED_24 + (i - 24), ((1 << i) & bits) >> i);
    }
}
