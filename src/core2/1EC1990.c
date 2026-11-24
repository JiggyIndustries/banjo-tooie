#include "core2/1EC1990.h"

extern u16* D_8012D5F0;
extern u16* D_8012D5F4;

void func_800E80A0(void)
{
    if (D_8012D5F4 == NULL)
    {
        D_8012D5F4 = D_8012D5F0 = heap_alloc(0xA040);
        while ((u32)D_8012D5F0 & 0x3F)
        {
            D_8012D5F0++;
        }
    }
}

void func_800E8104(void)
{
    if (D_8012D5F4 != NULL)
    {
        heap_free(D_8012D5F4);
        D_8012D5F4 = NULL;
    }
    func_800A9800();
}

void func_800E8144(void)
{
    if (D_8012D5F4 != NULL)
    {
        func_800A9828((s32)D_8012D5F0, 0xA0, 0x80);
    }
}

void func_800E817C(Gfx** gfx)
{
    if (D_8012D5F4 != NULL)
    {
        func_800A9800();
        func_800E7C28(gfx);
        func_800E7CF4(gfx);
        func_800E7D4C(gfx);
        func_800A8B24(gfx, 0);
    }
}

u16* func_800E81D0(void)
{
    return D_8012D5F0;
}
