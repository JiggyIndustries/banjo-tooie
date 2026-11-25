#include "common.h"
#include "core1/heap.h"
#include "core2/1E8D2C0.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "memory.h"

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s16 radius;
    /* 0x0E */ s16 half_height;
    /* 0x10 */ f32 radius_sq;
    /* 0x14 */ u32 type : 11;
    /* 0x15 */ u32 flag_a : 1;
    /* 0x15 */ u32 kind : 3;
    /* 0x15 */ u32 flag_b : 1;
    /* 0x16 */ u32 pad16_0 : 16;
} BoundVolume;

// A run of volumes in the pool, the unflagged ones first.
typedef struct {
    /* 0x00 */ u32 unflagged_count : 23;
    /* 0x02 */ u32 unk2_0 : 1;
    /* 0x03 */ u32 flagged_count : 8;
    /* 0x04 */ f32 cx;
    /* 0x08 */ f32 cy;
    /* 0x0C */ f32 cz;
    /* 0x10 */ f32 radius_sq;
    /* 0x14 */ s32 key;
    /* 0x18 */ Unk800B42FCEntry run;
} BoundGroup;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ BoundGroup *groups;
} BoundList;

typedef struct {
    /* 0x00 */ BoundList lists[3];
    /* 0x18 */ u8 unk18[200];
    /* 0xE0 */ Unk800B42FC *pool;
} Bound;

typedef struct {
    f32 x;
    f32 z;
} BoundV2;
int func_80800E6C_gcboundDll();
void func_80800EBC_gcboundDll();
// Merges groups with equal keys whose volumes overlap, packs the list and shrinks it.
void func_80800F6C_gcboundDll();
// Maps a kind id to its bit mask.
s32 func_8080132C_gcboundDll();
BoundGroup *func_808013D4_gcboundDll();
BoundGroup *func_8080141C_gcboundDll();
BoundGroup *func_80801450_gcboundDll();
// Returns 1 if pos, grown by margin, touches one of the group's volumes.
int func_80801484_gcboundDll();

void gcboundDll_entrypoint_0(Bound *state);
int gcboundDll_entrypoint_1(Bound *builder);
void func_808000AC_gcboundDll(Bound *builder, s32 *count, BoundGroup **list);
void gcboundDll_entrypoint_2(Bound *builder);
void func_808001A8_gcboundDll(Bound *builder, BoundGroup *group, Prop *pos, s32 radius, s32 height, s32 type, s32 flag_b, s32 flag_a, s32 kind);
BoundGroup *func_80800280_gcboundDll(s32 *count, BoundGroup **list, u32 key);
void gcboundDll_entrypoint_3(Bound *builder, s32 key, Prop *pos, s32 radius, s32 height, s32 type, s32 flag_b, s32 flag_a);
void gcboundDll_entrypoint_4(Bound *builder, s32 key, Prop *pos, s32 radius, s32 kind_id, s32 height);
void gcboundDll_entrypoint_5(Bound *builder, s32 key, Prop *pos, s32 radius, s32 height, s32 kind_id, s32 flag_b);
BoundVolume *func_80800630_gcboundDll();
BoundVolume *func_80800654_gcboundDll();
BoundVolume *func_808006A8_gcboundDll();
void func_80800720_gcboundDll(Bound *builder, s32 count, BoundGroup *list);
void gcboundDll_entrypoint_6(Bound *builder);
void func_808008D8_gcboundDll(Bound *builder, s32 count, BoundGroup *groups);
s32 gcboundDll_entrypoint_7(Bound *builder);
BoundGroup *func_80800CA8_gcboundDll(s32 count, BoundGroup *list, s32 min_id, s32 *best_id);
void func_80800D40_gcboundDll(Bound *builder);
s32 gcboundDll_entrypoint_8(Bound *builder);
BoundGroup *func_80801370_gcboundDll(s32 count, BoundGroup *list, BoundGroup *prev, s32 key, s32 any);
BoundVolume *func_80800688_gcboundDll();
BoundVolume *func_80800700_gcboundDll();
BoundVolume *func_808006E0_gcboundDll();

