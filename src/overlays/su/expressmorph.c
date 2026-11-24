#include "su/expressmorph.h"

typedef struct {
    void *rows;
    u8 pad_4[3];
    u8 weight_count;
    u32 unk_8;
} MorphPreset_suexpressmorph_entrypoint_0;

// TU-NOTE: the overlay .data is defined here in C, values taken from the ROM.
// D_80801324 = D_80801320 + 0x4 and D_80801328 = D_80801320 + 0x8 are linker symbols
// (undefined_syms.us.txt). The extern D_8080132C is declared as u32[] over the object below.
u32 D_808007E0_suexpressmorph[108] = {
    0x0,        0xBF800000, 0xBF800000, 0xBF800000, 0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x3E19999A, 0x0,        0xBF800000, 0xBF800000, 0x3EB33333, 0x3EB33333,
    0x0,        0x0,        0x20000,    0x0,        0x3F800000, 0xBF800000, 0xBF800000, 0x3EB33333,
    0x3EB33333, 0x0,        0x0,        0x30000,    0x3F800000, 0x0,        0xBF800000, 0xBF800000,
    0x3EB33333, 0x3EB33333, 0x0,        0x0,        0x40000,    0xBF800000, 0xBF800000, 0xBF800000,
    0xBF800000, 0x3EB33333, 0x3EB33333, 0x0,        0x0,        0x50000,    0xBF800000, 0xBF800000,
    0xBF800000, 0xBF800000, 0x3EB33333, 0x3EB33333, 0x0,        0x0,        0xC0000,    0xBF800000,
    0xBF800000, 0x3F800000, 0xBF800000, 0x0,        0x0,        0x3E800000, 0x0,        0xD0000,
    0xBF800000, 0xBF800000, 0x0,        0xBF800000, 0x0,        0x0,        0x3E800000, 0x0,
    0x0,        0x0,        0x0,        0x0,        0x0,        0x3EB33333, 0x3EB33333, 0x0,
    0x0,        0xE0000,    0x3F800000, 0x0,        0x0,        0x0,        0x3EB33333, 0x3EB33333,
    0x0,        0x0,        0xF0000,    0x0,        0x3F800000, 0x0,        0x0,        0x3EB33333,
    0x3EB33333, 0x0,        0x0,        0x100000,   0x3F800000, 0x3F000000, 0x0,        0x0,
    0x3EB33333, 0x3EB33333, 0x0,        0x0};
u32 D_80800990_suexpressmorph[36] = {
    0x0,        0xBF800000, 0xBF800000, 0xBF800000, 0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x0,        0xBF800000, 0xBF800000, 0xBF800000, 0x3EB33333, 0x3EB33333,
    0x3EB33333, 0x3EB33333, 0x20000,    0x3F000000, 0xBF800000, 0xBF800000, 0xBF800000, 0x3EB33333,
    0x3EB33333, 0x3EB33333, 0x3EB33333, 0x30000,    0x3F800000, 0xBF800000, 0xBF800000, 0xBF800000,
    0x3EB33333, 0x3EB33333, 0x3EB33333, 0x3EB33333};
u32 D_80800A20_suexpressmorph[45] = {
    0x0,        0x0,        0x0,        0x0,        0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x0,        0x0,        0x0,        0xBF800000, 0x3EB33333, 0x3EB33333,
    0x3EB33333, 0x3EB33333, 0x20000,    0x3F800000, 0x0,        0x0,        0xBF800000, 0x3E19999A,
    0x3E19999A, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x3F800000, 0x0,        0xBF800000,
    0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x40000,    0x0,        0x0,        0x3F800000,
    0xBF800000, 0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333};
