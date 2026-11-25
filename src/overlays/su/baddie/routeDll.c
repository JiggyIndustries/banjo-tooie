#include "common.h"
#include "core1/1E2B200.h"
#include "core1/1E32FE0.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDFED0.h"
#include "core2/rand.h"
#include "memory.h"
#include "core1/1E29B60.h"
#include "core2/1E96E60.h"
#include "core2/1E97EF0.h"
#include "core2/1EA5180.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC4CC0.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDC070.h"
#include "core2/1EE06E0.h"

// For the slot table, count is its slots; for a slot's graph, its references.
typedef struct {
    /* 0x0 */ s16 handle;
    /* 0x2 */ s16 count;
} RouteSlot;
// A zone, see core2/1EA5180.c's VolumeCB.
typedef struct {
    /* 0x0 */ f32 center[3];
    /* 0xC */ s16 radius;
    /* 0xE */ s16 half_height;
} RouteZone;
// A steering result, 0xC bytes in the actor's memory.
typedef struct {
    /* 0x0 */ s16 position[3];
    /* 0x6 */ u16 flags;
    /* 0x8 */ Unk80132ED0 *marker;
} RouteResult;
typedef struct {
    /* 0x0 */ f32 center[3];
    /* 0xC */ f32 radius;
} RouteSphere;
// A prop of a cube: Unk80132ED0_2, with its last word whole.
typedef struct {
    /* 0x0 */ Unk80132ED0 *marker;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ u32 unk8_16 : 16;
    /* 0x8 */ u32 pad8_1 : 15;
    /* 0x8 */ u32 unk8_0 : 1;
} RouteCubeProp;
extern u8 func_800CC61C(s32);
extern int func_800F05F8(f32 *, f32 *, f32 *, f32, f32 *);
extern void *func_800CC684(s32, s32);
extern s32 func_8010BFA4(f32 *, f32 *, f32 *, f32);
extern f32 func_8008FE3C(f32 *);
extern void ml_vec3f_add_3s(f32 *, s16 *);
extern f32 func_800EFBFC(f32 *, f32 *);
int func_80800564_subaddierouteDll(Actor *unk_0, RouteResult *result);
s32 func_80800F34_subaddierouteDll(f32 *pos, s32 route, s32 node, s16 *visited);
s32 func_8080160C_subaddierouteDll(Actor *actor, RouteResult *result, f32 yaw, f32 dist,
                                   s32 flags, void **cubes);
s32 func_80800D88_subaddierouteDll(Actor *actor, RouteResult *result, f32 yaw, s32 flags,
                                   void **cubes);
s32 func_80801784_subaddierouteDll(Actor *owner, Unk80132ED0 *other, s32 flags, RouteSphere *sphere);
f32 func_8080183C_subaddierouteDll(Actor *actor, f32 dist);

// TU-NOTE: the .bss of this file is defined here in C, ahead of its first use: IDO places .bss objects
// used before their definition first, the rest in definition order.
s16 B_808018E0_subaddierouteDll[32];

// Build the table of route slots, one per zone group.
void func_80800000_subaddierouteDll(void)
{
    s32 size;
    RouteSlot *dll;
    dll = func_801015B0();
    dll->count = func_800CC5E8();
    size = dll->count * sizeof(RouteSlot);
    if (size) {
        dll->handle = func_8001B668(0, size);
        func_8001B7F0(dll->handle, 0, size);
        func_801015BC();
    } else
        dll->handle = 0;
}

// Free all route graphs (map unload).
void subaddierouteDll_entrypoint_0(void)
{
    RouteSlot *slots;
    s32 offset;
    s32 i;
    RouteSlot *dll;

    dll = func_801015B0();
    if (dll->handle != 0) {
        i = 0;
        offset = 0;
        if (dll->count > 0) {
            do {
                slots = func_8001B798(dll->handle);
                if (((RouteSlot *) ((s32) slots + offset))->handle != 0) {
                    func_8001B754(((RouteSlot *) ((s32) slots + offset))->handle);
                }
                i += 1;
                offset += 4;
            } while (i < dll->count);
        }
        func_8001B754(dll->handle);
        dll->handle = 0;
    }
    dll->count = 0;
}