// TU-NOTE: the .data of this overlay (formerly asm/data/overlays/gc/boundDll.data.s) is defined here in C; values from the ROM.
BoundV2 D_808015B0_gcboundDll ={0.0f, 0.0f};
BoundV2 D_808015B8_gcboundDll = {0.0f, 0.0f};
BoundV2 D_808015C0_gcboundDll = {0.0f, 0.0f};
BoundV2 D_808015C8_gcboundDll = {0.0f, 0.0f};

// Resets the three group lists.
void gcboundDll_entrypoint_0(Bound *state)
{
    s32 i;
    state->lists[0].groups = NULL;
    state->lists[0].count = 0;
    state->lists[1].groups = NULL;
    state->lists[1].count = 0;
    state->lists[2].groups = NULL;
    state->lists[2].count = 0;
    for (i = 0; i < 200; i++) {
        state->unk18[i] = 1;
    }
    state->pool = NULL;
}

// Allocates the three group lists and the pool of 0x18-byte volumes.
int gcboundDll_entrypoint_1(Bound *builder)
{
    builder->lists[0].groups = heap_alloc(0);
    builder->lists[1].groups = heap_alloc(0);
    builder->lists[2].groups = heap_alloc(0);
    builder->pool = func_800B42FC(0x18, 0xA);
}

// Frees every group's volume run, then the list itself.
void func_808000AC_gcboundDll(Bound *builder, s32 *count, BoundGroup **list)
{
    BoundGroup *end;
    BoundGroup *base;
    BoundGroup *cur;

    base = *list;
    if (base != NULL) {
        cur = base;
        end = *count + base;
        if (base < end) {
            do {
                func_800B422C(&builder->pool, &cur->run);
                cur++;
            } while (cur < end);
            base = *list;
        }
        heap_free(base);
        *list = NULL;
        *count = 0;
    }
}

void gcboundDll_entrypoint_2(Bound *builder)
{
    func_808000AC_gcboundDll(builder, &builder->lists[0].count, &builder->lists[0].groups);
    func_808000AC_gcboundDll(builder, &builder->lists[1].count, &builder->lists[1].groups);
    func_808000AC_gcboundDll(builder, &builder->lists[2].count, &builder->lists[2].groups);
    func_800B42DC(builder->pool);
    builder->pool = NULL;
}

// Appends a volume to the group's run and fills it in.
void func_808001A8_gcboundDll(Bound *builder, BoundGroup *group, Prop *pos, s32 radius, s32 height,
                              s32 type, s32 flag_b, s32 flag_a, s32 kind)
{
    BoundVolume *volume;

    volume = func_800B3CDC(&builder->pool, &group->run);
    ml_vec3s_to_vec3f(&volume->x, pos->position);
    volume->radius = radius;
    volume->half_height = (s32) ((f32) height * 0.5f);
    volume->type = type;
    volume->flag_b = flag_b;
    volume->flag_a = flag_a;
    volume->kind = kind;
}

// Grows the list by one empty group and returns it.
BoundGroup *func_80800280_gcboundDll(s32 *count, BoundGroup **list, u32 key)
{
    BoundGroup *group;

    (*count)++;
    *list = heap_realloc(*list, *count * sizeof(BoundGroup));
    group = *list + *count - 1;
    group->unflagged_count = 0;
    group->flagged_count = 0;
    group->key = key;
    group->unk2_0 = 1;
    func_800B4290(&group->run);
    return group;
}

