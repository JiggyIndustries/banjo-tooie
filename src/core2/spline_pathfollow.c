#include "core2/spline_pathfollow.h"
#include "gl/spline/Dll.h"

GlSplines D_8012BE70;

s32 D_8011B920 = 0;
u32 D_8011B924[15] = {0xFFFFFFFF, 0xFF,       0xFF,     0xFFFF00FF, 0xFF00FF,
                      0xFF808080, 0xFF8000FF, 0x808080, 0x8080,     0xFF400000,
                      0x40800000, 0x40400000, 0x0,      0x0,        0x0};

GlSplines *func_800D7400(void)
{
    return &D_8012BE70;
}

void func_800D740C(void)
{
    D_8012BE70.unk18C = 0;
}

void func_800D7418(void)
{
    _glsplineDll_entrypoint_0(&D_8012BE70);
}

void func_800D743C(void)
{
    _glsplineDll_entrypoint_1(&D_8012BE70);
}

void func_800D7460(void)
{
    func_800D743C();
    func_800D7418();
}

s32 func_800D7488(s16 arg0, s16 arg1)
{
    s16* points;
    s16* nodes;

    D_8012BE70.path_count++;
    points = handle_realloc(D_8012BE70.path_list, D_8012BE70.path_count * sizeof(s16));
    nodes = handle_realloc(D_8012BE70.node_list, D_8012BE70.path_count * sizeof(s16));
    points[D_8012BE70.path_count - 1] = arg0;
    nodes[D_8012BE70.path_count - 1] = arg1;
    return D_8012BE70.path_count - 1;
}

Unk800C7A68 *func_800D7520(s32 index)
{
    if (index == -1) {
        return NULL;
    }
    return handle_getPointer(((s16*)handle_getPointer(D_8012BE70.path_list))[index]);
}

GlSplineNode* func_800D7570(s32 index)
{
    s16* list;
    GlSplineNodes* nodes;

    list = handle_getPointer(D_8012BE70.node_list);
    if (index == -1) {
        return NULL;
    }
    nodes = handle_getPointer(list[index]);
    if (nodes->count == 0) {
        return NULL;
    }
    return nodes->nodes;
}

s32 func_800D75DC(s32 index, f32 dist)
{
    s16* list;
    GlSplineNodes* nodes;
    GlSplineNode* node;
    GlSplineNode* end;
    s32 i;

    list = handle_getPointer(D_8012BE70.node_list);
    if (index == -1) {
        return 0;
    }
    nodes = handle_getPointer(list[index]);
    if (nodes->count == 0) {
        return 0;
    }
    node = nodes->nodes;
    end = nodes->count + nodes->nodes;
    for (i = 0; node < end && (node->t < dist || (dist == 1.0f && 1.0f == node->t)); node++) {
        i++;
    }
    return i;
}

f32 func_800D7708(s32 index, f32 dist, s32 arg2)
{
    return func_800C7AE4(func_800D7520(index), dist, 1.0f) / ((f32)arg2 / 4);
}

void func_800D7754(Actor* actor, s32 arg1)
{
    Unk80105494* record;

    record = func_80105494(actor);
    switch (arg1) {
        case 1:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 1;
            record->unk24_15 = 1;
            record->unk24_14 = 1;
            break;
        case 2:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_15 = 0;
            break;
        case 3:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_15 = 1;
            break;
        case 4:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_14 = 0;
            break;
        case 5:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_14 = 1;
            break;
        case 6:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_15 = 0;
            record->unk24_14 = 0;
            break;
        case 7:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_15 = 1;
            record->unk24_14 = 1;
            break;
    }
}

void func_800D7900(Actor* actor)
{
}

void func_800D7908(Actor* actor, f32 target[3])
{
    f32 rot[3];

    func_800A516C(rot, target, actor->position);
    actor->unk54 = rot[1];
    actor->unk50 = rot[0];
}

