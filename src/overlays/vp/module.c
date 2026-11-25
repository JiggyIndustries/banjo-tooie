#include "vp/module.h"

void func_808005C4_vpmodule(VpModule* mod, DbVpl* vpl, void* vtxList);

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
void vpmodule_entrypoint_3(VpModule *mod, DbVpl *hdr, void *out)
{
    s32 pad;
    VpModuleEntry *fx_end;
    DbVplBlock *groups;
    DbVplBlock *group;
    DbVplBlock *groups_end;
    VpModuleEntry *fx;
    Vtx *scratch;
    Vtx *scratch_end;
    DbVplEntry *def;
    DbVplRange *sub;
    u8 *key;
    u8 *key_end;
    Vtx *dst;
    s32 group_idx;

    groups = (DbVplBlock *) ((u8 *) hdr + hdr->blockOffset);
    groups_end = groups + hdr->blockCount;
    fx_end = hdr->count + mod->entries;
    for (group = groups; group < groups_end; group++) {
        if (!group->unk3) {
            continue;
        }
        if (!func_800E3DC0(group->unk4, group->unkA)) {
            continue;
        }
        scratch = (Vtx *) ((u8 *) mod + mod->bufOffset);
        aligned8_memcpy(scratch, (Vtx *) ((u8 *) mod + mod->vtxOffset) + group->unk0, group->unk2 * sizeof(Vtx));
        group_idx = group - groups;
        for (fx = mod->entries; fx < fx_end; fx++) {
            def = (DbVplEntry *) ((u8 *) hdr + hdr->offsets[fx->index]);
            sub = def->ranges + group_idx;
            if (sub->unk2 == 0) {
                continue;
            }
            key = (u8 *) &def->ranges[hdr->blockCount] + sub->unk0;
            key_end = key + sub->unk2;
            for (; key < key_end; key += 2) {
                D_808008C0_vpmodule[fx->type].apply(fx->data, group_idx, scratch + key[1], key[0]);
            }
        }
        dst = (Vtx *) ((u8 *) out + 0x18);
        scratch_end = scratch + group->unk2;
        for (; scratch < scratch_end; scratch++) {
            aligned8_memcpy(dst + (scratch->v.flag & 0x7FFF), scratch, sizeof(Vtx));
        }
        group->unk3 = 0;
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
