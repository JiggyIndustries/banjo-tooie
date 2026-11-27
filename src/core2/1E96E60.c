#include "core2/1E96E60.h"
#include "gc/cubeDll.h"

s32 func_800BE09C(Cube** cubes, s32 position[3]);

// D_80128410
CubeDll sCubeList;
// Neighbor cube list.
Cube* D_80128458[28];
Cube* D_801284C8[28];
Cube* D_80128538[30];

void func_800BD570(void)
{
    _gccubeDll_entrypoint_1(&sCubeList);
}

void func_800BD594(GraphicsBuffers* gfx)
{
    if (func_800EA068(0x200)) {
        func_8010A874(gfx);
    } else {
        func_800D3104(gfx, &sCubeList);
    }
}

void func_800BD5DC(void)
{
    _gccubeDll_entrypoint_2(&sCubeList);
}

void func_800BD600(void)
{
    sCubeList.cubes = defrag(sCubeList.cubes);
    sCubeList.unk44 = defrag(sCubeList.unk44);
    func_800E9DF8();
    func_800D2EE4();
}

// func_800BD64C
void cube_positionToIndices(s32 indices[3], f32 position[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (position[i] >= 0.0f) {
            indices[i] = position[i] * sCubeList.unk40;
        } else {
            indices[i] = position[i] * sCubeList.unk40 + -1.0f;
        }
        if (indices[i] < sCubeList.min[i]) {
            indices[i] = sCubeList.min[i];
        }
        if (sCubeList.max[i] < indices[i]) {
            indices[i] = sCubeList.max[i];
        }
    }
}

// func_800BD708
void cube_volumeToIndices(s32 min[3], s32 max[3], f32 arg2[3], f32 arg3[3], f32 margin)
{
    s32 i;
    f32 bound;
    f32 edge;

    for (i = 0; i < 3; i++) {
        bound = (arg2[i] <= arg3[i]) ? arg2[i] : arg3[i];
        edge = bound - margin;
        if (0.0f <= edge) {
            min[i] = edge * sCubeList.unk40;
        } else {
            min[i] = edge * sCubeList.unk40 + -1.0f;
        }
        if (min[i] < sCubeList.min[i]) {
            min[i] = sCubeList.min[i];
        }
        bound = (arg3[i] <= arg2[i]) ? arg2[i] : arg3[i];
        edge = bound + margin;
        if (edge >= 0.0f) {
            max[i] = edge * sCubeList.unk40;
        } else {
            max[i] = edge * sCubeList.unk40 + -1.0f;
        }
        if (sCubeList.max[i] < max[i]) {
            max[i] = sCubeList.max[i];
        }
    }
}

void func_800BD860(Cube* cube, s32 indices[3])
{
    s32 index;
    s32 rem;
    s32 i;

    index = cube - sCubeList.cubes;
    indices[2] = index / sCubeList.stride[1];
    rem = index - indices[2] * sCubeList.stride[1];
    indices[1] = rem / sCubeList.stride[0];
    indices[0] = rem - indices[1] * sCubeList.stride[0];
    for (i = 0; i < 3; i++) {
        indices[i] += sCubeList.min[i];
    }
}

s32 func_800BD948(Cube *cube)
{
    return (cube == &sCubeList.unk34) ? -1 : cube - sCubeList.cubes;
}

// Returns the cube index for a world position, -1 outside the grid.
s32 func_800BD97C(s32* arg0)
{
	s32 sp3C[3];
	s32 sp30[3];
	s32 i;
	for (i = 0; i < 3; i++) 
	{
		if (arg0[i] >= 0)
		{
			sp3C[i] = (s32)(arg0[i] * sCubeList.unk40);
		}
		else
		{
			sp3C[i] = (s32)((arg0[i] * sCubeList.unk40) + -1.0f);
		}
	}
	if ((sp3C[0] < sCubeList.min[0]) || (sp3C[1] < sCubeList.min[1]) || (sp3C[2] < sCubeList.min[2]) || (sCubeList.max[0] < sp3C[0]) || (sCubeList.max[1] < sp3C[1]) || (sCubeList.max[2] < sp3C[2]))
	{
		return -1;
	}
	ml_getdiff_vec3i(sp30, sp3C, sCubeList.min);
	return sp30[0] + (sp30[1] * sCubeList.stride[0]) + (sp30[2] * sCubeList.stride[1]);
}