void func_800D7948(Actor* actor, s32 flags, s32 arg2, s32 arg3)
{
    Unk80105494* record;
    f32 sp70[3];
    f32 sp64[3];
    s32 i;
    f32 sp54[3];
    Unk8012C014Entry* entry;
    Actor* other;
    f32 sp40[3];
    f32 dist;
    f32 t;

    record = func_80105494(actor);
    if (flags & 0x300) {
        func_800C810C(func_800D7520(record->path_index), record->path_t, sp70, sp64);
        if (flags & 1) {
            if (flags & 0x100) {
                actor->unk54 = sp64[1];
            }
            if (flags & 0x200) {
                actor->unk50 = sp64[0];
            }
        } else {
            if (flags & 0x100) {
                if (sp64[1] >= 180.0f) {
                    actor->unk54 = sp64[1] - 180.0f;
                } else {
                    actor->unk54 = sp64[1] + 180.0f;
                }
            }
            if (flags & 0x200) {
                actor->unk50 = 360.0f - sp64[0];
            }
        }
    }
    if (record->unk24_6 != 0) {
        entry = D_8012BE70.slots - 1 + record->unk24_6;
        if (entry->is_prop) {
            for (i = 0; i < 3; i++) {
                sp54[i] = entry->unk2[i];
            }
        } else {
            for (i = 0; i < 3; i++) {
                sp54[i] = (&entry->handle->unk0->unk4)[i];
            }
        }
        func_800D7908(actor, sp54);
    } else if (record->unk28_0 != 0) {
        other = actorList_getFromMarker(D_8012BE70.actors[record->unk28_0]);
        func_800D7908(actor, other->position);
    } else if (record->unk24_13) {
        activePlayer_getCoords(sp40);
        func_800D7908(actor, sp40);
    } else {
        dist = record->unk44_31 ? D_8012BE70.time : record->path_t;
        if (record->seg_t_start <= dist && dist < record->seg_t_end) {
            t = (dist - record->seg_t_start) / (record->seg_t_end - record->seg_t_start);
            if (record->seg_flags & 1) {
                if (flags & 0x800) {
                    actor->unk54 = ml_normalizeAngle_f(mlDiffDegF(record->seg_yaw_end, record->seg_yaw_start) * t + record->seg_yaw_start);
                }
                if (flags & 0x1000) {
                    actor->unk50 = ml_normalizeAngle_f(mlDiffDegF(record->seg_pitch_end, record->seg_pitch_start) * t + record->seg_pitch_start);
                }
            }
            if (record->seg_flags & 2) {
                record->speed = (record->seg_speed_end - record->seg_speed_start) * t + record->seg_speed_start;
            }
        } else if (record->seg_t_start != 0.0f || record->seg_t_end != 0.0f) {
            record->seg_t_start = 0;
            record->unk44_31 = 0;
            record->seg_t_end = 0;
        }
    }
    func_800D7900(actor);
    actor->rotation[1] = actor->unk54;
    actor->rotation[0] = actor->unk50;
}

s32 func_800D7DE8(Actor* actor)
{
    Unk80105494* record;

    record = func_80105494(actor);
    return (record->unk24_15 ? 0x800 : 0x100) + (record->unk24_14 ? 0x1000 : 0x200);
}

s32 func_800D7E38(Actor* actor, s32 index, s32 begin, s32 end, s32 count, s32 stride)
{
    s16* list;
    Unk80105494* record;
    GlSplineNodes* nodes;
    GlSplineNode* node;
    s32 ret;
    GlSplineNode* last;
    f32 dist;

    list = handle_getPointer(D_8012BE70.node_list);
    ret = 0;
    record = func_80105494(actor);
    nodes = handle_getPointer(list[index]);
    if (nodes->count == 0) {
        return 0;
    }
    node = nodes->nodes + ((begin == -9999) ? nodes->count - 1 : begin);
    last = nodes->nodes + ((end == -9999) ? nodes->count + count : end);
    for (; node != last && ret != 1; node += stride) {
        if ((stride >= 1 && node->unk10_0 == 0) || (stride < 0 && node->unk10_0 == 1)) {
            if (D_8011B920 == 1) {
                dist = record->path_t;
            }
            ret = _glsplinenode_entrypoint_1(&D_8012BE70, actor, node, nodes);
            if ((record->seg_t_start != 0.0f || record->seg_t_end != 0.0f) && (!(record->seg_t_start <= record->path_t) || !(record->path_t < record->seg_t_end))) {
                record->seg_t_start = 0.0f;
                record->seg_t_end = 0.0f;
            }
        }
    }
    if (D_8011B920 == 1 && ret == 1) {
        record->path_t = 0.00001f + dist;
    }
    return ret;
}

