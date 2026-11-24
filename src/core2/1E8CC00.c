#include "core2/1E8CC00.h"

typedef struct {
    f32 dir[3];
    s32 color[3];
    f32 distance;
} LightB3494;
typedef struct {
    u8 pad_0[0x10];
    LightB3494 *cursor;
    s32 pad_14;
    LightB3494 entries[1];
} CollectionB3494;

Unk800B3310* func_800B3310(s32 count)
{
    Unk800B3310* self;

    self = heap_alloc(count * sizeof(Unk800B3310Entry) + sizeof(Unk800B3310));
    func_800B38C8(self);
    self->end = self->entries;
    self->limit = self->end + count;
    self->unkC = count;
    return self;
}

void func_800B3370(Unk800B3310* self)
{
    heap_free(self);
}

Unk800B3310Entry* func_800B3390(Unk800B3310* self, f32 arg1)
{
    Unk800B3310Entry* entry;
    s32 size;
    s32* dst;
    s32* src;

    for (entry = self->entries; entry < self->end; entry++)
    {
        if (arg1 < entry->unk18)
        {
            break;
        }
    }
    if (entry == self->end)
    {
        if (self->end < self->limit)
        {
            self->end++;
            return entry;
        }
        return NULL;
    }
    if (self->end == self->limit)
    {
        self->end--;
    }
    dst = (s32*)(self->end + 1);
    size = (self->end - entry) * sizeof(Unk800B3310Entry);
    src = (s32*)self->end;
    dst--;
    src--;
    while (size > 0)
    {
        *dst = *src;
        dst--;
        src--;
        size -= 4;
    }
    self->end++;
    return entry;
}

// Adds the scene lights within range of pos: unit direction, color faded between the
// inner and outer radius.
s32 func_800B3494(Unk800B3310* set, f32* pos, f32 range)
{
    f32 dist, scale;
    void *light;
    LightB3494 *slot;
    f32 delta[3];
    f32 light_pos[3];
    f32 radii[3]; // inner radius, outer radius, falloff factor
    s32 light_color[3];
    s32 i;
    ((CollectionB3494 *)set)->cursor = ((CollectionB3494 *)set)->entries;
    for (light = func_800C8760(0, 1); light; light = func_800C878C(light, 0, 1)) {
        func_800C8800(light, light_pos);
        func_800C8898(light, radii);
        ml_getdiff_vec3f(delta, light_pos, pos);
        dist = ml_vec3f_magnitude(delta);
        if (dist >= radii[1] + range)
            continue;
        slot = func_800B3390(((CollectionB3494 *)set), dist);
        if (!slot)
            continue;
        slot->distance = dist;
        scale = 1.0f / dist;
        for (i = 0; i < 3; i++) {
            slot->dir[i] = delta[i] * scale;
        }
        dist -= range;
        func_800C8900(light, light_color);
        if (dist <= radii[0]) {
            ml_vec3i_copy(slot->color, light_color);
        } else {
            scale = 1.0f - (dist - radii[0]) * radii[2];
            for (i = 0; i < 3; i++)
                slot->color[i] = light_color[i] * scale;
        }
    }
    func_800B3784(((CollectionB3494 *)set));
}

s32 func_800B36C0(Unk800B3310* self, f32* position, s32* color, f32 arg3)
{
    if (self->end < self->limit)
    {
        ml_vec3f_copy(self->end->position, position);
        ml_vec3i_copy(self->end->unkC, color);
        self->end->unk18 = arg3;
        self->end++;
        return 1;
    }
    return 0;
}

void func_800B3748(Unk800B3310* self)
{
    f32 position[3];
    s32 color[3];

    func_800C8960(color, position);
    func_800B36C0(self, position, color, 500.0f);
}

s32 func_800B3784(Unk800B3310* self)
{
    return self->end - self->entries;
}

void func_800B37A4(Unk800B3310* self, Unk800B3310Entry** begin, Unk800B3310Entry** end)
{
    *begin = self->entries;
    *end = self->end;
}

void func_800B37B8(Unk800B3310* self, s32* arg1)
{
    ml_vec3i_copy(arg1, self->unk0);
}

void func_800B37E4(Unk800B3310* self, Unk800B3310* other)
{
    Unk800B3310Entry* entry;

    self->end = self->entries;
    for (entry = other->entries; entry < other->end && self->end < self->limit; entry++)
    {
        aligned4_memcpy(self->end, entry, sizeof(Unk800B3310Entry));
        self->end++;
    }
    ml_vec3i_copy(self->unk0, other->unk0);
}

void func_800B388C(Unk800B3310* self, s32 count)
{
    self->limit = self->entries + count;
}

void func_800B38A8(Unk800B3310* self, s32* arg1)
{
    ml_vec3i_copy(self->unk0, arg1);
}

void func_800B38C8(Unk800B3310* self)
{
    func_800C87B8(self->unk0);
}

Unk800B3310* func_800B38E8(Unk800B3310* self)
{
    s32 used;
    s32 capacity;
    Unk800B3310* new;

    used = self->end - self->entries;
    capacity = self->limit - self->entries;
    new = defrag(self);
    if (new != self)
    {
        self = new;
        self->end = used + self->entries;
        self->limit = capacity + self->entries;
    }
    return self;
}