// Fill per-node offsets and return the size of the adjacency data of a zone group.
s32 func_8080011C_subaddierouteDll(s32 group, s16 *offsets)
{
    RouteZone *node_a;
    RouteZone *node_b;
    s32 count;
    s32 size;
    s32 i;
    s32 neighbours;
    s32 j;

    count = func_800CC5F4(group);
    size = (count * 2 + 3) & ~3;
    for (i = 0; i < count; i++) {
        offsets[i] = size;
        node_a = func_800CC63C(group, i);
        neighbours = 1;
        for (j = 0; j < count; j++) {
            if (i != j) {
                node_b = func_800CC63C(group, j);
                if (func_800EFC7C(node_a->center, node_b->center) <
                    (f32) ((node_a->radius + node_b->radius) *
                           (node_a->radius + node_b->radius))) {
                    neighbours++;
                }
            }
        }
        size += (neighbours + 3) & ~3;
    }
    return size;
}

// Write the neighbour list of one node: count, then neighbour indices.
void func_8080024C_subaddierouteDll(u8 *list, s32 group, s32 index)
{
    u8 *cursor = list + 1;
    RouteZone *other;
    RouteZone *node;
    s32 count;
    s32 i;

    count = func_800CC5F4(group);
    node = func_800CC63C(group, index);
    for (i = 0; i < count; i++) {
        if (index != i) {
            other = func_800CC63C(group, i);
            if (func_800EFC7C(node->center, other->center) < (f32) ((node->radius + other->radius) *
                                                         (node->radius + other->radius))) {
                *cursor++ = i;
            }
        }
    }
    list[0] = cursor - list - 1;
}

// Assign the actor's route; builds the zone graph on first use, else adds a reference.
void subaddierouteDll_entrypoint_1(Actor *actor)
{
    s16 offsets[128];
    s32 pad[2];
    s32 route;
    RouteSlot *dll;
    Unk80136F00Entry *unk_0;
    s32 count;
    RouteSlot *slots;
    s16 *table;
    s16 *graph;
    s32 i;

    route = actor->unk70_25 - 1;
    dll = func_801015B0();
    if (dll->handle == 0) {
        func_80800000_subaddierouteDll();
    }
    if (route < 0) {
        unk_0 = func_80106F30(actor);
        if (unk_0 != NULL && unk_0->unkC_20 != 0) {
            route = unk_0->unkC_20 - 1;
        }
    }
    count = func_800CC5F4(route);
    slots = func_8001B798(dll->handle);
    if (slots[route].handle != 0) {
        slots[route].count++;
        return;
    }
    slots[route].handle = func_8001B668(0, func_8080011C_subaddierouteDll(route, offsets));
    slots[route].count = 1;
    table = func_8001B798(slots[route].handle);
    for (i = 0; i < count; i++) {
        table[i] = offsets[i];
        graph = func_8001B798(((RouteSlot *) func_8001B798(dll->handle))[route].handle);
        func_8080024C_subaddierouteDll((u8 *) graph + graph[i], route, i);
    }
}

// Drop one reference to the actor's route graph; free it at zero.
void subaddierouteDll_entrypoint_2(Actor *actor)
{
    s32 route;
    RouteSlot *slots;

    route = actor->unk70_25 - 1;
    slots = func_8001B798(((RouteSlot *) func_801015B0())->handle);
    slots[route].count--;
    if (slots[route].count == 0) {
        func_8001B754(slots[route].handle);
        slots[route].handle = 0;
    }
}

s32 subaddierouteDll_entrypoint_3(Actor *unk_0, RouteResult *result, f32 *unk_2)
{
    rare_memset(result, 0, sizeof(RouteResult));
    return func_80800564_subaddierouteDll(unk_0, result);
}

// Clear the steering result.
int func_80800564_subaddierouteDll(Actor *unk_0, RouteResult *result)
{
    result->flags = 0;
    result->marker = NULL;
}

