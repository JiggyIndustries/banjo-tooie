#include "common.h"

#include "maps.h"
#include "core2/vtx/listutils.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "gc/mapsects.h"
#include "core1/heap.h"
#include "ba/activeplayer.h"
#include "core2/model/modelbin.h"
#include "core2/map/mapModel.h"
#include "core2/gc/sky.h"
#include "core2/assetcache.h"
#include "core2/asset.h"
#include "core2/timescore.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/inflate.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"
#include "db/tex.h"
#include "gl/id.h"
#include "gl/idmake.h"
#include "id/worldmake.h"

extern s32 func_800E4BB8(s32);
extern void _idworldmake_entrypoint_2(GlIdMake *);
extern void _gcmapsects_lagoontop_entrypoint_0(void);
extern void _gcmapsects_lagoonmid_entrypoint_0(void);
extern void _gcmapsects_lagoonbot_entrypoint_0(void);
extern void func_800BEB58(ModelBin *);

f32 D_808029B0_gcmapsects[3] = {5e+01f, 5e+01f, 5e+01f};

// Group: section setup, streaming, per-frame activation, draw passes, init/free, accessors.
// Appends a section record with its AABB and bounding sphere.
void gcmapsects_entrypoint_0(s16 opaque_model, s16 translucent_model, f32 *origin, f32 *box_min, f32 *box_max,
                             f32 unk_0)
{
    MapSects *list;
    s32 slot;
    list = func_800BF704();
    slot = list->unk77;
    ml_vec3f_copy(list->unk68[slot].origin, origin);
    ml_vec3f_copy(list->unk68[slot].box_min, box_min);
    ml_vec3f_copy(list->unk68[slot].box_max, box_max);
    ml_vec3f_subtract(list->unk68[slot].box_min, D_808029B0_gcmapsects);
    ml_vec3f_add(list->unk68[slot].box_max, D_808029B0_gcmapsects);
    ml_vec3f_sum(list->unk68[slot].center, list->unk68[slot].box_min,
                  list->unk68[slot].box_max);
    ml_vec3f_apply_scale(list->unk68[slot].center, 0.5f);
    list->unk68[slot].radius =
        ml_vec3f_distance(list->unk68[slot].center, list->unk68[slot].box_min);
    list->unk68[slot].models[0] = opaque_model;
    list->unk68[slot].models[1] = translucent_model;
    list->unk68[slot].neighbors[0] = 255;
    list->unk68[slot].neighbors[1] = 255;
    list->unk68[slot].neighbors[2] = 255;
    list->unk68[slot].neighbors[3] = 255;
    list->unk68[slot].unk3C[0] = 255;
    list->unk68[slot].unk3C[1] = 255;
    list->unk68[slot].unk3C[2] = 255;
    list->unk68[slot].unk3C[3] = 255;
    list->unk68[slot].unk4C_31 = 0;
    list->unk68[slot].unk4C_30 = 0;
    list->unk68[slot].unk4C_29 = 0;
    list->unk68[slot].unk4C_28 = 0;
    list->unk68[slot].unk4C_27 = 1;
    list->unk68[slot].unk4C_24 = 1;
    list->unk68[slot].textures[0] = NULL;
    list->unk68[slot].textures[1] = NULL;
    list->unk68[slot].unk34 = unk_0;
    list->unk68[slot].unk50[0] = NULL;
    list->unk68[slot].unk50[1] = NULL;
    list->unk77++;
}

// Creates the section's opaque and translucent textures from its model assets.
void func_80800250_gcmapsects(MapSects *manager, s32 sect_index)
{
    ModelBin *asset;
    ModelBin *opaque_asset;
    ModelBin *translucent_asset;
    u16 opaque_id;
    u16 translucent_id;
    MapSection *sect;
    sect = &manager->unk68[sect_index];
    if (sect->textures[0] == NULL) {
        opaque_id = sect->models[0];
        if (opaque_id != 0) {
            // Matching: the mask is needed for the match.
            opaque_asset = asset_load(opaque_id & 0xFFFFFFFF);
            asset = opaque_asset;
            if (func_800B27FC(opaque_asset) != NULL) {
                manager->unk68[sect_index].textures[0] = _dbtex_entrypoint_0(func_800B27FC(asset));
            }
            func_800D6CEC(manager->unk68[sect_index].models[0]);
            sect = &manager->unk68[sect_index];
        }
    }
    if (sect->textures[1] == NULL) {
        translucent_id = sect->models[1];
        if (translucent_id) {
            translucent_asset = asset_load(translucent_id);
            asset = translucent_asset;
            if (func_800B27FC(translucent_asset) != NULL) {
                manager->unk68[sect_index].textures[1] = _dbtex_entrypoint_0(func_800B27FC(asset));
            }
            func_800D6CEC(manager->unk68[sect_index].models[1]);
        }
    }
}