// Adds a volume to list 0, merging it into every nearby group with the same key, else new group.
void gcboundDll_entrypoint_3(Bound *builder, s32 key, Prop *pos, s32 radius, s32 height,
                             s32 type, s32 flag_b, s32 flag_a)
{
    BoundGroup *group;
    s32 merged = 0;

    group = func_808013D4_gcboundDll(builder, key, flag_a, NULL);
    while (group) {
        if (func_80801484_gcboundDll(builder, group, key, pos, radius)) {
            func_808001A8_gcboundDll(builder, group, pos, radius, height, type, flag_b,
                                     flag_a, 0);
            if (!flag_a)
                return;
            merged = 1;
        }
        group = func_808013D4_gcboundDll(builder, key, flag_a, group);
    }
    if (!flag_a || !merged) {
        func_808001A8_gcboundDll(builder, func_80800280_gcboundDll(&builder->lists[0].count, &builder->lists[0].groups, key),
                                 pos, radius, height, type, flag_b, flag_a, 0);
    }
}

// Adds a volume to list 1 (nearby group with the same key, else new group).
void gcboundDll_entrypoint_4(Bound *builder, s32 key, Prop *pos, s32 radius, s32 kind_id,
                             s32 height)
{
    BoundGroup *group;
    s32 kind;

    group = func_8080141C_gcboundDll(builder, key, NULL);
    while (group) {
        if (func_80801484_gcboundDll(builder, group, key, pos, radius))
            break;
        group = func_8080141C_gcboundDll(builder, key, group);
    }
    if (!group)
        group = func_80800280_gcboundDll(&builder->lists[1].count,
                                           &builder->lists[1].groups, key);
    kind = func_8080132C_gcboundDll(kind_id);
    func_808001A8_gcboundDll(builder, group, pos, radius, height, 0, 0, 0, kind);
}

// Adds a volume to list 2 (nearby group with the same key, else new group).
void gcboundDll_entrypoint_5(Bound *builder, s32 key, Prop *pos, s32 radius, s32 height,
                             s32 kind_id, s32 flag_b)
{
    BoundGroup *group;

    group = func_80801450_gcboundDll(builder, key, NULL);
    while (group) {
        if (func_80801484_gcboundDll(builder, group, key, pos, radius))
            break;
        group = func_80801450_gcboundDll(builder, key, group);
    }
    if (!group)
        group = func_80800280_gcboundDll(&builder->lists[2].count,
                                           &builder->lists[2].groups, key);
    func_808001A8_gcboundDll(builder, group, pos, radius, height, 0, flag_b, 0, kind_id);
}

// Start of the group's volumes.
BoundVolume *func_80800630_gcboundDll(builder, group)
Bound *builder;
BoundGroup *group;
{
    func_800B42A0(builder->pool, (s32) group + 0x18);
}

// End of the group's volumes.
BoundVolume *func_80800654_gcboundDll(builder, group)
Bound *builder;
BoundGroup *group;
{
    return group->run.unk2 + func_80800630_gcboundDll(builder, group);
}

BoundVolume *func_80800688_gcboundDll()
{
    func_80800630_gcboundDll();
}

// End of the group's unflagged volumes.
BoundVolume *func_808006A8_gcboundDll(builder, group)
Bound *builder;
BoundGroup *group;
{
    return group->unflagged_count + func_80800688_gcboundDll(builder);
}

BoundVolume *func_808006E0_gcboundDll()
{
    func_808006A8_gcboundDll();
}

BoundVolume *func_80800700_gcboundDll()
{
    func_80800654_gcboundDll();
}

// Refreshes the flagged/unflagged counts of every group in a list.
void func_80800720_gcboundDll(Bound *builder, s32 count, BoundGroup *list)
{
    BoundGroup *end;
    BoundGroup *cur;

    end = count + list;
    cur = list;
    if (list < end) {
        do {
            func_80800EBC_gcboundDll(builder, cur);
            cur++;
        } while (cur < end);
    }
}