s32 subaddierouteDll_entrypoint_4(Actor *unk_0)
{
    s32 value;
    value = unk_0->unk0->unk12_1 & 3;
    return func_8001210C(3) == value;
}

void func_808005B0_subaddierouteDll(Actor *actor, RouteResult *target, f32 unk_2, f32 unk_3,
                                    f32 unk_4)
{
    f32 target_pos[3];
    ml_vec3s_to_vec3f(target_pos, target->position);
    actor->unk54 = ml_normalizeAngle_f(func_800F1DF4(actor->position, target_pos) + 180.0f);
    if (!func_80102CF4(actor, 40.0f)) {
        func_80102BF8(actor, unk_2, unk_3, unk_4);
    }
}

// With flag 4 the actor turns away from the target first.
void subaddierouteDll_entrypoint_5(Actor *actor, RouteResult *target, s32 flags, f32 unk_3, f32 unk_4,
                                   f32 unk_5)
{
    if (flags & 4) {
        func_808005B0_subaddierouteDll(actor, target, unk_3, unk_4, unk_5);
    } else {
        func_80102BF8(actor, unk_3, unk_4, unk_5);
    }
}

s32 subaddierouteDll_entrypoint_6(Actor *actor, RouteResult *unk_1, u32 flags, s32 unk_3,
                                  f32 unk_4, s32 unk_5, s32 unk_6)
{
    if (flags & 0x1C) {
        return 0;
    }
    return func_80102D98(actor, unk_3, 0, unk_4, (f32) unk_5, (f32) unk_6);
}

// Returns 0 and sets result flag 2 when the step is blocked.
s32 func_808006D0_subaddierouteDll(Actor *actor, RouteResult *result, f32 yaw, f32 dist,
                                   s32 flags)
{
    f32 step[3];
    f32 t[2];
    s32 route;
    s32 count;
    s32 i;
    RouteZone *zone;

    route = actor->unk70_25 - 1;
    count = func_800CC61C(route);
    if (!count)
        return 1;
    ml_vec3f_getVecFromYaw(step, yaw, dist);
    for (i = count - 1; i >= 0; i--) {
        zone = (RouteZone *) func_800CC684(route, i);
        if (func_800F05F8(actor->position, step, zone->center, zone->radius,
                          t) == 2 &&
            t[0] >= 0.0f && t[1] >= 0.0f &&
            ml_min_f(t[0], t[1]) < 1.0f) {
            result->flags |= 2;
            return 0;
        }
    }
    return 1;
}

// Walk the step through the neighbouring zones; returns 0 and sets result flag 1 if it leaves them.
s32 func_80800828_subaddierouteDll(Actor *actor, RouteResult *result, f32 yaw, f32 dist,
                                   s32 flags)
{
    f32 end[3];
    f32 pos[3];
    f32 step[3];
    f32 t[2];
    s32 route;
    s32 node;
    RouteZone *zone;
    node = actor->unk70_4 - 1;
    route = actor->unk70_25 - 1;
    ml_vec3f_copy(pos, actor->position);
    ml_vec3f_getVecFromYaw(step, yaw, dist);
    ml_vec3f_copy(pos, actor->position);
    end[0] = pos[0] + step[0];
    end[2] = pos[2] + step[2];
    B_808018E0_subaddierouteDll[0] = node;
    B_808018E0_subaddierouteDll[1] = -1;
    for (;;) {
        zone = func_800CC63C(route, node);
        if (func_800F0064(zone->center, zone->radius, end))
            return 1;
        switch (func_800F05F8(pos, step, zone->center, zone->radius, t)) {
            case 0:
                return 1;
            case 1:
                if (t[0] < 0.0f)
                    return 1;
                break;
            case 2:
                t[0] = ml_max_f(t[0], t[1]);
                if (t[0] < 0.0f)
                    return 1;
                break;
        }
        pos[0] += step[0] * t[0];
        pos[2] += step[2] * t[0];
        step[0] -= step[0] * t[0];
        step[2] -= step[2] * t[0];
        node =
            func_80800F34_subaddierouteDll(pos, route, node, B_808018E0_subaddierouteDll);
        if (node == -1) {
            result->flags |= 1;
            return 0;
        }
    }
}