// Frees the section's textures.
void func_8080035C_gcmapsects(MapSects *manager, s32 sect_index)
{
    if (manager->unk68[sect_index].textures[0]) {
        _dbtex_entrypoint_1(manager->unk68[sect_index].textures[0]);
        manager->unk68[sect_index].textures[0] = NULL;
    }
    if (manager->unk68[sect_index].textures[1]) {
        _dbtex_entrypoint_1(manager->unk68[sect_index].textures[1]);
        manager->unk68[sect_index].textures[1] = NULL;
    }
}

// Unloads the section's model assets, streaming state and vertex instances.
void func_808003F4_gcmapsects(MapSects *manager, s32 sect_index)
{
    s32 i;
    u16 translucent_id;

    manager->unk68[sect_index].unk4C_29 = 0;
    manager->unk68[sect_index].unk4C_31 = 0;
    if (manager->unk68[sect_index].unk4C_28) {
        func_800D70F8(manager->unk68[sect_index].models[0], 0);
        manager->unk68[sect_index].unk4C_28 = 0;
    }
    if (func_800D73CC(manager->unk68[sect_index].models[0])) {
        func_800D6CEC(manager->unk68[sect_index].models[0]);
    }
    translucent_id = manager->unk68[sect_index].models[1];
    if (translucent_id && func_800D73CC(translucent_id)) {
        func_800D70F8(manager->unk68[sect_index].models[1], 0);
        func_800D6CEC(manager->unk68[sect_index].models[1]);
    }
    if (func_800E4AF0(manager->unk68[sect_index].models[0])) {
        func_800E4BB8(manager->unk68[sect_index].models[0]);
    }
    for (i = 0; i < 2; i++) {
        if (manager->unk68[sect_index].unk50[i]) {
            _idworldmake_entrypoint_2(manager->unk68[sect_index].unk50[i]);
            _glidmake_entrypoint_4(manager->unk68[sect_index].unk50[i]);
            manager->unk68[sect_index].unk50[i] = NULL;
        }
    }
}