s32 func_800D8070(Actor* actor, s32 flags, s32 arg2, s32 arg3)
{
    s32 start;
    s32 end;
    s32 looped;
    Unk80105494* record;
    f32 speed;
    Unk800C7A68* spline;
    s32 cur;
    s32 prev;

    looped = 0;
    record = func_80105494(actor);
    speed = record->speed;
    if (record->path_index == -1) {
        return 0;
    }
    record->unk10 = record->path_t;
    start = func_800D75DC(record->path_index, record->path_t);
    if (record->unk20 == 0.0f && record->unk24_9 == 0 && record->unk28_7 == 0 && record->unk28_18 == 0 && record->unk2C == 0.0f) {
        spline = handle_getPointer(((s16*)handle_getPointer(D_8012BE70.path_list))[record->path_index]);
        record->path_t = func_800C8070(spline, record->path_t, speed, &looped);
        func_800C7A68(spline, record->path_t, actor->position);
    } else {
        if (record->unk20 != 0.0f) {
            record->unk20 -= record->unk18_30 ? _glintrosyncDll_entrypoint_5() : time_getDelta();
            if (record->unk20 < 0.0f) {
                record->unk20 = 0.0f;
            }
        }
        if (record->unk28_7 != 0 && flag_getValue(_seqdefine_entrypoint_0(record->unk28_7 - 1))) {
            if (record->unk28_6) {
                record->unk28_6 = 0;
                flag_setValueFalse(_seqdefine_entrypoint_0(record->unk28_7 - 1));
            }
            record->unk28_7 = 0;
        }
        if (record->unk28_18 != 0 && D_8012BE70.counters[record->unk28_18 - 1] == 0) {
            record->unk28_18 = 0;
        }
        if (record->unk2C > 0.0f && _capod_entrypoint_16(record->unk2C)) {
            record->unk2C = 0.0f;
        }
    }
    end = func_800D75DC(record->path_index, record->path_t);
    if (!record->unk0_0) {
        record->unk0_0 = 1;
        actor->rotation[1] = actor->unk54;
        actor->rotation[0] = actor->unk50;
    }
    if (start == end && looped == 0) {
        func_800D7948(actor, flags, arg2, arg3);
        return 1;
    }
    prev = func_800D7DE8(actor);
    if (speed > 0.0f) {
        if (looped == 0) {
            if (func_800D7E38(actor, record->path_index, start, end, 0, 1) == 2) {
                D_8012BE70.unk18C = 1;
            }
        } else if (!func_800D7E38(actor, record->path_index, start, -9999, 0, 1)) {
            func_800D7E38(actor, record->path_index, func_800D75DC(record->path_index, func_800C7E28(func_800D7520(record->path_index))), end, 0, 1);
        }
    } else if (speed < 0.0f) {
        if (looped == 0) {
            func_800D7E38(actor, record->path_index, start - 1, end - 1, 0, -1);
        } else if (!func_800D7E38(actor, record->path_index, start - 1, -1, 0, -1)) {
            func_800D7E38(actor, record->path_index, -9999, end - 1, 0, -1);
        }
    }
    cur = func_800D7DE8(actor);
    if (prev == cur || (prev != cur && prev != (flags & 0x3F00))) {
        func_800D7948(actor, flags, arg2, arg3);
    } else {
        func_800D7948(actor, (flags & ~0x3F00) | (cur & 0x3F00), arg2, arg3);
    }
    return 1;
}

s32 func_800D8588(Actor* actor, s32 flags, s32 arg2, s32 arg3)
{
    s32 ret;
    Unk80105494* record;

    ret = 0;
    record = func_80105494(actor);
    do {
        D_8012BE70.unk18C = 0;
        ret += func_800D8070(actor, flags, arg2, arg3);
    } while (D_8012BE70.unk18C);
    if (record->script_id) {
        _glsplinecs_entrypoint_1(&D_8012BE70, actor);
    }
    return ret ? 1 : 0;
}

void func_800D8648(s32 index, f32* pos)
{
    Unk800C7A68* spline;

    spline = func_800D7520(index);
    ml_vec3f_copy(spline->unk14[0], pos);
}

void func_800D8674(void)
{
    s32 i;

    if (D_8012BE70.slots != NULL) {
        D_8012BE70.slots = defrag(D_8012BE70.slots);
    }
    for (i = 0; i < D_8012BE70.path_count; i++) {
    }
    if (D_8012BE70.script_offsets != NULL) {
        D_8012BE70.script_offsets = defrag(D_8012BE70.script_offsets);
    }
}

void func_800D86F0(s32 index, f32 dist, f32* pos)
{
    func_800C7A68(handle_getPointer(((s16*)handle_getPointer(D_8012BE70.path_list))[index]), dist, pos);
}

void func_800D8744(void)
{
    f32 dt;

    D_8012BE70.prev_time = D_8012BE70.time;
    if (D_8012BE70.unk1A8) {
        dt = _glintrosyncDll_entrypoint_5();
    } else {
        dt = time_getDelta();
    }
    D_8012BE70.time += dt * 60.0f;
}

void func_800D87B0(void)
{
    _glsplineDll_entrypoint_2(&D_8012BE70);
}

void func_800D87D4(Actor* actor, s32 slot)
{
    D_8012BE70.actors[slot] = actor->unk0;
}

Unk80132ED0* func_800D87EC(s32 slot)
{
    return D_8012BE70.actors[slot];
}

void func_800D8800(void) {
}

void func_800D8808(s32 arg0)
{
    if (arg0) {
        D_8012BE70.slots[arg0 - 1].in_use = 0;
    }
}
