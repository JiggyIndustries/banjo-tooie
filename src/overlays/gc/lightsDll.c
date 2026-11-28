#include "gc/lightsDll.h"

s32 D_80800560_gclightsDll[3] = {0, 0, 0};
s32 D_8080056C_gclightsDll[3] = {255, 255, 255};
f32 D_80800578_gclightsDll[3] = {0.0f, 1.0f, 0.0f};

void func_80800000_gclightsDll(Vector** arg0)
{
    gclightsDll_entrypoint_1(arg0);
    _gclightsDll_entrypoint_0(arg0);
}

void gclightsDll_entrypoint_0(Vector** arg0)
{
    *arg0 = vector_new(sizeof(unkStruct800C85A0), 1);
    func_800C8C90(D_80800560_gclightsDll);
    gclightsDll_entrypoint_5(D_8080056C_gclightsDll);
    func_800C8F08(D_8080056C_gclightsDll, D_80800578_gclightsDll);
}

void gclightsDll_entrypoint_1(Vector** arg0)
{
    vector_free(*arg0);
}

void gclightsDll_entrypoint_2(Vector** arg0, File* file)
{
    s32* it;
    s32* end;
    Vector* ids;
    f32 position[3];
    f32 range[2];
    s32 color[3];
    u8 state;
    s32 id;
    s32 ambient[3];
    s32 sp6C[3];
    s32 pad;
    s32* slot;
    s32 dirColor[3];
    f32 direction[3];
    s32 sp40[3];

    ids = vector_new(sizeof(s32), 0x10);
    func_80800000_gclightsDll(arg0);
    while (!_gsmaker_entrypoint_16(file, 0)) {
        if (_gsmaker_entrypoint_16(file, 1) && _gsmaker_entrypoint_20(file, 2, position, 3)
            && _gsmaker_entrypoint_20(file, 3, range, 2) && _gsmaker_entrypoint_22(file, 4, color, 3)) {
            id = gclightsDll_entrypoint_4();
            light_setPosition(id, position);
            func_800C8D4C(id, range);
            light_setColors(id, color);
            if (_gsmaker_entrypoint_17(file, 7, &state)) {
                func_800C8F64(id, state);
            }
        } else if (_gsmaker_entrypoint_16(file, 5) && _gsmaker_entrypoint_22(file, 4, ambient, 3)) {
            func_800C8C90(ambient);
        } else if (_gsmaker_entrypoint_16(file, 6) && _gsmaker_entrypoint_22(file, 4, sp6C, 3)) {
            gclightsDll_entrypoint_5(sp6C);
        } else if (_gsmaker_entrypoint_16(file, 8)) {
            id = gclightsDll_entrypoint_4();
            slot = vector_push_back(&ids);
            *slot = id;
        } else if (_gsmaker_entrypoint_16(file, 9) && _gsmaker_entrypoint_20(file, 2, direction, 3)
            && _gsmaker_entrypoint_22(file, 4, dirColor, 3)) {
            func_800C8F08(dirColor, direction);
        } else if (_gsmaker_entrypoint_16(file, 0xA)) {
            _gsmaker_entrypoint_22(file, 4, sp40, 3);
        }
    }
    end = vector_end(ids);
    for (it = vector_begin(ids); it < end; it++) {
        func_800C8B84(*it);
    }
    vector_free(ids);
}

s32 gclightsDll_entrypoint_3(Vector** arg0, f32 arg1[3])
{
    unkStruct800C85A0* begin;
    unkStruct800C85A0* end;
    unkStruct800C85A0* it;
    unkStruct800C85A0* closest;
    f32 dist;
    f32 minDist;
    f32 position[3];

    begin = vector_begin(*arg0);
    end = vector_end(*arg0);
    closest = NULL;
    minDist = -1.0f;
    for (it = begin; it < end; it++) {
        if (it->unk15 && it->unk14 && it->unk17) {
            ml_vec3s_to_vec3f(position, &it->unk0);
            dist = ml_vec3f_distance(arg1, position);
            if (closest == NULL || dist < minDist) {
                closest = it;
                minDist = dist;
            }
        }
    }
    return (closest != NULL) ? closest + 1 - begin : 0;
}

s32 gclightsDll_entrypoint_4(void)
{
    Vector** lights;
    unkStruct800C85A0* begin;
    unkStruct800C85A0* end;
    s32 id;
    unkStruct800C85A0* it;

    lights = func_800C911C();
    begin = vector_begin(*lights);
    end = vector_end(*lights);
    for (it = begin; it < end; it++) {
        if (it->unk14 == 0) {
            it->unk15 = 0;
        }
    }
    id = light_createNew();
    it = vector_at(*lights, id - 1);
    it->unk14 = 1;
    it->unk15 = 0xD;
    return id;
}

void gclightsDll_entrypoint_5(s32* arg0)
{
    ml_vec3i_copy((s32*)((u8*)func_800C911C() + offsetof(UnkD_8012AB00, unk10)), arg0);
}