// Creates or frees the section's vertex instances.
void func_808005D0_gcmapsects(MapSects *manager, s32 sect_index, ModelBin *model_asset)
{
    s32 i;

    if (!model_asset) {
        for (i = 0; i < 2; i++) {
            if (manager->unk68[sect_index].unk50[i]) {
                _idworldmake_entrypoint_2(manager->unk68[sect_index].unk50[i]);
                _glidmake_entrypoint_4(manager->unk68[sect_index].unk50[i]);
                manager->unk68[sect_index].unk50[i] = NULL;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (manager->unk68[sect_index].models[i] && (manager->unk81 & (1 << i)) &&
                !manager->unk68[sect_index].unk50[i]) {
                if (func_800B274C(i
                                      ? asset_load(manager->unk68[sect_index].models[i])
                                      : model_asset)) {
                    manager->unk68[sect_index].unk50[i] =
                        _glidmake_entrypoint_5(manager->unk68[sect_index].models[i],
                                               manager->unk68[sect_index].origin);
                } else {
                    manager->unk68[sect_index].unk50[i] = NULL;
                }
                if (manager->unk68[sect_index].unk50[i]) {
                    _idworldmake_entrypoint_0(manager->unk68[sect_index].unk50[i], 2);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            if (manager->unk68[sect_index].unk50[i]) {
                _glid_entrypoint_5(
                    manager->unk68[sect_index].unk50[i],
                    modelbin_getVtxList(i ? asset_load(manager->unk68[sect_index].models[1])
                                          : model_asset));
            }
        }
    }
}

void gcmapsects_entrypoint_1(s16 sect_index, s32 flag)
{
    MapSects *list;
    MapSection *sect;

    list = func_800BF704();
    sect = &list->unk68[sect_index];
    sect->unk4C_27 = flag;
}

void gcmapsects_entrypoint_2(s16 sect_index, s32 flag)
{
    MapSects *list;
    MapSection *sect;

    list = func_800BF704();
    sect = &list->unk68[sect_index];
    sect->unk4C_24 = flag;
}

// Links two sections as neighbours (up to 4 links each, 0xFF = free slot).
void gcmapsects_entrypoint_3(s16 sect_a, s16 sect_b)
{
    MapSects *list;
    s32 i;

    list = func_800BF704();
    for (i = 0; i < 4; i++) {
        if (list->unk68[sect_a].neighbors[i] == 0xFF) {
            list->unk68[sect_a].neighbors[i] = sect_b;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (list->unk68[sect_b].neighbors[i] == 0xFF) {
            list->unk68[sect_b].neighbors[i] = sect_a;
            break;
        }
    }
}

// Loads and locks the model assets of the active sections.
void func_80800A08_gcmapsects(MapSects *manager, s32 load_all)
{
    s32 i;
    MapSection *sect;
    u16 model_id;

    for (i = 0; i < manager->unk77; i++) {
        sect = &manager->unk68[i];
        if (sect->unk4C_29 || load_all) {
            model_id = sect->models[0];
            if (model_id && !func_800D73CC(model_id)) {
                func_800D5B24();
                asset_load(manager->unk68[i].models[0]);
                func_800D70F8(manager->unk68[i].models[0], 1);
                manager->unk68[i].unk4C_28 = 1;
            }
            model_id = manager->unk68[i].models[1];
            if (model_id && !func_800D73CC(model_id)) {
                func_800D5B24();
                asset_load(manager->unk68[i].models[1]);
                func_800D70F8(manager->unk68[i].models[1], 1);
            }
        }
        func_80800250_gcmapsects(manager, i);
    }
    if (!func_800DB9B0())
        manager->unk78 = 1;
}

void func_80800B58_gcmapsects(MapSects *manager)
{
    s32 i;

    for (i = 0; i < manager->unk77; i++) {
        if (manager->unk68[i].unk4C_29 &&
            !func_800D73CC(manager->unk68[i].models[0])) {
            if (func_800E488C(manager->unk68[i].models[0])) {
                asset_load(manager->unk68[i].models[0]);
                func_800D70F8(manager->unk68[i].models[0], 1);
                manager->unk68[i].unk4C_28 = 1;
            } else {
                manager->unk68[i].unk4C_31 = 0;
                manager->unk68[i].unk4C_30 = 0;
            }
        }
    }
}

// Unloads all sections.
void func_80800C54_gcmapsects(MapSects *manager)
{
    s32 i;

    for (i = 0; i < manager->unk77; i++) {
        func_808003F4_gcmapsects(manager, i);
        func_8080035C_gcmapsects(manager, i);
    }
}

// Group: geometry queries on the active section models (point lookup, ray, sweep, sphere).
// Returns the index of the section whose AABB contains point, or -1.
s32 gcmapsects_entrypoint_4(f32 *point)
{
    MapSects *list;
    s32 i;
    list = func_800BF704();
    if (!list->unk77)
        return -1;
    for (i = 0; i < list->unk77; i++) {
        if (ml_vec3f_inside_box_vec3f(list->unk68[i].box_min, list->unk68[i].box_max,
                          point))
            return i;
    }
    return -1;
}

u32 gcmapsects_entrypoint_5(s32 sect_index)
{
    MapSects *list;

    if (sect_index == -1) {
        return 1U;
    }
    list = func_800BF704();
    if (list->unk77 == 0) {
        return 1U;
    }
    return list->unk68[sect_index].unk4C_30;
}

// Activates the section and its neighbours if the point is inside it; returns the index or -1.
s32 func_80800DC8_gcmapsects(MapSects *map, s32 sect_index, f32 *point)
{
    s32 i;

    if (position_isWithinRangeOf(map->unk68[sect_index].center, map->unk68[sect_index].radius,
                      point) &&
        ml_vec3f_inside_box_vec3f(map->unk68[sect_index].box_min, map->unk68[sect_index].box_max,
                      point)) {
        map->unk68[sect_index].unk4C_31 = 1;
        map->unk68[sect_index].unk4C_29 = 1;
        map->unk68[sect_index].unk4C_30 = 1;
        if (map->unk68[sect_index].unk4C_27)
            map->unk7B = 1;
        if (map->unk68[sect_index].unk4C_24)
            map->unk7E = 1;
        for (i = 0; i < 4; i++) {
            if (map->unk68[sect_index].neighbors[i] == 0xFF)
                break;
            map->unk68[map->unk68[sect_index].neighbors[i]].unk4C_31 = 1;
            map->unk68[map->unk68[sect_index].neighbors[i]].unk4C_29 = 1;
        }
        return sect_index;
    }
    return -1;
}

s32 gcmapsects_entrypoint_6(MapSects *map, f32 *point, f32 *out_value)
{
    f32 neg_one = -1.0f;
    s32 i;
    s32 search_all;
    s32 cached_idx;
    f32 best_value;
    f32 section_value;
    search_all = 1;
    best_value = -1.0f;
    cached_idx = map->unk74;
    if (cached_idx != -1 &&
        ml_vec3f_inside_box_vec3f(map->unk68[cached_idx].box_min, map->unk68[cached_idx].box_max, point)) {
        search_all = 0;
        section_value = map->unk68[cached_idx].unk34;
        if (neg_one != section_value && (best_value < section_value || best_value == -1.0f)) {
            best_value = section_value;
        }
    }
#ifndef AVOID_UB
    // Matching: the empty test reads the loop counter before it is initialised, which overlaps its live range with search_all.
    if (i) {
    }
#endif
    if (search_all) {
        for (i = 0; i < map->unk77; i++) {
            if (position_isWithinRangeOf(map->unk68[i].center, map->unk68[i].radius,
                              point) &&
                ml_vec3f_inside_box_vec3f(map->unk68[i].box_min, map->unk68[i].box_max,
                              point)) {
                section_value = map->unk68[i].unk34;
                if (neg_one != section_value && (best_value < section_value || best_value == -1.0f)) {
                    best_value = section_value;
                }
            }
        }
    }
    if (best_value != -1.0f) {
        if (best_value - 2000.0f < point[1] && point[1] < best_value + 2000.0f) {
            return 0;
        }
        *out_value = best_value;
        return 1;
    }
    return 0;
}

// Activates the section and its neighbours if it is inside the view frustum.
int func_80801174_gcmapsects(MapSects *map, s32 sect_index)
{
    s32 i;
    if (map->unk68[sect_index].unk4C_31)
        return 1;
    if (func_800E3E8C(map->unk68[sect_index].center, map->unk68[sect_index].radius) &&
        viewport_isBoundingBoxInFrustum(map->unk68[sect_index].box_min, map->unk68[sect_index].box_max)) {
        map->unk68[sect_index].unk4C_31 = 1;
        map->unk68[sect_index].unk4C_29 = 1;

        if (map->unk68[sect_index].unk4C_27)
            map->unk7B = 1;
        if (map->unk68[sect_index].unk4C_24)
            map->unk7E = 1;
        for (i = 0; i < 4; i++) {
            if (map->unk68[sect_index].neighbors[i] == 0xFF)
                break;
            map->unk68[map->unk68[sect_index].neighbors[i]].unk4C_31 = 1;
            map->unk68[map->unk68[sect_index].neighbors[i]].unk4C_29 = 1;
        }
        return 1;
    }
    return 0;
}

// Activates the section if the point is inside its bounding sphere.
s32 func_80801320_gcmapsects(MapSects *map, s32 sect_index, f32 *point)
{
    if (map->unk68[sect_index].unk4C_30) {
        return 1;
    }
    if (position_isWithinRangeOf(map->unk68[sect_index].center, map->unk68[sect_index].radius,
                      point)) {
        map->unk68[sect_index].unk4C_29 = 1;
        map->unk68[sect_index].unk4C_30 = 1;
        return 1;
    }
    return 0;
}

void func_808013C0_gcmapsects(MapSects *map, s32 sect_index)
{
    s32 i;
    u8 neighbor;
    if (map->unk68[sect_index].unk4C_30) {
        for (i = 0; i < 4; i++) {
            neighbor = map->unk68[sect_index].unk3C[i];
            if (neighbor == 0xFF)
                break;
            map->unk68[neighbor].unk4C_31 = 0;
        }
    }
}

// Returns the index of the section containing point (last found section first), or -1.
s32 gcmapsects_entrypoint_7(f32 *point)
{
    MapSects *map;
    s32 i;

    map = func_800BF704();
    i = map->unk74;
    if (i != -1 && ml_vec3f_inside_box_vec3f(map->unk68[i].box_min,
                                       map->unk68[i].box_max, point)) {
        return i;
    }
    for (i = 0; i < map->unk77; i++) {
        if (position_isWithinRangeOf(map->unk68[i].center, map->unk68[i].radius,
                          point) &&
            ml_vec3f_inside_box_vec3f(map->unk68[i].box_min, map->unk68[i].box_max,
                          point)) {
            return i;
        }
    }
    return -1;
}

void gcmapsects_entrypoint_8(MapSects *this)
{
    this->unk78 = 0;
}

// Activates sections from the player position.
void func_80801554_gcmapsects(MapSects *map)
{
    s32 i;
    f32 player_pos[3];
    s32 found;
    s32 result;

    activePlayer_getCoords(player_pos);
    if (func_80090128()) {
        if (!map->unk80) {
            found = -1;
            for (i = 0; i < map->unk77; i++) {
                result = func_80800DC8_gcmapsects(map, i, player_pos);
                if (result != -1) {
                    found = result;
                }
            }
            map->unk74 = found;
            map->unk82 = 1;
        } else {
            for (i = 0; i < map->unk77; i++) {
                func_80801320_gcmapsects(map, i, player_pos);
            }
        }
    }
}

void func_80801640_gcmapsects(MapSects *map)
{
    s32 i;
    f32 pos[3];
    s32 j;

    viewport_getPosition_vec3f(pos);

    if (map->unk80 == 0) {
        for (i = 0; i < (s32) map->unk77; i++) {
            func_80800DC8_gcmapsects(map, i, pos);
        }
    } else {
        j = 0;

        if ((s32) map->unk77 > 0) {
            do {
                func_80801174_gcmapsects(map, j);
                func_80801320_gcmapsects(map, j, pos);
                j += 1;
            } while (j < (s32) map->unk77);
            j = 0;
        }

        if ((s32) map->unk77 > 0) {
            do {
                func_808013C0_gcmapsects(map, j);
                j += 1;
            } while (j < (s32) map->unk77);
        }
    }
}

void func_80801724_gcmapsects(MapSects *map, s32 mode)
{
    switch (map->unk7F) {
        case 1:
            break;
        case 2:
            func_800F4CC0(character_getActiveIndex());
    }
    map->unk7F = mode;
    switch (map->unk7F) {
        case 1:
            break;
        case 2:
            func_800F4CEC(character_getActiveIndex(), 0x77);
    }
}

// Per-frame update.
void gcmapsects_entrypoint_9(MapSects *map)
{
    s32 i;
    map->unk7B = map->unk79;
    map->unk7E = map->unk7D;
    for (i = 0; i < map->unk77; i++) {
        map->unk68[i].unk4C_31 = 0;
        map->unk68[i].unk4C_30 = 0;
        map->unk68[i].unk4C_26 = map->unk68[i].unk4C_29;
        map->unk68[i].unk4C_29 = map->unk83;
    }
    switch (map->unk7F) {
        case 1:
            if (func_800DB9B0())
                func_80801724_gcmapsects(map, 2);
            break;
        case 2:
            if (!func_800DB9B0())
                func_80801724_gcmapsects(map, 1);
            break;
    }
    switch (map->unk7F) {
        case 1:
            func_80801554_gcmapsects(map);
            func_80801640_gcmapsects(map);
            break;
        case 2:
            map->unk78 = 0;
    }
    if (map->unk6C)
        map->unk6C(map);
    for (i = 0; i < map->unk77; i++) {
        if (!map->unk68[i].unk4C_29)
            func_808003F4_gcmapsects(map, i);
    }
    if (!map->unk78)
        func_80800A08_gcmapsects(map, map->unk83);
    else
        func_80800B58_gcmapsects(map);
    for (i = 0; i < map->unk77; i++) {
        if (map->unk68[i].unk4C_29)
            func_808005D0_gcmapsects(map, i,
                                     func_800D6B0C(map->unk68[i].models[0]));
    }
}

void gcmapsects_entrypoint_10(s32 count)
{
    MapSects *map;

    map = func_800BF704();
    if (count != 0) {
        map->unk76 = count;
        map->unk68 = heap_alloc(map->unk76 * sizeof(MapSection));
    }
}

void gcmapsects_entrypoint_11(s32 unk_0, s32 unk_1)
{
    MapSects *map;
    map = func_800BF704();
    map->unk79 = unk_0;
    map->unk7D = unk_1;
}

void gcmapsects_entrypoint_12(void (*unk_0)(MapSects *))
{
    func_800BF704()->unk6C = unk_0;
}

void gcmapsects_entrypoint_13(s32 unk_0)
{
    MapSects *map;

    map = func_800BF704();
    map->unk80 = unk_0;
}

void gcmapsects_entrypoint_14(s32 unk_0)
{
    MapSects *map = func_800BF704();
    map->unk81 = unk_0;
}

// Init; only the Jolly Roger's Lagoon maps (0x1A7-0x1A9) set up sections.
void gcmapsects_entrypoint_15(MapSects *map)
{
    s32 i;
    s32 map_id;

    map->unk68 = NULL;
    map->unk77 = 0;
    map->unk76 = 0;
    map->unk78 = 0;
    map->unk7C = 0;
    map->unk7B = 1;
    map->unk7E = 1;
    map->unk7A = 1;
    map->unk7F = 3;
    map->unk74 = -1;
    map->unk82 = 0;
    map->unk6C = NULL;
    map->unk79 = 0;
    map->unk7D = 0;
    map->unk80 = 0;
    map->unk81 = 0;
    map->unk70 = 0.0f;
    map_id = map_getCurrent();
    switch (map_id) {
        case 0x1A7:
            _gcmapsects_lagoontop_entrypoint_0();
            map->unk83 = 1;
            break;
        case 0x1A8:
            _gcmapsects_lagoonmid_entrypoint_0();
            map->unk83 = 1;
            break;
        case 0x1A9:
            _gcmapsects_lagoonbot_entrypoint_0();
            map->unk83 = 1;
    }
    if (map->unk77) {
        func_80801724_gcmapsects(map, 1);
    }
    for (i = 0; i < map->unk77; i++) {
        map->unk68[i].unk4C_31 = 0;
        map->unk68[i].unk4C_30 = 1;
        map->unk68[i].unk4C_26 = map->unk68[i].unk4C_29;
        map->unk68[i].unk4C_29 = map->unk83;
    }
    func_80800A08_gcmapsects(map, map->unk83);
}

// Frees all sections.
void gcmapsects_entrypoint_16(MapSects *map)
{
    if (map->unk77 || map->unk76) {
        func_80800C54_gcmapsects(map);
        heap_free(map->unk68);
        map->unk68 = NULL;
        map->unk77 = 0;
        map->unk76 = 0;
        map->unk78 = 0;
        map->unk7B = 1;
        map->unk7E = 1;
        map->unk7C = 0;
        map->unk7F = 3;
        map->unk70 = 0.0f;
    }
}

void gcmapsects_entrypoint_17(MapSects *map)
{
    func_80801640_gcmapsects(map);
    if (map->unk7B != map->unk7A) {
        if (map->unk7B != 0) {
            func_800BFF4C();
        }

        else {
            func_800BFF28();
        }
        map->unk7A = map->unk7B;
    }
    func_800BF4DC(1, map->unk7E);
}

// Draws the opaque section models.
void gcmapsects_entrypoint_18(MapSects *map, GraphicsBuffers *unk_0)
{
    s32 i;
    ModelBin *model;
    VertexList *model_data;
    s32 model_id;
    u8 unk_1;

    for (i = 0; i < map->unk77; i++) {
        if (!map->unk68[i].unk4C_31) {
            continue;
        }

        model_id = map->unk68[i].models[0];

        if (!model_id) {
            continue;
        }

        model = asset_load(model_id);

        if (!model) {
            continue;
        }

        model_data = modelbin_getVtxList(model);
        func_800BF774();
        modelRender_setDepthMode(1);
        unk_1 = func_800D731C(model_id);

        if (unk_1) {
            modelRender_setAnimatedTexturesCacheId(unk_1);
        }

        modelRender_setTextureList(map->unk68[i].textures[0]);
        modelRender_setVertexList(model_data);
        func_800DF440(0);
        func_800DF428(29999.0f);
        func_800DF4B0(2);

        if (!func_800DE448(map->unk68[i].origin, NULL, 1.0f, NULL, model)) {
            func_800D62E4(map->unk68[i].models[0]);
        }
    }
}

// Draws the translucent section models.
void gcmapsects_entrypoint_19(MapSects *map, GraphicsBuffers *unk_0)
{
    s32 i;
    ModelBin *model;
    VertexList *model_data;
    u16 model_id;

    for (i = 0; i < map->unk77; i++) {
        if (!map->unk68[i].unk4C_31) {
            continue;
        }

        model_id = map->unk68[i].models[1];

        if (!model_id) {
            continue;
        }

        model = asset_load(model_id);

        if (model == NULL) {
            continue;
        }

        model_data = modelbin_getVtxList(model);
        func_800BF774();
        modelRender_setDepthMode(2);
        func_800DF440(0);
        func_800DF428(29999.0f);
        modelRender_setTextureList(map->unk68[i].textures[1]);
        modelRender_setVertexList(model_data);
        func_800DF4B0(2);

        if (!func_800DE448(map->unk68[i].origin, NULL, 1.0f, NULL, model)) {
            func_800D62E4(map->unk68[i].models[1]);
        }
    }
}

s32 gcmapsects_entrypoint_20(MapSects *map, f32 *unk_0, f32 *unk_1,
                             void *unk_2, s32 unk_3, f32 unk_4)
{
    ModelBin *model;
    CollisionList *geo;
    s32 i;

    for (i = 0; i < map->unk77; i++) {
        if (map->unk68[i].unk4C_30) {
            model = asset_load(map->unk68[i].models[0]);
            geo = func_800B2720(model);
            return func_800AD2C8(geo, modelbin_getVtxList(model), unk_0, unk_1,
                                 map->unk68[i].origin, unk_2, unk_3, unk_4);
        }
    }
    return 0;
}

int gcmapsects_entrypoint_21(MapSects *map, f32 *unk_0, f32 *unk_1, f32 *unk_2, f32 unk_3)
{
    ModelBin *model;
    CollisionList *geo;
    s32 i;

    for (i = 0; i < map->unk77; i++) {
        if (map->unk68[i].unk4C_30) {
            model = asset_load(map->unk68[i].models[0]);
            geo = func_800B2720(model);
            return func_800AD894(geo, modelbin_getVtxList(model), unk_0, unk_1, unk_2,
                                 map->unk68[i].origin, unk_3);
        }
    }
    return 0;
}

CollisionTri *gcmapsects_entrypoint_22(MapSects *map, f32 *unk_0, f32 *unk_1, f32 *unk_2, s32 flags)
{
    CollisionTri *result;
    s32 i;
    MapSection *sect;
    ModelBin *model;
    CollisionList *geo;
    CollisionList *trans_geo;

    result = NULL;
    if (map->unk77 == 0) {
        return NULL;
    }
    func_800BEB58(NULL);
    for (i = 0; i < map->unk77; i++) {
        sect = &map->unk68[i];
        if (sect->unk4C_30) {
            model = asset_load(sect->models[0]);
            if (model) {
                func_800D62E4(map->unk68[i].models[0]);
                if ((flags & 0x1F00) == 0x1F00) {
                    result = NULL;
                } else {
                    geo = func_800B2720(model);
                    result = func_800AB868(geo, modelbin_getVtxList(model),
                                            map->unk68[i].origin, NULL, 1.0f,
                                            unk_0, unk_1, unk_2, flags);
                }
                if (result) {
                    func_800BEB58(model);
                    return result;
                }
                if (map->unk68[i].models[1]) {
                    model = asset_load(map->unk68[i].models[1]);
                    func_800D62E4(map->unk68[i].models[1]);
                    trans_geo = func_800B2720(model);
                    if (trans_geo) {
                        result = func_800AB868(trans_geo, modelbin_getVtxList(model),
                                                map->unk68[i].origin, NULL, 1.0f,
                                                unk_0, unk_1, unk_2, flags);
                    }
                }
            }
        }
    }
    return result;
}

CollisionTri *gcmapsects_entrypoint_23(MapSects *map, f32 *unk_0, f32 *unk_1, f32 unk_2, f32 *unk_3,
                                       s32 unk_4, s32 unk_5)
{
    CollisionList *geo;
    ModelBin *model;
    CollisionTri *result;
    s32 i;
    MapSection *sect;
    result = NULL;
    if (map->unk77 == 0)
        return NULL;
    func_800BEB58(NULL);
    for (i = 0; i < map->unk77; i++) {
        sect = &map->unk68[i];

        if (sect->unk4C_30) {
            model = asset_load(sect->models[0]);
            if (model) {
                func_800D62E4(map->unk68[i].models[0]);
                geo = func_800B2720(model);
                result =
                    func_800AC848(geo, modelbin_getVtxList(model), map->unk68[i].origin, NULL,
                                  1.0f, unk_0, unk_1, unk_2, unk_3, unk_4, unk_5);
                if (result) {
                    func_800BEB58(model);
                    return result;
                }
            }
        }
    }
    return result;
}

s32 gcmapsects_entrypoint_24(MapSects *map)
{
    s32 ready;
    ready = map->unk82 != 0;
    if (ready != 0) {
        return (map->unk74 + 1) == 0;
    }
#ifdef AVOID_UB
    return ready;
#endif
}

// Collision query against one section's opaque model, then its translucent model
CollisionTri *gcmapsects_entrypoint_25(MapSects *state, s32 section_idx, f32 *arg2, f32 *arg3, f32 *arg4,
                                       u32 mask)
{
    CollisionTri *hit;
    ModelBin *model;
    s32 offset;
    hit = NULL;
    if (!state->unk77)
        return NULL;
    func_800BEB58(NULL);
    // Matching: the unused offset is needed for the match.
    offset = section_idx * sizeof(MapSection);
    model = asset_load(state->unk68[section_idx].models[0]);
    // Matching: empty block steers IDO's code generation.
    if (1) {
    }
    if (model) {
        func_800D62E4(state->unk68[section_idx].models[0]);

        if ((mask & 0x1F00) != 0x1F00) {
            hit = func_800AB868(func_800B2720(model), modelbin_getVtxList(model),
                                state->unk68[section_idx].origin, NULL, 1.0f, arg2, arg3, arg4,
                                mask);
        }

        if (hit)
            func_800BEB58(model);

        else if (state->unk68[section_idx].models[1]) {
            model = asset_load(state->unk68[section_idx].models[1]);
            func_800D62E4(state->unk68[section_idx].models[1]);
            if (func_800B2720(model))
                hit = func_800AB868(func_800B2720(model), modelbin_getVtxList(model),
                                    state->unk68[section_idx].origin, NULL, 1.0f, arg2, arg3,
                                    arg4, mask);
        }
    }
    return hit;
}

CollisionTri *gcmapsects_entrypoint_26(MapSects *sections, f32 *arg1, f32 arg2, f32 *arg3,
                                       s32 arg4)
{
    ModelBin *model;
    CollisionTri *hit;
    s32 i;
    CollisionList *geo;

    hit = NULL;
    if (sections->unk77 == 0) {
        return NULL;
    }
    func_800BEB58(NULL);
    for (i = 0; i < sections->unk77; i++) {
        if (sections->unk68[i].unk4C_30) {
            model = asset_load(sections->unk68[i].models[0]);
            if (model) {
                func_800D62E4(sections->unk68[i].models[0]);
                geo = func_800B2720(model);
                hit = func_800AD1AC(geo, modelbin_getVtxList(model), sections->unk68[i].origin, NULL,
                                    1.0f, arg1, arg2, arg3, arg4);
                if (hit) {
                    func_800BEB58(model);
                    return hit;
                }
            }
        }
    }
    return hit;
}

s32 gcmapsects_entrypoint_27(s32 section_idx)
{
    MapSects *state;
    s32 offset;

    state = func_800BF704();
    if (state->unk77 == 0) {
        return 0;
    }
    // Matching: the unused offset is needed for the match.
    offset = section_idx * sizeof(MapSection);
    if (state->unk68[section_idx].unk4C_31) {
        if (func_800D6B0C(state->unk68[section_idx].models[0])) {
            func_800D62E4(state->unk68[section_idx].models[0]);
            return 1;
        }
    }
    return 0;
}
