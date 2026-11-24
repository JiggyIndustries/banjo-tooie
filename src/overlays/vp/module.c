#include "vp/module.h"

void func_808005C4_vpmodule(VpModule* mod, DbVpl* vpl, void* vtxList);

typedef struct {
    u8 type;
    u8 enabled;
    s16 idx;
    void *payload;
} VMEntry;
typedef struct {
    s32 base_vtx_off;
    s32 scratch_off;
    VMEntry entries[1];
} VMList;
typedef struct {
    u8 pad0[0x14];
    s32 group_count;
    u8 pad18[4];
    s32 groups_off;
    u8 pad20[0xC];
    s32 effect_count;
} VMHeader;
// Vertex group record (0x14 bytes): dirty flag and AABB bounds for the frustum test.
typedef struct {
    s16 first_vtx;
    u8 vtx_count;
    u8 dirty;
    u8 bbox_min[6];
    u8 bbox_max[10];
} VMTrack;
typedef struct {
    u16 key_off;
    u16 key_count;
} VMSub;
// TU-NOTE: the overlay's .data is defined here in C. The table holds pointers to functions of
// this file, and IDO's assembler schedules some of them differently unless it is in the same
// unit. Values taken from the ROM. Records of 5 callbacks: create, update, destroy, apply, init.
extern void _vplight_entrypoint_0();
extern void _vplight_entrypoint_2();
extern void _vplight_entrypoint_1();
extern void _vplight_entrypoint_3();
extern void _vplight_entrypoint_4();
extern void _vpwibble_entrypoint_0();
extern void _vpwibble_entrypoint_2();
extern void _vpwibble_entrypoint_1();
extern void _vpwibble_entrypoint_3();
extern void _vpflicker_entrypoint_0();
extern void _vpflicker_entrypoint_2();
extern void _vpflicker_entrypoint_1();
extern void _vpflicker_entrypoint_3();
extern void _vpglow_entrypoint_0();
extern void _vpglow_entrypoint_2();
extern void _vpglow_entrypoint_1();
extern void _vpglow_entrypoint_3();
extern void _vpscroll_entrypoint_0();
extern void _vpscroll_entrypoint_2();
extern void _vpscroll_entrypoint_1();
extern void _vpscroll_entrypoint_3();

VpModuleType D_808008C0_vpmodule[5] = {{_vplight_entrypoint_0, _vplight_entrypoint_2, _vplight_entrypoint_1, _vplight_entrypoint_3,
    _vplight_entrypoint_4}, {_vpwibble_entrypoint_0, _vpwibble_entrypoint_2, _vpwibble_entrypoint_1,
    _vpwibble_entrypoint_3, NULL}, {_vpflicker_entrypoint_0, _vpflicker_entrypoint_2,
    _vpflicker_entrypoint_1, _vpflicker_entrypoint_3, NULL}, {_vpglow_entrypoint_0,
    _vpglow_entrypoint_2, _vpglow_entrypoint_1, _vpglow_entrypoint_3, NULL}, {_vpscroll_entrypoint_0,
    _vpscroll_entrypoint_2, _vpscroll_entrypoint_1, _vpscroll_entrypoint_3, NULL}};

s32 func_80800000_vpmodule(s32 id)
{
    if (id == 0) {
        return 0;
    }
    if ((id >= 1200 && id < 1700) || (id >= 2100 && id < 2200)) {
        return 1;
    }
    if (id >= 200 && id < 300) {
        return 2;
    }
    if (id >= 500 && id < 600) {
        return 3;
    }
    if (id >= 100 && id < 200) {
        return 4;
    }
    return -1;
}

VpModule* vpmodule_entrypoint_0(DbVpl* vpl, void* vtxList, s32 rgb[3])
{
    VpModule* mod;
    s32 count;
    s32 size;
    s32 i;
    s32 type;
    VpModuleEntry* entry;
    DbVplEntry* vplEntry;
    u8* vtx;

    count = vpl->count;
    if (count == 0) {
        return NULL;
    }
    size = count * sizeof(VpModuleEntry) + 8;
    while (size & 0xF) {
        size++;
    }
    size = size + vpl->unk20 * sizeof(Vtx) + vpl->unk22 * sizeof(Vtx);
    mod = heap_alloc(size);
    entry = mod->entries;
    for (i = 0; i < count; i++, entry++) {
        vplEntry = (DbVplEntry*)(vpl->offsets[i] + (s32)vpl);
        type = func_80800000_vpmodule(vplEntry->id);
        entry->type = type;
        entry->active = TRUE;
        entry->index = i;
        entry->data = D_808008C0_vpmodule[type].init(vpl, vplEntry);
    }
    vtx = (u8*)entry;
    while ((s32)vtx & 0xF) {
        vtx++;
    }
    mod->vtxOffset = vtx - (u8*)mod;
    _dbvpl_entrypoint_1((s32)vpl, (Vtx*)vtx, vtxList, rgb);
    mod->bufOffset = mod->vtxOffset + vpl->unk20 * sizeof(Vtx);
    func_808005C4_vpmodule(mod, vpl, vtxList);
    return mod;
}

void vpmodule_entrypoint_1(VpModule* mod, DbVpl* vpl)
{
    VpModuleEntry* entry;
    VpModuleEntry* end;

    entry = mod->entries;
    end = vpl->count + mod->entries;
    for (; entry < end; entry++) {
        D_808008C0_vpmodule[entry->type].free(entry->data);
    }
    heap_free(mod);
}