// Probe ahead at 0.6 of the actor's height; returns 0 and sets result flag 8 or 0x10 if something is hit.
s32 func_80800A74_subaddierouteDll(Actor *actor, RouteResult *result, f32 yaw, f32 dist,
                                   s32 flags)
{
    f32 to[3];
    f32 from[3];
    f32 hit[3];
    f32 slope_dir;

    f32 diff;

    if (!(flags & 0x2000) &&
        !func_800CC6CC(actor->unk70_25 - 1,
                       actor->unk70_4 - 1)) {
        return 1;
    }
    ml_vec3f_copy(from, actor->position);
    ml_vec3f_copy(to, actor->position);
    ml_translateAngleDist(to, yaw, dist);
    from[1] += 0.6f * func_800EC708(actor->unk0);
    to[1] = from[1];
    if (func_800BEF00(from, to, hit, actor->unk14)) {
        if (func_800F1EA4(hit, &slope_dir)) {
            diff = func_800F1DCC(yaw + 180.0f, slope_dir);
            result->flags |= (diff > 0.0f ? 0x10 : 8);
        }
        return 0;
    }
    return 1;
}

// Steer towards target: try the heading yaw, then probe in 30-degree steps left and right.
s32 subaddierouteDll_entrypoint_7(Actor *actor, RouteResult *result, f32 yaw, f32 target, f32 dist, s32 flags)
{
    void **cubes;
    Actor *self = actor; // Matching: unused alias, needed for the match.
    s32 i;
    f32 angle_a;
    f32 angle_b;
    f32 step_a;
    f32 step_b;
    f32 tmp;
#define Y (*(f32 *) &yaw)

    func_80800564_subaddierouteDll(actor, result);
    if (flags & 0x1000) {
        dist = func_8080183C_subaddierouteDll(actor, dist);
    }
    cubes = func_800BE444(actor->position);
    if (flags & 0x800) {
        func_80800D88_subaddierouteDll(actor, result, Y, flags, cubes);
    }
    if (flags & 0x4000) {
        tmp = Y;
        Y = target;
        target = tmp;
    }
    angle_a = func_800F1DCC(target, Y);
    if (func_8080160C_subaddierouteDll(actor, result, Y, dist, flags, cubes)) {
        return 1;
    }
    if (angle_a < 0.0f) {
        step_a = -30.0f;
        step_b = 30.0f;
    } else {
        step_a = 30.0f;
        step_b = -30.0f;
    }
    angle_a = Y;
    angle_b = angle_a;
    i = 4;
    do {
        angle_a = ml_normalizeAngle_f(angle_a + step_a);
        if (func_8080160C_subaddierouteDll(actor, result, angle_a, dist, flags, cubes)) {
            return 1;
        }
        angle_b = ml_normalizeAngle_f(angle_b + step_b);
        if (func_8080160C_subaddierouteDll(actor, result, angle_b, dist, flags, cubes)) {
            return 1;
        }
    } while (--i != 0);
    return 0;
}

// Search the nearby cubes for another actor overlapping the step; fills result and returns 1.
s32 func_80800D88_subaddierouteDll(Actor *actor, RouteResult *result, f32 yaw, s32 flags,
                                   void **cubes)
{
    f32 radius;
    f32 dist_sq;
    f32 pos[1]; // three floats: the last two lie over dist_sq and radius, which are only in registers
    RouteCubeProp *record;
    RouteCubeProp *end;
    RouteSphere sphere;
    Unk80132ED0 *marker;
    void **cube;

    radius = func_800EC708(actor->unk0) * 0.7f;
    ml_vec3f_copy(pos, actor->position);
    ml_vec3f_add_3s(pos, &actor->unk0->unk1E);
    ml_translateAngleDist(pos, yaw, 0.6f * radius);
    cube = cubes;
    if (cube == NULL) {
        cube = func_800BE444(actor->position);
    }
    while (*cube) {
        record = func_800E9E88(*cube);
        end = func_800E9EB4(*cube);
        while (record < end) {
            if (record->unk8_0) {
                marker = record->marker;
                if (func_80801784_subaddierouteDll(actor, marker, flags, &sphere)) {
                    dist_sq = ml_vec3f_distance_sq(pos, sphere.center);
                    if (dist_sq < (radius + sphere.radius) * (radius + sphere.radius)) {
                        ml_vec3f_to_vec3s(result->position, sphere.center);
                        result->marker = marker;
                        result->flags |= 4;
                        return 1;
                    }
                }
            }
            record++;
        }
        cube++;
    }
    return 0;
}