// Sorts the volumes of every group so flagged ones come last, then refreshes all counts.
void gcboundDll_entrypoint_6(Bound *builder)
{
    s32 count;
    s32 i;
    BoundGroup *group;
    BoundVolume *vol_begin;
    BoundVolume *vol_end;
    BoundVolume *scan;
    BoundVolume *cur;
    BoundVolume *next;
    count = builder->lists[0].count;
    group = builder->lists[0].groups;
    for (i = 0; i < count; i++, group++) {
        vol_begin = func_80800630_gcboundDll(builder, group);
        vol_end = func_80800654_gcboundDll(builder, group);
        for (scan = vol_end - 2; scan >= vol_begin; scan--) {
            cur = scan;
            next = scan + 1;
            while (cur < vol_end && cur->flag_a &&
                   !next->flag_a) {
                func_80800E6C_gcboundDll(cur, next);
                cur++;
                next++;
            }
        }
        func_80800EBC_gcboundDll(builder, group);
    }
    func_80800720_gcboundDll(builder, builder->lists[1].count, builder->lists[1].groups);
    func_80800720_gcboundDll(builder, builder->lists[2].count, builder->lists[2].groups);
}

// Recomputes each group's centre and bounding radius (squared) from its volumes.
void func_808008D8_gcboundDll(Bound *builder, s32 count, BoundGroup *groups)
{
    // Matching: unused local.
    BoundGroup *unk_0;
    BoundVolume *vol;
    BoundVolume *vol_begin;
    BoundVolume *vol_end;
    BoundV2 box_min;
    BoundV2 box_max;
    BoundV2 corner_min;
    BoundV2 corner_max;
    BoundGroup *group;
    f32 dist;

    if (groups == NULL || count == 0) {
        return;
    }
    for (group = groups; group < &groups[count]; group++) {
        box_min = D_808015B0_gcboundDll;
        box_max = D_808015B8_gcboundDll;
        corner_min = D_808015C0_gcboundDll;
        corner_max = D_808015C8_gcboundDll;
        vol_begin = func_80800688_gcboundDll(builder, group);
        vol_end = func_808006A8_gcboundDll(builder, group);
        for (vol = vol_begin; vol < vol_end; vol++) {
            corner_min.x = vol->x - vol->radius;
            corner_min.z = vol->z - vol->radius;
            corner_max.x = vol->x + vol->radius;
            corner_max.z = vol->z + vol->radius;
            if (vol == vol_begin || corner_min.x < box_min.x) {
                box_min.x = corner_min.x;
            }
            if (vol == vol_begin || corner_min.z < box_min.z) {
                box_min.z = corner_min.z;
            }
            if (vol == vol_begin || box_max.x < corner_max.x) {
                box_max.x = corner_max.x;
            }
            if (vol == vol_begin || box_max.z < corner_max.z) {
                box_max.z = corner_max.z;
            }
            vol->radius_sq = (f32) vol->radius * (f32) vol->radius;
        }
        vol_end = func_80800700_gcboundDll(builder, group);
        for (vol = func_808006E0_gcboundDll(builder, group); vol < vol_end; vol++) {
            vol->radius_sq = (f32) vol->radius * (f32) vol->radius;
        }
        group->cx = (box_min.x + box_max.x) * 0.5f;
        group->cz = (box_min.z + box_max.z) * 0.5f;
        group->cy = 0.0f;
        group->radius_sq = 0; // Matching: integer 0 here, needed for the match.
        vol_end = func_808006A8_gcboundDll(builder, group);
        for (vol = vol_begin; vol < vol_end; vol++) {
            corner_min.x = vol->x - group->cx;
            corner_min.z = vol->z - group->cz;
            dist = sqrtf(corner_min.z * corner_min.z + corner_min.x * corner_min.x);
            dist = vol->radius + dist;
            if (group->radius_sq < dist * dist) {
                group->radius_sq = dist * dist;
            }
        }
    }
}

