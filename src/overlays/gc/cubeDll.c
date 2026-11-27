#include "gc/cubeDll.h"
#include "gs/propprop.h"

void func_80800868_gccubeDll(CubeDll* arg0, File* file);

void gccubeDll_entrypoint_0(CubeDll* arg0) {
    s32 i;
    Prop* props[500];
    Cube* cube;
    s32 count;

    for (i = 0; i < 500; i++) {
        props[i] = NULL;
    }
    count = 0;
    for (cube = arg0->cubes; cube < arg0->cubeCnt + arg0->cubes; cube++) {
        _gspropsDll_entrypoint_0(cube, props, &count);
    }
    _gspropsDll_entrypoint_1(props, count);
}

void func_808000B8_gccubeDll(File* file, s32 arg1) {
    u8 count;
    s32 i;
    Prop* props;
    PropPropRecord* nodes;

    if (_gsmaker_entrypoint_17(file, 0xA, &count)) {
        props = heap_alloc(count * sizeof(Prop));
        _gsmaker_entrypoint_18(file, 0xB, props, count * sizeof(Prop));
        for (i = 0; i < count && !arg1; i++) {
            _gspropsDll_entrypoint_3(&props[i]);
        }
        heap_free(props);
    }
    if (_gsmaker_entrypoint_17(file, 8, &count)) {
        nodes = heap_alloc(count * sizeof(PropPropRecord));
        _gsmaker_entrypoint_18(file, 9, nodes, count * sizeof(PropPropRecord));
        for (i = 0; i < count && !arg1; i++) {
            _gspropsDll_entrypoint_4(&nodes[i]);
        }
        heap_free(nodes);
    }
}

void func_80800230_gccubeDll(File* file, s32 arg1) {
    s32 count;
    s32 i;
    Prop* props;
    PropPropRecord* nodes;

    if (_gsmaker_entrypoint_21(file, 0xA, &count)) {
        props = heap_alloc(count * sizeof(Prop));
        _gsmaker_entrypoint_8(file, (u8 *) props, count * sizeof(Prop));
        for (i = 0; i < count && !arg1; i++) {
            _gspropsDll_entrypoint_3(&props[i]);
        }
        heap_free(props);
    }
    if (_gsmaker_entrypoint_21(file, 8, &count)) {
        nodes = heap_alloc(count * sizeof(PropPropRecord));
        _gsmaker_entrypoint_8(file, (u8 *) nodes, count * sizeof(PropPropRecord));
        for (i = 0; i < count && !arg1; i++) {
            _gspropsDll_entrypoint_4(&nodes[i]);
        }
        heap_free(nodes);
    }
}

void func_808003A0_gccubeDll(File* file, s32 arg1) {
    s32 position[3];

    while (!_gsmaker_entrypoint_16(file, 1)) {
        if (_gsmaker_entrypoint_22(file, 0, position, 3)) {
            _gsmaker_entrypoint_12(file, position, 3);
        } else if (!_gsmaker_entrypoint_22(file, 2, position, 3) && _gsmaker_entrypoint_16(file, 3)) {
            func_808000B8_gccubeDll(file, arg1);
        }
    }
}

// Size the grid from the map bounds and allocate it
void gccubeDll_entrypoint_1(CubeDll* arg0) {
    s32 position[3];
    s32 diff[3];
    s32 i;
    Cube* cube;

    arg0->unk3C = _gcmapDll_entrypoint_5();
    arg0->unk40 = 1.0f / (f32) arg0->unk3C;
    mapModel_getCubeBounds(arg0->min, arg0->max, arg0->unk3C);
    for (i = 0; i < 3; i++) {
        arg0->size[i] = arg0->max[i] - arg0->min[i] + 1;
    }
    arg0->stride[0] = arg0->size[0];
    arg0->stride[1] = arg0->stride[0] * arg0->size[1];
    arg0->cubeCnt = arg0->stride[1] * arg0->size[2];
    arg0->cubes = heap_alloc(arg0->cubeCnt * sizeof(Cube));
    arg0->unk44 = heap_alloc(arg0->cubeCnt);
    for (position[0] = arg0->min[0]; position[0] <= arg0->max[0]; position[0]++) {
        for (position[1] = arg0->min[1]; position[1] <= arg0->max[1]; position[1]++) {
            for (position[2] = arg0->min[2]; position[2] <= arg0->max[2]; position[2]++) {
                ml_getdiff_vec3i(diff, position, arg0->min);
                func_800E9E4C(arg0->cubes + diff[0] + diff[1] * arg0->stride[0] + diff[2] * arg0->stride[1], position);
            }
        }
    }
    func_800E9E4C(&arg0->unk34, NULL);
    func_800CD230(map_getCurrent() == MAP_D7_GGM_TRAIN_STATION ? 1000.0f : 200.0f);
    func_800C6A08(func_800CD23C, func_800CD3A8, func_800CD544);
    func_800CE2DC();
    func_800E9708();
}

void gccubeDll_entrypoint_2(CubeDll* arg0) {
    Cube* cube;

    for (cube = arg0->cubes; cube < arg0->cubeCnt + arg0->cubes; cube++) {
        func_800E9C44(cube);
    }
    func_800E9C44(&arg0->unk34);
    heap_free(arg0->cubes);
    arg0->cubes = NULL;
    heap_free(arg0->unk44);
    arg0->unk44 = NULL;
}

void gccubeDll_entrypoint_3(CubeDll* arg0, File* file) {
    s32 position[3];
    s32 min[3];
    s32 max[3];

    _gsmaker_entrypoint_22(file, 1, min, 3);
    _gsmaker_entrypoint_12(file, max, 3);
    for (position[0] = min[0]; position[0] <= max[0]; position[0]++) {
        for (position[1] = min[1]; position[1] <= max[1]; position[1]++) {
            for (position[2] = min[2]; position[2] <= max[2]; position[2]++) {
                func_808003A0_gccubeDll(file, 0);
            }
        }
    }
    _gsmaker_entrypoint_16(file, 0);
    func_80800868_gccubeDll(arg0, file);
}

void gccubeDll_entrypoint_4(CubeDll* arg0, File* file) {
    func_80800230_gccubeDll(file, 0);
    _gsmaker_entrypoint_16(file, 1);
    func_80800868_gccubeDll(arg0, file);
}

void func_80800868_gccubeDll(CubeDll* arg0, File* file) {
    func_800CE308();
}

void gccubeDll_entrypoint_5(CubeDll* arg0) {
    s32 i;

    for (i = 0; i < arg0->cubeCnt; i++) {
        _gccollectDll_entrypoint_8(&arg0->cubes[i]);
    }
}

void gccubeDll_entrypoint_6(CubeDll* arg0) {
    s32 i;

    for (i = 0; i < arg0->cubeCnt; i++) {
        _gspropsDll_entrypoint_2(&arg0->cubes[i], 0);
    }
    func_800CBA20();
    for (i = 0; i < arg0->cubeCnt; i++) {
        _gspropsDll_entrypoint_2(&arg0->cubes[i], 1);
    }
    func_800CB9FC();
    func_800CBA44();
}

u32 gccubeDll_entrypoint_7(void) {
    u32 max;
    Cube* cube;
    Cube* end;
    Prop* prop;
    Prop* propEnd;

    max = 0;
    func_800BE52C(&cube, &end);
    for (; cube < end; cube++) {
        prop = func_800E9D68(cube);
        propEnd = func_800E9D90(cube);
        for (; prop < propEnd; prop++) {
            if (max < prop->unk10_5) {
                max = prop->unk10_5;
            }
        }
    }
    return max;
}