u32 D_80800AD4_suexpressmorph[63] = {
    0x0,        0x0,        0x0,        0xBF800000, 0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x0,        0x0,        0xBF800000, 0xBF800000, 0x3E19999A, 0x3E19999A,
    0x3EB33333, 0x3EB33333, 0x20000,    0x3F800000, 0x0,        0xBF800000, 0xBF800000, 0x3E19999A,
    0x3E19999A, 0x3EB33333, 0x3EB33333, 0x30000,    0x0,        0x3F800000, 0xBF800000, 0xBF800000,
    0x3E19999A, 0x3E19999A, 0x3EB33333, 0x3EB33333, 0x40000,    0x0,        0x3F800000, 0xBF800000,
    0xBF800000, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x3EB33333, 0x50000,    0x0,        0x3F800000,
    0xBF800000, 0xBF800000, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x3EB33333, 0x60000,    0x0,
    0x3F800000, 0xBF800000, 0xBF800000, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x3EB33333};
u32 D_80800BD0_suexpressmorph[45] = {
    0x0,        0x0,        0x0,        0x0,        0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x0,        0x0,        0x3F800000, 0xBF800000, 0x3E19999A, 0x3E19999A,
    0x3E19999A, 0x3EB33333, 0x20000,    0x3F800000, 0x0,        0x0,        0xBF800000, 0x3E19999A,
    0x3E19999A, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x3F800000, 0x0,        0xBF800000,
    0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x40000,    0x3F800000, 0x0,        0x0,
    0xBF800000, 0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333};
u32 D_80800C84_suexpressmorph[45] = {
    0x0,        0x3F800000, 0x0,        0x0,        0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x3F800000, 0x0,        0x0,        0xBF800000, 0x3E19999A, 0x3E19999A,
    0x3E19999A, 0x3EB33333, 0x20000,    0x0,        0x3F800000, 0x0,        0xBF800000, 0x3E19999A,
    0x3E19999A, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x0,        0x3F800000, 0xBF800000,
    0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x40000,    0x0,        0x3F800000, 0x0,
    0xBF800000, 0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333};
u32 D_80800D38_suexpressmorph[45] = {
    0x0,        0x3E4CCCCD, 0x0,        0x0,        0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x3E4CCCCD, 0x0,        0x0,        0xBF800000, 0x3E19999A, 0x3E19999A,
    0x3E19999A, 0x3EB33333, 0x20000,    0x0,        0x3F800000, 0x0,        0xBF800000, 0x3E19999A,
    0x3E19999A, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x3F800000, 0x3F000000, 0xBF800000,
    0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x40000,    0x0,        0x3F800000, 0x0,
    0xBF800000, 0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333};
u32 D_80800DEC_suexpressmorph[54] = {
    0x0,        0x3E4CCCCD, 0x0,        0x0,        0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x3E4CCCCD, 0x0,        0x0,        0xBF800000, 0x3E19999A, 0x3E19999A,
    0x3E19999A, 0x3EB33333, 0x20000,    0x0,        0x3F800000, 0x0,        0xBF800000, 0x3E19999A,
    0x3E19999A, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x0,        0x3F800000, 0xBF800000,
    0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x40000,    0x0,        0x3F800000, 0x0,
    0xBF800000, 0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x50000,    0x0,        0x0,
    0x3F800000, 0xBF800000, 0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333};
u32 D_80800EC4_suexpressmorph[45] = {
    0x0,        0x3F4CCCCD, 0x0,        0xBF800000, 0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x3F4CCCCD, 0x0,        0xBF800000, 0xBF800000, 0x3E19999A, 0x3E19999A,
    0x3E19999A, 0x3EB33333, 0x20000,    0x0,        0x3F800000, 0xBF800000, 0xBF800000, 0x3E19999A,
    0x3E19999A, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x3F4CCCCD, 0xBF800000, 0xBF800000,
    0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x40000,    0x0,        0x3F800000, 0xBF800000,
    0xBF800000, 0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333};
