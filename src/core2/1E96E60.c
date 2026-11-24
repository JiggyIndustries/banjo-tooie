#include "core2/1E96E60.h"

s32 func_800BE09C(Cube** cubes, s32 position[3]);

extern CubeDll D_80128410;
extern Cube* D_80128458[];
extern Cube* D_801284C8[];
extern Cube* D_80128538[];

void func_800BD570()
{
    _gccubeDll_entrypoint_1(&D_80128410);
}

void func_800BD594(GraphicsBuffers* gfx)
{
    if (func_800EA068(0x200)) {
        func_8010A874((s32)gfx);
    } else {
        func_800D3104((s32)gfx, &D_80128410);
    }
}

void func_800BD5DC()
{
    _gccubeDll_entrypoint_2(&D_80128410);
}

void func_800BD600(void)
{
    D_80128410.cubes = defrag(D_80128410.cubes);
    D_80128410.unk44 = defrag(D_80128410.unk44);
    func_800E9DF8();
    func_800D2EE4();
}

void func_800BD64C(s32 indices[3], f32 position[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (position[i] >= 0.0f) {
            indices[i] = position[i] * D_80128410.unk40;
        } else {
            indices[i] = position[i] * D_80128410.unk40 + -1.0f;
        }
        if (indices[i] < D_80128410.min[i]) {
            indices[i] = D_80128410.min[i];
        }
        if (D_80128410.max[i] < indices[i]) {
            indices[i] = D_80128410.max[i];
        }
    }
}

void func_800BD708(s32 min[3], s32 max[3], f32 arg2[3], f32 arg3[3], f32 margin)
{
    s32 i;
    f32 bound;
    f32 edge;

    for (i = 0; i < 3; i++) {
        bound = (arg2[i] <= arg3[i]) ? arg2[i] : arg3[i];
        edge = bound - margin;
        if (0.0f <= edge) {
            min[i] = edge * D_80128410.unk40;
        } else {
            min[i] = edge * D_80128410.unk40 + -1.0f;
        }
        if (min[i] < D_80128410.min[i]) {
            min[i] = D_80128410.min[i];
        }
        bound = (arg3[i] <= arg2[i]) ? arg2[i] : arg3[i];
        edge = bound + margin;
        if (edge >= 0.0f) {
            max[i] = edge * D_80128410.unk40;
        } else {
            max[i] = edge * D_80128410.unk40 + -1.0f;
        }
        if (D_80128410.max[i] < max[i]) {
            max[i] = D_80128410.max[i];
        }
    }
}

void func_800BD860(Cube* cube, s32 indices[3])
{
    s32 index;
    s32 rem;
    s32 i;

    index = cube - D_80128410.cubes;
    indices[2] = index / D_80128410.stride[1];
    rem = index - indices[2] * D_80128410.stride[1];
    indices[1] = rem / D_80128410.stride[0];
    indices[0] = rem - indices[1] * D_80128410.stride[0];
    for (i = 0; i < 3; i++) {
        indices[i] += D_80128410.min[i];
    }
}

s32 func_800BD948(s16* cube)
{
    return (cube == &D_80128410.unk34.unk0) ? -1 : (Cube*)cube - D_80128410.cubes;
}

s32 func_800BD97C(s32* arg0)
{
	s32 sp3C[3];
	s32 sp30[3];
	s32 i;
	for (i = 0; i < 3; i++) 
	{
		if (arg0[i] >= 0)
		{
			sp3C[i] = (s32)(arg0[i] * D_80128410.unk40);
		}
		else
		{
			sp3C[i] = (s32)((arg0[i] * D_80128410.unk40) + -1.0f);
		}
	}
	if ((sp3C[0] < D_80128410.min[0]) || (sp3C[1] < D_80128410.min[1]) || (sp3C[2] < D_80128410.min[2]) || (D_80128410.max[0] < sp3C[0]) || (D_80128410.max[1] < sp3C[1]) || (D_80128410.max[2] < sp3C[2]))
	{
		return -1;
	}
	ml_getdiff_vec3i(sp30, sp3C, D_80128410.min);
	return sp30[0] + (sp30[1] * D_80128410.stride[0]) + (sp30[2] * D_80128410.stride[1]);
}

