#include "core2/1EC2350.h"

typedef struct {
    /* 0x0000 */ u8 unk0[0x50];
    /* 0x0050 */ s32 unk50[0x50];
    /* 0x0190 */ s16 unk190[0x50];
    /* 0x0230 */ s16 unk230[0x50];
    /* 0x02D0 */ unkStruct800E9320 unk2D0;
    /* 0x03A8 */ unkStruct800E9320 unk3A8[0x4F];
    /* 0x4650 */ s16 unk4650;
    /* 0x4652 */ u8 pad4652[0x4658 - 0x4652];
    /* 0x4658 */ InstrumentEntry unk4658[0x78];
    /* 0x4EC8 */ s32 unk4EC8[2];
} unkD_8012D690;

extern FreeList* D_8012D680;
extern unkD_8012D690 D_8012D690;
extern u16 D_80132560[];
extern u8 D_80132650[][2];
extern u8 unknown2_ROM_START[];
extern u8 unknown3_ROM_START[];

typedef struct {
    u8 refcount[80];
    s32 last_used[80];
    s16 bank_id[80];
    s16 item_id[80];
} local_type;
typedef struct {
    u8 refcount[80];
    s32 last_used[80];
    s16 bank_id[80], item_id[80];
    u8 pad_2D0[0x4EC8 - 0x2D0];
    s32 used_count[2];
} CacheState;

// TU-NOTE: the bss of this unit starts before the static in func_800E94E4; D_80132550
// stands in for the 8 bytes at 0x80132550 that belong to it as well.
static s32 D_80132550[2];
f32 D_80123500[4] = {0.0f, 0.0f, 1.0f, 1.0f};
s32 D_80123510 = 0;
s32 D_80123514[2] = {79, 47};
s32 D_8012351C[2] = {47, 0};
s32 D_80123524 = 0;
static u32 D_80123524_rest[6] = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0};

void func_800E8A60(void) {
}

void func_800E8A68(void)
{
    f32 dt;
    s32 i;

    dt = time_getDelta();
    if (D_8012D680 != NULL) {
        for (i = 1; i < freelist_capacity(D_8012D680); i++) {
            if (freelist_is_element_alive(D_8012D680, i)) {
                func_800E8DE4(func_800E8CB0(i), dt);
            }
        }
    }
}

void func_800E8B04(void)
{
    if (D_8012D680 != NULL) {
        freelist_free(D_8012D680);
        D_8012D680 = NULL;
    }
}

void func_800E8B3C()
{
    if(D_8012D680)
    {
       D_8012D680 = freelist_defrag(D_8012D680);
    }
}
u8 func_800E8B74(u32 asset)
{
    unkStruct800E8CB0* entry;
    s32 index;
    s16* data;
    s32 pad;

    if (D_8012D680 == NULL) {
        D_8012D680 = freelist_new(sizeof(unkStruct800E8CB0), 2);
    }
    entry = freelist_next(&D_8012D680, &index);
    if (asset) {
        data = asset_load(asset);
        entry->unk0 = *data;
    } else {
        bzero(entry, sizeof(unkStruct800E8CB0));
    }
    func_800E8CDC(index);
    return index;
}

void func_800E8C08(u8 id)
{
    freelist_erase(D_8012D680, id);
    if (freelist_used_count(D_8012D680) == 0) {
        freelist_free(D_8012D680);
        D_8012D680 = NULL;
    }
}

s32 func_800E8C58(u8 id)
{
    unkStruct800E8CB0* entry;
    s32 frame;

    entry = func_800E8CB0(id);
    frame = entry->unkC * entry->unk0;
    if (frame >= entry->unk0) {
        frame = entry->unk0 - 1;
    }
    return frame;
}

unkStruct800E8CB0* func_800E8CB0(u8 id)
{
    return freelist_at(D_8012D680, id);
}

void func_800E8CDC(u8 id)
{
    func_800E8CB0(id)->unk4 = 0.0f;
    func_800E8D28(id, 1.0f);
    func_800E8D5C(id, D_80123500, 2);
}

void func_800E8D28(u8 id, f32 arg1)
{
    func_800E8CB0(id)->unk8 = arg1;
}