u32 D_80800F78_suexpressmorph[45] = {
    0x0,        0x3E99999A, 0x0,        0xBF800000, 0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x3F4CCCCD, 0x0,        0xBF800000, 0xBF800000, 0x3DCCCCCD, 0x3DCCCCCD,
    0x3E19999A, 0x3EB33333, 0x20000,    0x0,        0x3F666666, 0xBF800000, 0xBF800000, 0x3DCCCCCD,
    0x3DCCCCCD, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x3F666666, 0xBF800000, 0xBF800000,
    0x3DCCCCCD, 0x3DCCCCCD, 0x3E19999A, 0x3EB33333, 0x40000,    0x0,        0x3F4CCCCD, 0xBF800000,
    0xBF800000, 0x3DCCCCCD, 0x3DCCCCCD, 0x3E19999A, 0x3EB33333};
u32 D_8080102C_suexpressmorph[45] = {
    0x0,        0x0,        0x0,        0x0,        0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x0,        0x0,        0x0,        0xBF800000, 0x3DCCCCCD, 0x3DCCCCCD,
    0x3E19999A, 0x3EB33333, 0x20000,    0x0,        0x3F4CCCCD, 0x0,        0xBF800000, 0x3DCCCCCD,
    0x3DCCCCCD, 0x3E19999A, 0x3EB33333, 0x30000,    0x3F4CCCCD, 0x0,        0x0,        0xBF800000,
    0x3DCCCCCD, 0x3DCCCCCD, 0x3E19999A, 0x3EB33333, 0x40000,    0x0,        0x0,        0x3F666666,
    0xBF800000, 0x3DCCCCCD, 0x3DCCCCCD, 0x3E19999A, 0x3EB33333};
u32 D_808010E0_suexpressmorph[45] = {
    0x0,        0x0,        0x0,        0xBF800000, 0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x0,        0x0,        0xBF800000, 0xBF800000, 0x3DCCCCCD, 0x3DCCCCCD,
    0x3E19999A, 0x3EB33333, 0x20000,    0x3DCCCCCD, 0x3F800000, 0xBF800000, 0xBF800000, 0x3DCCCCCD,
    0x3DCCCCCD, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x3F800000, 0xBF800000, 0xBF800000,
    0x3DCCCCCD, 0x3DCCCCCD, 0x3E19999A, 0x3EB33333, 0x40000,    0x3F800000, 0x0,        0xBF800000,
    0xBF800000, 0x3DCCCCCD, 0x3DCCCCCD, 0x3E19999A, 0x3EB33333};
u32 D_80801194_suexpressmorph[54] = {
    0x0,        0x0,        0x0,        0x3F000000, 0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x0,        0x0,        0x3F800000, 0xBF800000, 0x3DCCCCCD, 0x3DCCCCCD,
    0x3E19999A, 0x3EB33333, 0x20000,    0x3F000000, 0x0,        0x0,        0xBF800000, 0x3DCCCCCD,
    0x3DCCCCCD, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x3F800000, 0x0,        0xBF800000,
    0x3DCCCCCD, 0x3DCCCCCD, 0x3E19999A, 0x3EB33333, 0x40000,    0x3F000000, 0x0,        0x0,
    0xBF800000, 0x3DCCCCCD, 0x3DCCCCCD, 0x3E19999A, 0x3EB33333, 0x50000,    0x3F000000, 0x3F000000,
    0x0,        0xBF800000, 0x3DCCCCCD, 0x3DCCCCCD, 0x3E19999A, 0x3EB33333};
u32 D_8080126C_suexpressmorph[45] = {
    0x0,        0x0,        0x0,        0x3F000000, 0xBF800000, 0x0,        0x0,        0x0,
    0x0,        0x10000,    0x0,        0x0,        0x3F800000, 0xBF800000, 0x3E19999A, 0x3E19999A,
    0x3E19999A, 0x3EB33333, 0x20000,    0x3F800000, 0x0,        0x0,        0xBF800000, 0x3E19999A,
    0x3E19999A, 0x3E19999A, 0x3EB33333, 0x30000,    0x0,        0x3F800000, 0x0,        0xBF800000,
    0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333, 0x40000,    0x3F800000, 0x0,        0x0,
    0xBF800000, 0x3E19999A, 0x3E19999A, 0x3E19999A, 0x3EB33333};