void vpmodule_entrypoint_2(VpModule* mod, DbVpl* vpl)
{
    VpModuleEntry* entry;
    VpModuleEntry* end;

    end = vpl->count + mod->entries;
    for (entry = mod->entries; entry < end; entry++) {
        if (entry->active) {
            D_808008C0_vpmodule[entry->type].update(entry->data, vpl);
        }
    }
}

// Draw step: for each dirty, visible vertex group, copies it to the scratch buffer, applies
// all effects, and scatters the result into the output vertex buffer.
void vpmodule_entrypoint_3(VMList *mod, VMHeader *hdr, u8 *out)
{
    s32 pad;
    VMEntry *fx_end;
    VMTrack *groups;
    VMTrack *group;
    VMTrack *groups_end;
    VMEntry *fx;
    u8 *scratch;
    u8 *scratch_end;
    u8 *def;
    VMSub *sub;
    u8 *key;
    u8 *key_end;
    u8 *dst;
    s32 group_idx;

    groups = (VMTrack *) ((u8 *) hdr + hdr->groups_off);
    groups_end = groups + hdr->group_count;
    fx_end = (VMEntry *) ((hdr->effect_count * sizeof(VMEntry)) + (u8 *) mod + 8);
    for (group = groups; group < groups_end; group++) {
        if (!group->dirty) {
            continue;
        }
        if (!func_800E3DC0(group->bbox_min, group->bbox_max)) {
            continue;
        }
        scratch = (u8 *) mod + mod->scratch_off;
        aligned8_memcpy(scratch, (u8 *) mod + mod->base_vtx_off + group->first_vtx * 16, group->vtx_count * 16);
        group_idx = group - groups;
        for (fx = mod->entries; fx < fx_end; fx++) {
            def = (u8 *) hdr + *((s32 *) ((u8 *) hdr + 0x30) + fx->idx);
            sub = (VMSub *) (def + 0x14) + group_idx;
            if (sub->key_count == 0) {
                continue;
            }
            key = (u8 *) ((s32 *) def + hdr->group_count) + sub->key_off + 0x14;
            key_end = key + sub->key_count;
            for (; key < key_end; key += 2) {
                D_808008C0_vpmodule[fx->type].apply(fx->payload, group_idx, scratch + key[1] * 16, key[0]);
            }
        }
        dst = out + 0x18;
        scratch_end = scratch + group->vtx_count * 16;
        for (; scratch < scratch_end; scratch += 16) {
            aligned8_memcpy(dst + (*(u16 *) (scratch + 6) & 0x7FFF) * 16, scratch, 16);
        }
        group->dirty = 0;
    }
}

void func_808005C4_vpmodule(VpModule* mod, DbVpl* vpl, void* vtxList)
{
    VpModuleEntry* entry;
    VpModuleEntry* entriesEnd;
    DbVplBlock* blocks;
    DbVplBlock* block;
    DbVplBlock* blocksEnd;
    DbVplEntry* vplEntry;
    DbVplRange* range;
    Vtx* buf;
    Vtx* bufEnd;
    Vtx* dst;
    u8* p;
    u8* pEnd;
    s32 count;
    s32 idx;
    s32 pad;

    blocks = (DbVplBlock*)((s32)vpl + vpl->blockOffset);
    blocksEnd = vpl->blockCount + blocks;
    entriesEnd = vpl->count + mod->entries;
    for (block = blocks; block < blocksEnd; block++) {
        buf = (Vtx*)((s32)mod + mod->bufOffset);
        aligned8_memcpy(buf, (Vtx*)((s32)mod + mod->vtxOffset) + block->unk0, block->unk2 * sizeof(Vtx));
        for (entry = mod->entries; entry < entriesEnd; entry++) {
            if (D_808008C0_vpmodule[entry->type].bake == NULL) {
                continue;
            }
            vplEntry = (DbVplEntry*)(vpl->offsets[entry->index] + (s32)vpl);
            range = &vplEntry->ranges[(block - blocks)];
            if (range->unk2 != 0) {
                p = (u8*)&vplEntry->ranges[vpl->blockCount] + range->unk0;
                pEnd = p + range->unk2;
                for (; p < pEnd; p++) {
                    count = *p++;
                    idx = *p;
                    D_808008C0_vpmodule[entry->type].bake(&buf[idx], count);
                }
            }
        }
        aligned8_memcpy((Vtx*)((s32)mod + mod->vtxOffset) + block->unk0, buf, block->unk2 * sizeof(Vtx));
        dst = (Vtx*)((s32)vtxList + 0x18);
        bufEnd = buf + block->unk2;
        for (; buf < bufEnd; buf++) {
            aligned8_memcpy(&dst[buf->v.flag & 0x7FFF], buf, sizeof(Vtx));
        }
    }
}

s32 vpmodule_entrypoint_4(VpModule* mod, DbVpl* vpl, s32 id, s32 active)
{
    VpModuleEntry* entry;
    VpModuleEntry* end;
    DbVplEntry* vplEntry;

    entry = mod->entries;
    end = vpl->count + mod->entries;
    for (; entry < end; entry++) {
        vplEntry = (DbVplEntry*)(vpl->offsets[entry->index] + (s32)vpl);
        if (id == vplEntry->id) {
            entry->active = active;
            return TRUE;
        }
    }
    return FALSE;
}