// func_800BDAD4
Cube *cubeList_getCubeAtPosition(s32 position[3])
{
    if ((position[0] < sCubeList.min[0]) || (position[1] < sCubeList.min[1]) || (position[2] < sCubeList.min[2])
        || (sCubeList.max[0] < position[0]) || (sCubeList.max[1] < position[1]) || (sCubeList.max[2] < position[2])) {
        return &sCubeList.unk34;
    }
    return sCubeList.cubes
        + (position[0] - sCubeList.min[0])
        + (position[1] - sCubeList.min[1]) * sCubeList.stride[0]
        + (position[2] - sCubeList.min[2]) * sCubeList.stride[1];
}

// Returns cube index, or the global cube for -1.
Cube *func_800BDB9C(s32 index)
{
    return (index < 0) ? &sCubeList.unk34 : sCubeList.cubes + index;
}

// func_800BDBC4
Cube *cubeList_GetCubeAtPosition_s32(s32* arg0)
{
    return func_800BDB9C(func_800BD97C(arg0));
}

// func_800BDBEC
Cube *cubeList_GetCubeAtPosition_f32(f32 position[3])
{
    s32 pos[3];

    pos[0] = position[0];
    pos[1] = position[1];
    pos[2] = position[2];
    return cubeList_GetCubeAtPosition_s32(pos);
}

// Returns the cube for positions outside the grid.
Cube *func_800BDC44(void)
{
    return &sCubeList.unk34;
}

s32 func_800BDC50(void)
{
    return sCubeList.cubeCnt;
}

s32 func_800BDC5C(void)
{
    return sCubeList.unk3C;
}

void func_800BDC68(File *file)
{
    _gccubeDll_entrypoint_3(&sCubeList, file);
}

void func_800BDC90(File *file)
{
    _gccubeDll_entrypoint_4(&sCubeList, file);
}

void func_800BDCB8(void)
{
    _gccubeDll_entrypoint_0(&sCubeList);
}

void func_800BDCDC(void)
{
    _gccubeDll_entrypoint_5(&sCubeList);
}

void func_800BDD00(void)
{
    _gccubeDll_entrypoint_6(&sCubeList);
}

