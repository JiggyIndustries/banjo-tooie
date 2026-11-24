#include "core2/1EAED30.h"

typedef struct {
    /* 0x0 */ u32 offset : 26;
    /* 0x0 */ u32 unk0_4 : 2;
    /* 0x0 */ u32 unk0_0 : 4;
} AssetEntry;

typedef struct {
    /* 0x0 */ s32 count;
    /* 0x4 */ void* ptr;
} Unk8012B7F0Entry;

extern AssetEntry D_8012B440;
extern AssetEntry D_8012B444;
extern s32 D_8012B448;
extern void* D_8012B450[];
extern u8 D_8012B658[];
extern s16 D_8012B6E0[];
extern u8 D_8012B7E4;
extern u8 D_8012B7E5;
extern u8 D_8012B7E6;
extern s32 D_8012B7E8;
extern Vector* D_8012B7F0[2];
extern u8 assets_ROM_START[];

// ROM asset table word: offset, flags (bit 0 = compressed), type.
typedef struct { u32 offset:26; u32 flags:2; u32 type:4; } AssetD5B34;
typedef struct { u32 offset:26; u32 flags:2; u32 type:4; } LocalRomEntry;
typedef union {
    AssetD5B34 AssetD5B34;
    LocalRomEntry LocalRomEntry;
    u32 raw;
} Union_D_8012B440;

s32 func_800D5AB4(s32 id);
s32 rom_read_word_raw(u32, void *);

s32 D_8011B900 = 20872;

void func_800D5440(void* ptr)
{
    Unk8012B7F0Entry* begin;
    Unk8012B7F0Entry* end;
    Unk8012B7F0Entry* iter;

    end = (Unk8012B7F0Entry*)vector_end(D_8012B7F0[0]);
    begin = (Unk8012B7F0Entry*)vector_begin(D_8012B7F0[0]);

    for (iter = begin; iter < end && ptr != iter->ptr; iter++);

    if (iter < end) {
        iter->count++;
    } else {
        iter = (Unk8012B7F0Entry*)vector_push_back(&D_8012B7F0[0]);
        iter->count = 1;
        iter->ptr = ptr;
    }
}