// Merges overlapping groups in each of the three lists.
s32 gcboundDll_entrypoint_7(Bound *builder)
{
    func_80800F6C_gcboundDll(builder, builder, (s32) builder + 4);
    func_80800F6C_gcboundDll(builder, (s32) builder + 8, (s32) builder + 0xC);
    func_80800F6C_gcboundDll(builder, (s32) builder + 0x10, (s32) builder + 0x14);
}

// Finds the record with the smallest id >= min_id; best_id tracks the smallest id seen so far.
BoundGroup *func_80800CA8_gcboundDll(s32 count, BoundGroup *list, s32 min_id,
                                          s32 *best_id)
{
    BoundGroup *best;
    BoundGroup *cur;
    BoundGroup *end;

    best = NULL;
    if (!list || min_id == *best_id) {
        return NULL;
    }
    cur = list;
    end = list + count;
    while (cur < end) {
        if (cur->run.unk0 >= min_id) {
            if (*best_id == 0 || cur->run.unk0 < *best_id) {
                *best_id = cur->run.unk0;
                best = cur;
            }
            if (cur->run.unk0 == min_id) {
                return cur;
            }
        }
        cur++;
    }
    return best;
}

void func_80800D40_gcboundDll(Bound *builder)
{
    s32 idx;
    BoundGroup *found;
    s32 best_id;
    BoundGroup *record;

    idx = func_800B4374(builder->pool);
    if (idx != 0) {
        do {
            best_id = 0;
            found = NULL;
            record = func_80800CA8_gcboundDll(builder->lists[0].count,
                                            builder->lists[0].groups, idx, &best_id);
            if (record != NULL) {
                found = record;
            }
            record = func_80800CA8_gcboundDll(builder->lists[1].count,
                                            builder->lists[1].groups, idx, &best_id);
            if (record != NULL) {
                found = record;
            }
            record = func_80800CA8_gcboundDll(builder->lists[2].count,
                                            builder->lists[2].groups, idx, &best_id);
            if (record != NULL) {
                found = record;
            }
            if (found != NULL) {
                func_800B4134(&builder->pool, &found->run);
                idx = best_id + 1;
            }
        } while (found != NULL);
    }
    func_800B4354(&builder->pool);
}

s32 gcboundDll_entrypoint_8(Bound *builder)
{
    func_808008D8_gcboundDll(builder, builder->lists[0].count, builder->lists[0].groups);
    func_808008D8_gcboundDll(builder, builder->lists[1].count, builder->lists[1].groups);
    func_808008D8_gcboundDll(builder, builder->lists[2].count, builder->lists[2].groups);
    func_80800D40_gcboundDll(builder);
}

// Swaps two volumes.
int func_80800E6C_gcboundDll(a, b)
BoundVolume *a;
BoundVolume *b;
{
    BoundVolume tmp;
    rare_memcpy(&tmp, a, sizeof(tmp));
    rare_memcpy(a, b, sizeof(tmp));
    rare_memcpy(b, &tmp, sizeof(tmp));
}

// Counts the trailing flagged volumes of a group and stores the split in its counts.
void func_80800EBC_gcboundDll(builder, group) Bound *builder;
BoundGroup *group;
{
    BoundVolume *begin;
    BoundVolume *cur;
    s32 flagged = 0;

    begin = func_80800630_gcboundDll(builder, group);
    cur = func_80800654_gcboundDll(builder, group) - 1;
    while (cur >= begin && cur->flag_a) {
        flagged++;
        cur--;
    }
    group->unflagged_count = group->run.unk2 - flagged;
    group->flagged_count = flagged;
}