// Returns the NULL-terminated list of occupied cubes around a position.
Cube **func_800BDD24(s32 position[3])
{
    s32 pad; // Matching: unused, keeps the stack layout.
    s32 count;
    s32 base;
    s32 center[3];
    s32 idx[3];
    s32 index;

    for (count = 0; count < 3; count++) {
        center[count] = ((position[count] >= 0) ? position[count] * sCubeList.unk40 : position[count] * sCubeList.unk40) - sCubeList.min[count];
    }
    count = 0;
    if ((center[0] > 0) && (center[0] < sCubeList.size[0] - 1)
        && (center[1] > 0) && (center[1] < sCubeList.size[1] - 1)
        && (center[2] > 0) && (center[2] < sCubeList.size[2] - 1)) {
        base = (center[0] - 1) + (center[1] - 1) * sCubeList.stride[0] + (center[2] - 1) * sCubeList.stride[1];
        index = base;
        for (idx[0] = 0; idx[0] < 3; idx[0]++, base += sCubeList.stride[1], index = base) {
            for (idx[1] = 0; idx[1] < 3; idx[1]++) {
                for (idx[2] = 0; idx[2] < 3; idx[2]++) {
                    if (func_800E9DC4(&sCubeList.cubes[index])) {
                        D_80128458[count++] = &sCubeList.cubes[index];
                    }
                    index++;
                }
                index += sCubeList.stride[0] - 3;
            }
        }
    } else {
        for (idx[0] = center[0] - 1; idx[0] < center[0] + 2; idx[0]++) {
            if ((idx[0] >= 0) && (idx[0] < sCubeList.size[0])) {
                for (idx[1] = center[1] - 1; idx[1] < center[1] + 2; idx[1]++) {
                    if ((idx[1] >= 0) && (idx[1] < sCubeList.size[1])) {
                        for (idx[2] = center[2] - 1; idx[2] < center[2] + 2; idx[2]++) {
                            if ((idx[2] >= 0) && (idx[2] < sCubeList.size[2])) {
                                index = idx[0] + idx[1] * sCubeList.stride[0] + idx[2] * sCubeList.stride[1];
                                if (func_800E9DC4(&sCubeList.cubes[index])) {
                                    D_80128458[count++] = &sCubeList.cubes[index];
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    D_80128458[count] = NULL;
    return D_80128458;
}

s32 func_800BE09C(Cube** cubes, s32 position[3])
{
    s32 pad; // Matching: unused, keeps the stack layout.
    s32 count;
    s32 base;
    s32 center[3];
    s32 idx[3];
    s32 index;

    for (count = 0; count < 3; count++) {
        center[count] = ((position[count] >= 0) ? position[count] * sCubeList.unk40 : position[count] * sCubeList.unk40) - sCubeList.min[count];
    }
    count = 0;
    if ((center[0] > 0) && (center[0] < sCubeList.size[0] - 1)
        && (center[1] > 0) && (center[1] < sCubeList.size[1] - 1)
        && (center[2] > 0) && (center[2] < sCubeList.size[2] - 1)) {
        base = (center[0] - 1) + (center[1] - 1) * sCubeList.stride[0] + (center[2] - 1) * sCubeList.stride[1];
        index = base;
        for (idx[0] = 0; idx[0] < 3; idx[0]++, base += sCubeList.stride[1], index = base) {
            for (idx[1] = 0; idx[1] < 3; idx[1]++) {
                for (idx[2] = 0; idx[2] < 3; idx[2]++) {
                    if (func_800E9DCC(&sCubeList.cubes[index])) {
                        cubes[count++] = &sCubeList.cubes[index];
                    }
                    index++;
                }
                index += sCubeList.stride[0] - 3;
            }
        }
    } else {
        for (idx[0] = center[0] - 1; idx[0] < center[0] + 2; idx[0]++) {
            if ((idx[0] >= 0) && (idx[0] < sCubeList.size[0])) {
                for (idx[1] = center[1] - 1; idx[1] < center[1] + 2; idx[1]++) {
                    if ((idx[1] >= 0) && (idx[1] < sCubeList.size[1])) {
                        for (idx[2] = center[2] - 1; idx[2] < center[2] + 2; idx[2]++) {
                            if ((idx[2] >= 0) && (idx[2] < sCubeList.size[2])) {
                                index = idx[0] + idx[1] * sCubeList.stride[0] + idx[2] * sCubeList.stride[1];
                                if (func_800E9DCC(&sCubeList.cubes[index])) {
                                    cubes[count++] = &sCubeList.cubes[index];
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return count;
}

Cube **func_800BE3F8(f32* position)
{
    s32 pos[3];
    s32 count;

    ml_vec3f_to_vec3i(pos, position);
    count = func_800BE09C(D_801284C8, pos);
    D_801284C8[count] = NULL;
    return D_801284C8;
}

Cube **func_800BE444(f32 position[3])
{
    s32 pos[3];
    s32 count;

    ml_vec3f_to_vec3i(pos, position);
    count = func_800BE09C(D_80128538, pos);
    if (func_800E9DCC(&sCubeList.unk34)) {
        D_80128538[count++] = &sCubeList.unk34;
    }
    D_80128538[count] = NULL;
    return D_80128538;
}

void func_800BE4C4(void)
{
    Cube* cube;
    Cube* end;

    cube = sCubeList.cubes;
    end = sCubeList.cubes + sCubeList.cubeCnt;
    for (; cube < end; cube++) {
        func_800E9CF4(cube);
    }
    func_800E9CF4(&sCubeList.unk34);
}

void func_800BE52C(Cube **start, Cube **end)
{
    *start = sCubeList.cubes;
    *end = sCubeList.cubes + sCubeList.cubeCnt;
}

// Gets the grid's min and max cube indices.
void func_800BE554(s32 min[3], s32 max[3])
{
    ml_vec3i_copy(min, sCubeList.min);
    ml_vec3i_copy(max, sCubeList.max);
}

void func_800BE58C(s32 size[3], s32 stride[3])
{
    ml_vec3i_copy(size, sCubeList.size);
    ml_vec3i_copy(stride, &sCubeList.stride[0]);
}

u8* func_800BE5C4(Cube *cube)
{
    if (cube == &sCubeList.unk34) {
        return &sCubeList.unk3E;
    }
    return sCubeList.unk44 + (cube - sCubeList.cubes);
}