ExpressMorphInfo D_80801320_suexpressmorph[1] = {{D_80800990_suexpressmorph, 42, 4, 1, 0}};
u32 D_8080132C_suexpressmorph[49] = {(u32) &D_808007E0_suexpressmorph,
                                     0x360803,
                                     0x0,
                                     (u32) &D_80800AD4_suexpressmorph,
                                     0x790702,
                                     0x0,
                                     (u32) &D_80800D38_suexpressmorph,
                                     0x7A0503,
                                     0x0,
                                     (u32) &D_80800BD0_suexpressmorph,
                                     0x7C0503,
                                     0x0,
                                     (u32) &D_80800C84_suexpressmorph,
                                     0x7D0503,
                                     0x1000000,
                                     (u32) &D_80800EC4_suexpressmorph,
                                     0x7E0502,
                                     0x0,
                                     (u32) &D_80800A20_suexpressmorph,
                                     0x7F0503,
                                     0x0,
                                     (u32) &D_80800F78_suexpressmorph,
                                     0x800502,
                                     0x1000000,
                                     (u32) &D_80800DEC_suexpressmorph,
                                     0x7B0603,
                                     0x0,
                                     (u32) &D_80800A20_suexpressmorph,
                                     0xAB0503,
                                     0x0,
                                     (u32) &D_80800F78_suexpressmorph,
                                     0x220502,
                                     0x0,
                                     (u32) &D_80800F78_suexpressmorph,
                                     0x4D0502,
                                     0x1000000,
                                     (u32) &D_8080102C_suexpressmorph,
                                     0xAE0503,
                                     0x0,
                                     (u32) &D_808010E0_suexpressmorph,
                                     0x400503,
                                     0x1000000,
                                     (u32) &D_80801194_suexpressmorph,
                                     0x6F0603,
                                     0x0,
                                     (u32) &D_8080126C_suexpressmorph,
                                     0xAF0503,
                                     0x0,
                                     0x0};

s32 func_80800000_suexpressmorph(s32 id)
{
    s32 i;

    for (i = 0; i < 17; i++) {
        if (id == D_80801320_suexpressmorph[i].id) {
            return i;
        }
    }
    return -1;
}

// Returns the block size for a preset id (weights and hold timers).
s32 suexpressmorph_entrypoint_0(id)
s16 id;
{
    s32 index;
    s32 size;

    index = func_80800000_suexpressmorph(id);
    if (index == -1) {
        return 0;
    }
    size = ((MorphPreset_suexpressmorph_entrypoint_0 *)&D_80801320_suexpressmorph)[index].weight_count * 4;
    size += 8;
    size += ((MorphPreset_suexpressmorph_entrypoint_0 *)&D_80801320_suexpressmorph)[index].weight_count * 4;
    return size;
}

void func_808000EC_suexpressmorph(f32* target, ExpressMorph* morph)
{
    s32 i;
    f32* values;
    f32* timers;

    values = morph->values;
    timers = values + D_80801320_suexpressmorph[morph->index].valueCount;
    for (i = 0; i < D_80801320_suexpressmorph[morph->index].valueCount; i++) {
        if (*timers <= 0) {
            target[i] = D_80801320_suexpressmorph[morph->index].frames[morph->frame].target[i];
        } else {
            *timers -= time_getDelta();
        }
        if (target[i] < values[i]) {
            values[i] += (target[i] - values[i]) * 0.2f;
            if (values[i] < 0.0f) {
                values[i] = 0.0f;
            }
        } else if (values[i] < target[i]) {
            values[i] += (target[i] - values[i]) * 0.2f;
            if (1.0f < values[i]) {
                values[i] = 1.0f;
            }
        }
        timers++;
    }
}

