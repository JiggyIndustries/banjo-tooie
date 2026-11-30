#include "core2/cubelayer.h"
#include "gc/cubeDll.h"

typedef struct {
    /* 0x00 */ s16* data;
    /* 0x04 */ s32 count;
} Struct_8012B360;

Struct_8012B360 D_8012B360;

// Cube-grid per-layer prop occupancy counts.
// Count the props in each Y layer of the cube grid.
void func_800D2CD0(void)
{
    s32 cell[3];
    s32 dims[3];
    s32 strides[3];
    Cube* base;
    Cube* end;
    Cube* cube;
    s32 count;

    func_800BE58C(dims, strides);
    D_8012B360.count = dims[1];
    D_8012B360.data = heap_alloc(D_8012B360.count * sizeof(s16));
    // Matching: the shifted offsets into data are needed for the match.
    for (count = 0; count < D_8012B360.count; count++)
    {
        *(s16*)((u8*)D_8012B360.data + (count << 1)) = 0;
    }
    func_800BE52C(&base, &end);
    for (cell[1] = 0; cell[1] < dims[1]; cell[1]++)
    {
        for (cell[0] = 0; cell[0] < dims[0]; cell[0]++)
        {
            for (cell[2] = 0; cell[2] < dims[2]; cell[2]++)
            {
                cube = (cell[1] * strides[0]) + (cell[0] + (base + cell[2] * strides[1]));
                if (func_800E9D68(cube))
                {
                    count = func_800E9DC4(cube);
                    *(s16*)((cell[1] << 1) + (u8*)D_8012B360.data) += count;
                }
            }
        }
    }
}

void func_800D2E4C(void)
{
    if (D_8012B360.data != NULL)
    {
        heap_free(D_8012B360.data);
        D_8012B360.data = NULL;
    }
    D_8012B360.count = 0;
}

s32 func_800D2E90(s32 index)
{
    if (index < 0 || index >= D_8012B360.count)
    {
        return FALSE;
    }
    return (D_8012B360.data[index] != 0) ? TRUE : FALSE;
}

void func_800D2EE4(void)
{
    if (D_8012B360.data != NULL)
    {
        D_8012B360.data = defrag(D_8012B360.data);
    }
}