void func_80800F6C_gcboundDll(builder, count, list) Bound *builder;
s32 *count;
BoundGroup **list;
{
    BoundGroup *cur;
    BoundGroup *other;
    BoundVolume *vol_a;
    BoundVolume *vol_b;
    BoundVolume *b_end;
    BoundVolume *a_end;
    BoundVolume *vol_c;
    s32 go;

    if (list == NULL || count == NULL) {
        return;
    }
    for (cur = *list; cur < *list + *count; cur++) {
        for (other = cur + 1; other < *list + *count; other++) {
            if (cur->key == other->key && cur->run.unk2 != 0 && other->run.unk2 != 0) {
                a_end = func_80800654_gcboundDll(builder, cur);
                go = 1;
                for (vol_a = func_80800630_gcboundDll(builder, cur); vol_a < a_end && go; vol_a++) {
                    b_end = func_80800654_gcboundDll(builder, other);
                    for (vol_b = func_80800630_gcboundDll(builder, other); vol_b < b_end && go; vol_b++) {
                        if (func_800F0064(&vol_a->x, vol_a->radius + vol_b->radius, &vol_b->x)) {
                            for (vol_c = func_80800630_gcboundDll(builder, other); vol_c < b_end;
                                 vol_c++) {
                                rare_memcpy(func_800B3CDC(&builder->pool, &cur->run), vol_c, sizeof(BoundVolume));
                            }
                            func_800B422C(&builder->pool, &other->run);
                            other->unflagged_count = other->flagged_count = 0;
                            other = cur;
                            go = 0;
                        }
                    }
                }
            }
        }
    }
    for (cur = *list; cur < *list + *count; cur++) {
        if (cur->run.unk2 == 0) {
            go = 1;
            for (other = cur + 1; other < *list + *count && go; other++) {
                if (other->run.unk2 != 0) {
                    rare_memcpy(cur, other, sizeof(BoundGroup));
                    go = 0;
                    func_800B4290(&other->run);
                }
            }
        }
    }
    for (cur = *list; cur < *list + *count && cur->run.unk2 != 0; cur++) {
    }
    *count = cur - *list;
    *list = heap_realloc(*list, *count * sizeof(BoundGroup));
}

s32 func_8080132C_gcboundDll(kind_id)
s32 kind_id;
{

switch (kind_id) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 4;
    default:
        return 7;
}

}

// Next record after prev (the first if prev is NULL) whose key matches, or any record if any is set.
BoundGroup *func_80801370_gcboundDll(s32 count, BoundGroup *list, BoundGroup *prev,
                                      s32 key, s32 any)
{
    BoundGroup *end = list + count;

if (prev == NULL) {
    prev = list - 1;
}

for (prev++; prev < end; prev++) {

if (key == prev->key || any) {
    return prev;
}

}
return NULL;
}

BoundGroup *func_808013D4_gcboundDll(builder, key, any, prev)
Bound *builder;
s32 key;
s32 any;
BoundGroup *prev;
{
    func_80801370_gcboundDll(builder->lists[0].count, builder->lists[0].groups, prev, key, any);
}

BoundGroup *func_8080141C_gcboundDll(builder, key, prev)
Bound *builder;
s32 key;
BoundGroup *prev;
{
    func_80801370_gcboundDll(builder->lists[1].count, builder->lists[1].groups, prev, key, 0);
}

BoundGroup *func_80801450_gcboundDll(builder, key, prev)
Bound *builder;
s32 key;
BoundGroup *prev;
{
    func_80801370_gcboundDll(builder->lists[2].count, builder->lists[2].groups, prev, key,
                             0);
}

int func_80801484_gcboundDll(builder, group, unused, pos, margin)
Bound *builder;
BoundGroup *group;
s32 unused;
Prop *pos;
s32 margin;
{
    BoundVolume *end;
    BoundVolume *cur;
    f32 pos_f[3];
    f32 dy;
    ml_vec3s_to_vec3f(pos_f, pos->position);
    end = func_80800654_gcboundDll(builder, group);
    cur = func_80800630_gcboundDll(builder, group);
    for (; cur < end; cur++) {
        dy = pos->position[1] - cur->y;

if (dy * dy < 250000.0f) {
    if (func_800F0064(pos_f, (f32) (cur->radius + margin), &cur->x))
        return 1;
}

}
return 0;
}