void func_800E8D5C(u8 id, void* keys, s16 count)
{
    unkStruct800E8CB0* entry;

    entry = func_800E8CB0(id);
    entry->unk2 = count;
    rare_memcpy(entry->unk10, keys, count * 8);
    func_800E8E3C(entry);
}

void func_800E8DB0(u8 id, s32 arg1)
{
    func_800E8CB0(id)->unk0 = arg1;
}

void func_800E8DE4(unkStruct800E8CB0* entry, f32 dt)
{
    f32 step = dt / entry->unk8;

    entry->unk4 += step;
    entry->unk4 -= (s32)entry->unk4;
    func_800E8E3C(entry);
}

void func_800E8E3C(unkStruct800E8CB0* entry)
{
    entry->unkC = func_800F3780(entry->unk4, entry->unk10, entry->unk2);
}

void func_800E8E70(void* dst, s32 rom_addr, s32 size, s32 arg3)
{
    if (arg3 == 0) {
        osWritebackDCache(dst, size);
        osPiStartDma((OSIoMesg*)func_80012F6C(), OS_MESG_PRI_HIGH, OS_READ, rom_addr, dst, size, (OSMesgQueue*)func_80012F60());
        osRecvMesg((OSMesgQueue*)func_80012F60(), NULL, OS_MESG_BLOCK);
        osInvalDCache(dst, size);
    } else {
        osWritebackDCache(dst, size);
        osPiStartDma((OSIoMesg*)func_80012EF4(), OS_MESG_PRI_HIGH, OS_READ, rom_addr, dst, size, (OSMesgQueue*)func_80012EE8());
        osRecvMesg((OSMesgQueue*)func_80012EE8(), NULL, OS_MESG_BLOCK);
        osInvalDCache(dst, size);
    }
}

ALADPCMloop* func_800E8F68(unkStruct800E9320* sound)
{
    if (sound->unk18.loop.start != sound->unk18.loop.end) {
        return &sound->unk18.loop;
    }
    return NULL;
}

void func_800E8F8C(s32 slot, s32 program, s32 index, s32 arg3)
{
    s32 rom_addr;
    s32 n;
    unkStruct800E9320* sound;

    n = D_80132560[program] + index;
    rom_addr = D_80123524 + n * sizeof(unkStruct800E9320);
    func_800E8E70(&D_8012D690.unk2D0, rom_addr, sizeof(unkStruct800E9320), arg3);
    sound = &D_8012D690.unk3A8[slot];
    rare_memcpy(sound, &D_8012D690.unk2D0, sizeof(unkStruct800E9320));
    sound->unk18.base += (s32)unknown3_ROM_START;
}

s16 func_800E9048(void)
{
    return D_8012D690.unk4650;
}

s16 func_800E9054(s32 program)
{
    return D_8012D690.unk4658[program].unkE;
}

void func_800E9070(unkStruct800E9320* sound, s32 arg1)
{
    D_8012D690.unk0[sound - D_8012D690.unk3A8]++;
}

void func_800E90A4(unkStruct800E9320* sound, s32 arg1)
{
    D_8012D690.unk0[sound - D_8012D690.unk3A8]--;
}

unkStruct800E9320* func_800E90D8(s32 program, s32 index, s32 arg2)
{
    s32 i;
    s32 slot;
    s32 n;

    n = D_80132560[program] + index;
    slot = D_80132650[n][arg2];
    if (slot != 0xFF) {
        D_8012D690.unk50[slot] = func_8001211C();
        return &D_8012D690.unk3A8[slot];
    }
    if (D_8012D690.unk4EC8[arg2] >= D_80123514[arg2] - D_8012351C[arg2]) {
        func_800E95AC(0, arg2);
        if (D_8012D690.unk4EC8[arg2] >= D_80123514[arg2] - D_8012351C[arg2]) {
            D_8012D690.unk50[D_8012351C[arg2]] = func_8001211C();
            return &D_8012D690.unk3A8[D_8012351C[arg2]];
        }
    }
    for (i = D_8012351C[arg2]; i < D_80123514[arg2]; i++) {
        if (D_8012D690.unk190[i] == -1) {
            break;
        }
    }
    func_800E8F8C(i, program, index, arg2);
    D_8012D690.unk190[i] = program;
    D_8012D690.unk230[i] = index;
    D_8012D690.unk50[i] = func_8001211C();
    D_8012D690.unk4EC8[arg2]++;
    D_80132650[n][arg2] = i;
    return &D_8012D690.unk3A8[i];
}