s32 func_800D54F0(void* ptr)
{
    Unk8012B7F0Entry* begin;
    Unk8012B7F0Entry* end;
    Unk8012B7F0Entry* iter;
    s32 i;

    for (i = 0; i < 2; i++) {
        end = (Unk8012B7F0Entry*)vector_end(D_8012B7F0[i]);
        begin = (Unk8012B7F0Entry*)vector_begin(D_8012B7F0[i]);
        for (iter = begin; iter < end && ptr != iter->ptr; iter++);
        if (iter < end) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_800D55A0(void)
{
    D_8012B7F0[0] = vector_new(sizeof(Unk8012B7F0Entry), 0x10);
    D_8012B7F0[1] = vector_new(sizeof(Unk8012B7F0Entry), 0x10);
}

void func_800D55DC(void)
{
    Vector* tmp;
    Unk8012B7F0Entry* iter;
    Unk8012B7F0Entry* begin;
    Unk8012B7F0Entry* end;
    s32 i;

    tmp = D_8012B7F0[0];
    D_8012B7F0[0] = D_8012B7F0[1];
    D_8012B7F0[1] = tmp;

    end = (Unk8012B7F0Entry*)vector_end(D_8012B7F0[0]);
    begin = (Unk8012B7F0Entry*)vector_begin(D_8012B7F0[0]);
    for (iter = begin; iter < end; iter++) {
        for (i = 0; i < iter->count; i++) {
            func_800D56C4(iter->ptr);
        }
    }

    vector_clear(D_8012B7F0[0]);
}

void func_800D5688(void)
{
    D_8012B7F0[0] = vector_defrag(D_8012B7F0[0]);
    D_8012B7F0[1] = vector_defrag(D_8012B7F0[1]);
}

s32 func_800D56C4(void* ptr)
{
    s32 i;

    if (ptr) {
        for (i = 0; i < D_8012B7E4 && ptr != D_8012B450[i]; i++);

        if (i == D_8012B7E4) {
            return 2;
        }

        D_8012B7E5 = i;
        if (D_8012B658[i] == 1) {
            heap_free(ptr);
            D_8012B658[i] = D_8012B658[--D_8012B7E4];
            D_8012B450[i] = D_8012B450[D_8012B7E4];
            D_8012B6E0[i] = D_8012B6E0[D_8012B7E4];
            return 0;
        } else {
            D_8012B658[i]--;
            return 1;
        }
    } else {
        return 3;
    }
}

void* func_800D5804(void* ptr, s32 arg1)
{
    s32 i;
    void* new;

    for (i = 0; i < D_8012B7E4 && ptr != D_8012B450[i]; i++);

    if (i == D_8012B7E4) {
        return ptr;
    }
    new = defrag(ptr);
    if (new != ptr) {
        D_8012B450[i] = new;
    }
    return new;
}

void func_800D58AC()
{
    func_800D5688();
}

void func_800D58CC(void)
{
    func_8001A2B0();
    func_800D55DC();
    func_800D55DC();
}

s32 func_800D58FC(s32 id)
{
    rom_read_word(D_8011B900 + id * sizeof(AssetEntry), (u32*)&D_8012B440);
    return D_8012B440.unk0_0;
}

s32 func_800D593C() 
{
    return 0x3666;
}

s32 func_800D5944()
{
    return D_8012B7E8;
}

s32 func_800D5950(s32 id)
{
    rom_read_word(D_8011B900 + id * sizeof(AssetEntry), (u32*)&D_8012B440);
    rom_read_word(D_8011B900 + id * sizeof(AssetEntry) + 4, (u32*)&D_8012B444);
    return D_8012B444.offset - D_8012B440.offset;
}

s32 func_800D59C0(s32 id)
{
    rom_read_word(D_8011B900 + id * sizeof(AssetEntry), (u32*)&D_8012B440);
    return D_8012B440.unk0_4 & 1;
}

s32 func_800D5A04(s32 id)
{
    s32 i;

    for (i = 0; i < D_8012B7E4 && id != D_8012B6E0[i]; i++);

    if (i < D_8012B7E4) {
        return TRUE;
    }
    return FALSE;
}

u32 func_800D5A6C(s32 id)
{
    rom_read_word(D_8011B900 + id * sizeof(AssetEntry), (u32*)&D_8012B440);
    return D_8012B448 + D_8012B440.offset;
}

s32 func_800D5AB4(s32 id)
{
    s32 i;

    for (i = 0; i < D_8012B7E4 && id != D_8012B6E0[i]; i++);

    D_8012B7E5 = i;
    if (i == 0x82) {
        return -1;
    }
    return i;
}

void func_800D5B24(void)
{
    D_8012B7E6 = 1;
}

s32 func_800D5B34(s32 id)
{
    s32 size;
    s32 i;
    void* ptr;
    s32 flag;

    flag = D_8012B7E6;
    D_8012B7E6 = 0;
    i = func_800D5AB4(id);
    if (i < 0) {
        return 0;
    }
    if (i < D_8012B7E4) {
        D_8012B658[i]++;
        return (s32)D_8012B450[i];
    }
    rom_read_word(D_8011B900 + id * sizeof(AssetEntry), (u32*)&D_8012B440);
    if (D_8012B440.unk0_0 == 0 && flag == 0) {
        flag = 2;
    }
    if (func_800E4AF0(id)) {
        ptr = func_800E4BF4(id);
    } else if (D_8012B440.unk0_0 == 0xA) {
        ptr = _gldbDll_entrypoint_0(id, &D_8012B7E8);
    } else if (D_8012B440.unk0_4 & 1) {
        ptr = func_800E6950(id, flag, NULL);
    } else {
        rom_read_word(D_8011B900 + id * sizeof(AssetEntry) + 4, (u32*)&D_8012B444);
        rom_read_word(D_8011B900 + id * sizeof(AssetEntry), (u32*)&D_8012B440);
        size = D_8012B444.offset - D_8012B440.offset;
        D_8012B7E8 = size;
        if (size & 1) {
            size++;
        }
        ptr = heap_alloc(size);
        rom_dma_read(ptr, D_8012B448 + D_8012B440.offset, size);
    }
    D_8012B7E5 = D_8012B7E4;
    D_8012B658[D_8012B7E4] = 1;
    D_8012B450[D_8012B7E4] = ptr;
    D_8012B6E0[D_8012B7E4] = id;
    D_8012B7E4++;
    return (s32)ptr;
}

void func_800D5D70(void)
{
    D_8012B7E6 = 0;
    func_800D55A0();
    D_8012B7E4 = 0;
    D_8012B448 = (s32)assets_ROM_START + 0xD9A4;
    func_800E4CE8();
}

s32 func_800D5DB8(s32 id)
{
    rom_read_word(D_8011B900 + id * sizeof(AssetEntry), (u32*)&D_8012B440);
    rom_read_word(D_8011B900 + id * sizeof(AssetEntry) + 4, (u32*)&D_8012B444);
    return D_8012B444.offset - D_8012B440.offset;
}

void func_800D5E28(void** ptr)
{
    func_800D5440(*ptr);
    *ptr = NULL;
}

void func_800D5E54(void* ptr)
{
    func_800D5440(ptr);
}

void func_800D5E74(void) 
{
    func_800D55DC();
}

s32 func_800D5E94(void* ptr)
{
    return func_800D54F0(ptr);
}

// Reads an asset into a caller buffer; returns its size (rounded up to 16 when
// uncompressed) or 0 on failure.
s32 func_800D5EB4(s32 id, void *buffer, s32 capacity)
{
    s32 size;
    s32 rem;
    s32 result;
    if (func_800D5AB4(id) < 0)
        return 0;
    result = id * 4;
    rom_read_word_raw((*(s32 *)&D_8011B900) + result, ((LocalRomEntry *) &(*(Union_D_8012B440 *)&D_8012B440).raw));
    if ((*(Union_D_8012B440 *)&D_8012B440).LocalRomEntry.flags & 1) {
        func_800E6950(id, 0, buffer);
        result = (*(s32 *)&D_8012B7E8);
    } else {
        rom_read_word_raw((*(s32 *)&D_8011B900) + result + 4, ((LocalRomEntry *) &(*(u32 *)&D_8012B444)));
        size = (*((LocalRomEntry *) &(*(u32 *)&D_8012B444))).offset - (*(Union_D_8012B440 *)&D_8012B440).LocalRomEntry.offset;
        if (size & 1)
            size++;
        rem = size & 0xF;
        result = size;
        if (rem)
            result = size - rem + 0x10;
        if (capacity >= size)
            rom_dma_read(buffer, (*(Union_D_8012B440 *)&D_8012B440).LocalRomEntry.offset + ((u32) (*(s32 *)&D_8012B448)), size);
        else
            return 0;
    }
    return result;
}

void func_800D5FDC(s32 arg0)
{
    D_8012B7E8 = arg0;
}

void* func_800D5FE8(s32 id)
{
    s32 i;

    for (i = 0; i < D_8012B7E4 && id != D_8012B6E0[i]; i++);

    if (i >= D_8012B7E4) {
        return NULL;
    }
    return D_8012B450[i];
}