void* func_800BDAD4(s32 position[3])
{
    if ((position[0] < D_80128410.min[0]) || (position[1] < D_80128410.min[1]) || (position[2] < D_80128410.min[2])
        || (D_80128410.max[0] < position[0]) || (D_80128410.max[1] < position[1]) || (D_80128410.max[2] < position[2])) {
        return &D_80128410.unk34;
    }
    return D_80128410.cubes
        + (position[0] - D_80128410.min[0])
        + (position[1] - D_80128410.min[1]) * D_80128410.stride[0]
        + (position[2] - D_80128410.min[2]) * D_80128410.stride[1];
}

s16* func_800BDB9C(s32 index)
{
    return (index < 0) ? (s16*)&D_80128410.unk34 : (s16*)(D_80128410.cubes + index);
}

s16* func_800BDBC4(s32* arg0)
{
    return (s16*)func_800BDB9C(func_800BD97C(arg0));
}

s16* func_800BDBEC(f32 position[3])
{
    s32 pos[3];

    pos[0] = position[0];
    pos[1] = position[1];
    pos[2] = position[2];
    return func_800BDBC4(pos);
}

void* func_800BDC44(void)
{
    return &D_80128410.unk34;
}

s32 func_800BDC50()
{
    return D_80128410.cubeCnt;
}

s32 func_800BDC5C(void)
{
    return D_80128410.unk3C;
}

void func_800BDC68(void* file)
{
    _gccubeDll_entrypoint_3(&D_80128410, file);
}

void func_800BDC90(void* file)
{
    _gccubeDll_entrypoint_4(&D_80128410, file);
}

void func_800BDCB8()
{
    _gccubeDll_entrypoint_0(&D_80128410);
}

void func_800BDCDC()
{
    _gccubeDll_entrypoint_5(&D_80128410);
}

void func_800BDD00()
{
    _gccubeDll_entrypoint_6(&D_80128410);
}