// Find a neighbour of the node that contains pos and is not in visited; appends it and returns its neighbour index, or -1.
s32 func_80800F34_subaddierouteDll(f32 *pos, s32 route, s32 node, s16 *visited)
{
    u8 *data;
    s32 count;
    s32 i;
    s32 seen;
    s32 k;
    RouteZone *zone;

    data = func_8001B798(((RouteSlot *) func_801015B0())->handle);
    data = func_8001B798(((RouteSlot *) data)[route].handle);
    data = ((s16 *) data)[node] + data;
    count = *data++;
    for (i = 0; i < count; i++, data++) {
        seen = 0;
        for (k = 0; visited[k] != -1; k++) {
            if (!seen && visited[k] == *data)
                seen = 1;
        }
        if (!seen) {
            zone = func_800CC63C(route, *data);
            if (func_800F0064(zone->center, (f32) zone->radius, pos)) {
                visited[k] = *data;
                visited[k + 1] = -1;
                return i;
            }
        }
    }
    return -1;
}

// Update the actor's current node as it moves; returns 1 and resets its position to pos if it is outside the zones.
s32 subaddierouteDll_entrypoint_8(Actor *actor, f32 *pos, s32 unk_2, s32 unk_3)
{
    s32 route;
    s32 count;
    s32 i;
    RouteSlot *dll;
    s32 node;
    u8 *data;
    RouteZone *zone;
    route = actor->unk70_25 - 1;
    node = actor->unk70_4 - 1;
    dll = (RouteSlot *) func_801015B0();
    count = func_800CC61C(route);
    for (i = 0; i < count; i++) {
        zone = func_800CC684(route, i);
        if (zone->center[1] - zone->half_height < actor->position[1] &&
            actor->position[1] < zone->center[1] + zone->half_height &&
            func_800F0064(zone->center, zone->radius, actor->position)) {
            ml_vec3f_copy(actor->position, pos);
            return 1;
        }
    }
    zone = func_800CC63C(route, node);
    if (zone->center[1] - zone->half_height < actor->position[1] &&
        actor->position[1] < zone->center[1] + zone->half_height &&
        func_800F0064(zone->center, zone->radius, actor->position)) {
        return 0;
    }
    dll = func_8001B798(dll->handle);
    data = func_8001B798(dll[route].handle);
    data = ((s16 *) data)[node] + data;
    count = *data++;
    for (i = 0; i < count; i++, data++) {
        zone = func_800CC63C(route, *data);
        if (zone->center[1] - zone->half_height < actor->position[1] &&
            actor->position[1] < zone->center[1] + zone->half_height &&
            func_800F0064(zone->center, zone->radius, actor->position)) {
            actor->unk70_4 = *data + 1;
            return 0;
        }
    }
    ml_vec3f_copy(actor->position, pos);
    return 1;
}

