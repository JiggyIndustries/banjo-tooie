#include "core2/frame/jigsawbuffer.h"

// D_8012D5F0
u16* sPictureBuffer;
// D_8012D5F4
u16* sPictureBufferAlloc;

// Allocates the Jiggywiggy challenge's picture: 160x128 RGBA16, aligned to 64.
// func_800E80A0
void pictureBuffer_alloc(void)
{
    if (sPictureBufferAlloc == NULL)
    {
        sPictureBufferAlloc = sPictureBuffer = heap_alloc(0xA040);
        while ((uintptr_t) sPictureBuffer & 0x3F)
        {
            sPictureBuffer++;
        }
    }
}

// func_800E8104
void pictureBuffer_free(void)
{
    if (sPictureBufferAlloc != NULL)
    {
        heap_free(sPictureBufferAlloc);
        sPictureBufferAlloc = NULL;
    }
    colorImage_resetTarget();
}

// func_800E8144
void pictureBuffer_setTarget(void)
{
    if (sPictureBufferAlloc != NULL)
    {
        colorImage_setTarget(sPictureBuffer, 0xA0, 0x80);
    }
}

void func_800E817C(Gfx** gfx)
{
    if (sPictureBufferAlloc != NULL)
    {
        colorImage_resetTarget();
        depthbuffer_clear(gfx);
        gfx_setColorImageToTarget(gfx);
        func_800E7D4C(gfx);
        func_800A8B24(gfx, 0);
    }
}

// func_800E81D0
u16* pictureBuffer_get(void)
{
    return sPictureBuffer;
}