unkStruct800E9320* func_800E9300(s32 arg0,s32 arg1)
{
    return func_800E90D8(arg0,arg1,0x1);
}

unkStruct800E9320* func_800E9320(s32 arg0, s32 arg1)
{
    return func_800E90D8(arg0, arg1, 0);
}

void func_800E9340(InstrumentEntry* dst, s32 program, s32 arg2)
{
    s32 rom_addr = (s32)unknown2_ROM_START + 8 + program * sizeof(InstrumentEntry);

    func_800E8E70(dst, rom_addr, sizeof(InstrumentEntry), arg2);
    rare_memcpy(&D_8012D690.unk4658[program], dst, sizeof(InstrumentEntry));
}

InstrumentEntry* func_800E93AC(s32 program)
{
    return &D_8012D690.unk4658[program];
}

void func_800E93CC(s32 arg0)
{
    func_800E8E70(&D_8012D690.unk4650, (s32)unknown2_ROM_START, 8, arg0);
    D_80123524 = (D_8012D690.unk4650 * sizeof(InstrumentEntry) + 8 + 3) & ~3;
    D_80123524 += (s32)unknown2_ROM_START;
}

void func_800E9438(s32 arg0)
{
    InstrumentEntry* inst;
    s32 i;
    s32 total;

    total = 0;
    inst = heap_alloc(sizeof(InstrumentEntry));
    for (i = 0; i < D_8012D690.unk4650; i++) {
        func_800E9340(inst, i, arg0);
        D_80132560[i] = total;
        total += inst->unkE;
    }
    heap_free(inst);
}

// Resets both wave caches and the lookup table.
void func_800E94E4(void)
{
    static struct {
        s32 unk_0;
        s32 unk_4;
    } D_80132558;
    s32 i;
    for (i = 0; i < 79; i++) {
        (*((local_type *) ((u8 *)&D_8012D690))).refcount[i] = 0;
        (*((local_type *) ((u8 *)&D_8012D690))).last_used[i] = 0;
        (*((local_type *) ((u8 *)&D_8012D690))).bank_id[i] = -1;
        (*((local_type *) ((u8 *)&D_8012D690))).item_id[i] = -1;
    }
    for (D_80132558.unk_0 = 0, D_80132558.unk_4 = 0, i = 0; i < 940; i++) {
        ((u8 (*)[2])&D_80132650)[i][0] = 255;
        ((u8 (*)[2])&D_80132650)[i][1] = 255;
    }
}

void func_800E9574(void)
{
    func_800E94E4();
    func_800E93CC(0);
    func_800E9438(0);
    D_80123510 = 1;
}

// Evicts unreferenced entries of a pool that are older than min_age.
void func_800E95AC(min_age, pool) u32 min_age;
s32 pool;
{
    s32 now;
    s32 i;
    s16 bank_id;
    s32 first, end, key;
    s16 empty_id;
    now = func_8001211C();
    empty_id = -1;
    first = ((s32 *)&D_8012351C)[pool];
    end = ((s32 *)&D_80123514)[pool];
    for (i = first; i < end; i++) {
        bank_id = (*((CacheState *) ((u8 *)&D_8012D690))).bank_id[i];
        if (empty_id == bank_id)
            continue;
        if ((*((CacheState *) ((u8 *)&D_8012D690))).refcount[i] != 0)
            continue;
        if (min_age >= (u32) (now - (*((CacheState *) ((u8 *)&D_8012D690))).last_used[i]))
            continue;
        key = ((u16 *)&D_80132560)[bank_id] + (*((CacheState *) ((u8 *)&D_8012D690))).item_id[i];
        ((u8(*)[2]) ((u8 (*)[2])&D_80132650))[key][pool] = 255;
        (*((CacheState *) ((u8 *)&D_8012D690))).bank_id[i] = empty_id;
        (*((CacheState *) ((u8 *)&D_8012D690))).used_count[pool]--;
    }
}

void func_800E96B0(s32 arg0)
{
    func_800E95AC(200, arg0);
}