void func_808002BC_suexpressmorph(f32* target, ExpressMorph* morph)
{
    f32* values;
    f32* timers;
    s32 key;
    s32 pad;
    s32 i;
    s32 frame;

    frame = -1;
    values = morph->values;
    timers = values + D_80801320_suexpressmorph[morph->index].valueCount;
    if (func_800D52F4() == morph->id) {
        key = func_800D52A4() + 1;
        for (i = 0; i < D_80801320_suexpressmorph[morph->index].frameCount; i++) {
            if (key == D_80801320_suexpressmorph[morph->index].frames[i].id) {
                frame = i;
            }
        }
        if (func_800D5298()) {
            for (i = 0; i < D_80801320_suexpressmorph[morph->index].valueCount; i++) {
                if (D_80801320_suexpressmorph[morph->index].frames[frame].target[i] != -1.0f) {
                    if (*timers < D_80801320_suexpressmorph[morph->index].frames[frame].delay[i]) {
                        *timers = D_80801320_suexpressmorph[morph->index].frames[frame].delay[i];
                        target[i] = D_80801320_suexpressmorph[morph->index].frames[frame].target[i];
                    }
                }
                timers++;
            }
        } else {
            for (i = 0; i < D_80801320_suexpressmorph[morph->index].valueCount; i++) {
                if (D_80801320_suexpressmorph[morph->index].frames[frame].target[i] != -1.0f) {
                    target[i] = D_80801320_suexpressmorph[morph->index].frames[frame].target[i];
                }
            }
        }
    }
}

void suexpressmorph_entrypoint_1(ExpressMorph* morph)
{
    f32 target[4];
    s32 i;

    for (i = 0; i < D_80801320_suexpressmorph[morph->index].valueCount; i++) {
        target[i] = D_80801320_suexpressmorph[morph->index].frames[morph->frame].target[i];
    }
    func_808002BC_suexpressmorph(target, morph);
    func_808000EC_suexpressmorph(target, morph);
}

void suexpressmorph_entrypoint_2(ExpressMorph* morph, Actor* actor)
{
    DbMorphVtxList* vtxList;
    void* model;
    void* baseList;
    s32 pad;
    DbMorph* morphData;

    model = func_80103AA0(actor->unk0);
    if (model != NULL) {
        vtxList = func_80103CDC(actor, model);
        if (vtxList != NULL) {
            baseList = (void*)func_800B2840(model);
            morphData = func_800B2768(model);
            _dbmorph_entrypoint_3(morphData, vtxList, baseList, morph->unk6, morph->values);
            if (D_80801320_suexpressmorph[morph->index].flags & 1) {
                vtxList->morphed = TRUE;
                _dbmorph_entrypoint_4(morphData, vtxList, baseList, morph->unk6, (void*)func_800AE080(actor->unk0->unk10));
            }
        }
    }
}

void suexpressmorph_entrypoint_3(ExpressMorph* morph, s16 id)
{
    morph->id = id;
    morph->index = func_80800000_suexpressmorph(morph->id);
}

void suexpressmorph_entrypoint_4(ExpressMorph* morph, s32 arg1)
{
    morph->unk6 = arg1;
}

void suexpressmorph_entrypoint_5(ExpressMorph* morph, s16 id)
{
    s32 i;
    f32* values;
    f32* timers;

    suexpressmorph_entrypoint_3(morph, id);
    morph->frame = 0;
    morph->unk6 = 1;
    values = morph->values;
    timers = values + D_80801320_suexpressmorph[morph->index].valueCount;
    for (i = 0; i < D_80801320_suexpressmorph[morph->index].valueCount; i++) {
        *values++ = 0.0f;
        *timers++ = 0.0f;
    }
}