// Like entrypoint_8, with flag 2 resetting the position at once.
s32 subaddierouteDll_entrypoint_9(Actor *actor, f32 *pos, s32 unk_2, s32 flags)
{
    RouteZone *zone;
    s32 route;
    s32 node;
    s32 i;
    s32 count;
    s32 j;
    u8 *data;
    RouteSlot *dll;

    route = (s32) actor->unk70_25 - 1;
    node = (s32) actor->unk70_4 - 1;
    dll = func_801015B0();
    count = func_800CC61C(route);
    for (i = 0; i < count; i++) {
        zone = func_800CC684(route, i);
        if (func_800F00A4(zone->center, (f32) zone->radius, (f32) zone->half_height,
                          (f32) -zone->half_height, actor->position)) {
            if (flags & 2) {
                ml_vec3f_copy(actor->position, pos);
                return 1;
            }
            if (!func_8010BFA4(actor->position, pos, zone->center,
                               (f32) zone->radius)) {
                return 1;
            }
            for (j = 0; j < count; j++) {
                zone = func_800CC684(route, j);
                if (j != i &&
                    func_800F0064(zone->center, (f32) zone->radius, actor->position)) {
                    ml_vec3f_copy(actor->position, pos);
                    return 1;
                }
            }
            break;
        }
    }
    zone = func_800CC63C(route, node);
    if (func_800F00A4(zone->center, (f32) zone->radius, (f32) zone->half_height,
                      (f32) -zone->half_height, actor->position)) {
        return 0;
    }
    data = func_8001B798(dll->handle);
    data = func_8001B798(((RouteSlot *) data)[route].handle);
    data = ((s16 *) data)[node] + data;
    count = *data++;
    for (i = 0; i < count; i++, data++) {
        zone = func_800CC63C(route, *data);
        if (func_800F00A4(zone->center, (f32) zone->radius, (f32) zone->half_height,
                          (f32) -zone->half_height, actor->position)) {
            actor->unk70_4 = *data + 1;
            return 0;
        }
    }
    ml_vec3f_copy(actor->position, pos);
    return 1;
}

// Run the enabled probes for heading yaw (flags 0x200, 0x100, 0x400 skip one each); on success set the actor's heading and return 1.
s32 func_8080160C_subaddierouteDll(Actor *actor, RouteResult *result, f32 yaw, f32 dist,
                                   s32 flags, void **cubes)
{
    if (!(flags & 0x200) &&
        !func_808006D0_subaddierouteDll(actor, result, yaw, dist, flags)) {
        return 0;
    }
    if (!(flags & 0x100) &&
        !func_80800828_subaddierouteDll(actor, result, yaw, dist, flags)) {
        return 0;
    }
    if (!(flags & 0x400) &&
        !func_80800A74_subaddierouteDll(actor, result, (f32) rand_iBounded(-20, 20) + yaw,
                                        dist, flags)) {
        return 0;
    }
    actor->unk54 = yaw;
    return 1;
}

s32 func_808016F0_subaddierouteDll(Actor *owner, Unk80132ED0 *other,
                                   s32 flags)
{
    if (owner->unk0 == other)
        return 2;
    if ((flags & 2) && other->unk18_16) {
        return func_80106790(other)->unk64_31 ? 0 : 4;
    }
    if ((flags & 1) && !other->unk24_22)
        return 1;
    return 3;
}

// Build the bounding sphere of another marker (center, radius at index 3); returns 0 to ignore it.
s32 func_80801784_subaddierouteDll(Actor *owner, Unk80132ED0 *other, s32 flags, RouteSphere *sphere)
{
    f32 radius;
    Actor *other_actor;

    switch (func_808016F0_subaddierouteDll(owner, other, flags)) {
        case 0:
            other_actor = func_80106790(other);
            radius = func_800EC708(owner->unk0) * 0.7f;
            sphere->radius = radius;
            ml_vec3f_copy(sphere->center, other_actor->position);
            ml_vec3f_add_3s(sphere->center, &other->unk1E);
            return 1;
        case 1:
            sphere->radius = func_8008FE3C(sphere->center) * 4.0f;
            return 1;
    }
    return 0;
}

// Limit the step distance (used with flag 0x1000).
f32 func_8080183C_subaddierouteDll(Actor *actor, f32 dist)
{
    f32 value;
    value = ml_min_f(dist, func_800EFBFC(actor->position, (f32 *) actor->actorData));
    return ml_max_f(value, (actor->scale * 1.2f) * actor->unk60_0);
}