s16** func_800BDD24(s32 position[3])
{
    s32 pad; // Matching: unused, keeps the stack layout.
    s32 count;
    s32 base;
    s32 center[3];
    s32 idx[3];
    s32 index;

    for (count = 0; count < 3; count++) {
        center[count] = ((position[count] >= 0) ? position[count] * D_80128410.unk40 : position[count] * D_80128410.unk40) - D_80128410.min[count];
    }
    count = 0;
    if ((center[0] > 0) && (center[0] < D_80128410.size[0] - 1)
        && (center[1] > 0) && (center[1] < D_80128410.size[1] - 1)
        && (center[2] > 0) && (center[2] < D_80128410.size[2] - 1)) {
        base = (center[0] - 1) + (center[1] - 1) * D_80128410.stride[0] + (center[2] - 1) * D_80128410.stride[1];
        index = base;
        for (idx[0] = 0; idx[0] < 3; idx[0]++, base += D_80128410.stride[1], index = base) {
            for (idx[1] = 0; idx[1] < 3; idx[1]++) {
                for (idx[2] = 0; idx[2] < 3; idx[2]++) {
                    if (func_800E9DC4((s16*)&D_80128410.cubes[index])) {
                        D_80128458[count++] = &D_80128410.cubes[index];
                    }
                    index++;
                }
                index += D_80128410.stride[0] - 3;
            }
        }
    } else {
        for (idx[0] = center[0] - 1; idx[0] < center[0] + 2; idx[0]++) {
            if ((idx[0] >= 0) && (idx[0] < D_80128410.size[0])) {
                for (idx[1] = center[1] - 1; idx[1] < center[1] + 2; idx[1]++) {
                    if ((idx[1] >= 0) && (idx[1] < D_80128410.size[1])) {
                        for (idx[2] = center[2] - 1; idx[2] < center[2] + 2; idx[2]++) {
                            if ((idx[2] >= 0) && (idx[2] < D_80128410.size[2])) {
                                index = idx[0] + idx[1] * D_80128410.stride[0] + idx[2] * D_80128410.stride[1];
                                if (func_800E9DC4((s16*)&D_80128410.cubes[index])) {
                                    D_80128458[count++] = &D_80128410.cubes[index];
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    D_80128458[count] = NULL;
    return (s16**)D_80128458;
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
        center[count] = ((position[count] >= 0) ? position[count] * D_80128410.unk40 : position[count] * D_80128410.unk40) - D_80128410.min[count];
    }
    count = 0;
    if ((center[0] > 0) && (center[0] < D_80128410.size[0] - 1)
        && (center[1] > 0) && (center[1] < D_80128410.size[1] - 1)
        && (center[2] > 0) && (center[2] < D_80128410.size[2] - 1)) {
        base = (center[0] - 1) + (center[1] - 1) * D_80128410.stride[0] + (center[2] - 1) * D_80128410.stride[1];
        index = base;
        for (idx[0] = 0; idx[0] < 3; idx[0]++, base += D_80128410.stride[1], index = base) {
            for (idx[1] = 0; idx[1] < 3; idx[1]++) {
                for (idx[2] = 0; idx[2] < 3; idx[2]++) {
                    if (func_800E9DCC(&D_80128410.cubes[index])) {
                        cubes[count++] = &D_80128410.cubes[index];
                    }
                    index++;
                }
                index += D_80128410.stride[0] - 3;
            }
        }
    } else {
        for (idx[0] = center[0] - 1; idx[0] < center[0] + 2; idx[0]++) {
            if ((idx[0] >= 0) && (idx[0] < D_80128410.size[0])) {
                for (idx[1] = center[1] - 1; idx[1] < center[1] + 2; idx[1]++) {
                    if ((idx[1] >= 0) && (idx[1] < D_80128410.size[1])) {
                        for (idx[2] = center[2] - 1; idx[2] < center[2] + 2; idx[2]++) {
                            if ((idx[2] >= 0) && (idx[2] < D_80128410.size[2])) {
                                index = idx[0] + idx[1] * D_80128410.stride[0] + idx[2] * D_80128410.stride[1];
                                if (func_800E9DCC(&D_80128410.cubes[index])) {
                                    cubes[count++] = &D_80128410.cubes[index];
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

s16** func_800BE3F8(f32* position)
{
    s32 pos[3];
    s32 count;

    ml_vec3f_to_vec3i(pos, position);
    count = func_800BE09C(D_801284C8, pos);
    D_801284C8[count] = NULL;
    return (s16**)D_801284C8;
}

void** func_800BE444(f32 position[3])
{
    s32 pos[3];
    s32 count;

    ml_vec3f_to_vec3i(pos, position);
    count = func_800BE09C(D_80128538, pos);
    if (func_800E9DCC(&D_80128410.unk34)) {
        D_80128538[count++] = &D_80128410.unk34;
    }
    D_80128538[count] = NULL;
    return (void**)D_80128538;
}

void func_800BE4C4(void)
{
    Cube* cube;
    Cube* end;

    cube = D_80128410.cubes;
    end = D_80128410.cubes + D_80128410.cubeCnt;
    for (; cube < end; cube++) {
        func_800E9CF4((s16*)cube);
    }
    func_800E9CF4((s16*)&D_80128410.unk34);
}

void func_800BE52C(void* start, void* end)
{
    *(Cube**)start = D_80128410.cubes;
    *(Cube**)end = D_80128410.cubes + D_80128410.cubeCnt;
}

void func_800BE554(s32 min[3], s32 max[3])
{
    ml_vec3i_copy(min, D_80128410.min);
    ml_vec3i_copy(max, D_80128410.max);
}

void func_800BE58C(s32 size[3], s32 stride[3])
{
    ml_vec3i_copy(size, D_80128410.size);
    ml_vec3i_copy(stride, &D_80128410.stride[0]);
}

u8* func_800BE5C4(s16* cube)
{
    if (cube == &D_80128410.unk34.unk0) {
        return &D_80128410.unk3E;
    }
    return D_80128410.unk44 + ((Cube*)cube - D_80128410.cubes);
}
