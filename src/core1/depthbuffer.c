#include "core1/depthbuffer.h"

// D_8007BCC0
void* sDepthBufferHeapBlock; /* z-buffer allocation */
// D_8007BCC4
u16 *sDepthBuffer;
u8 D_8007BCC8[0x8];

void func_8001A010(void) {
}

// func_8001A018
u16* __depthbuffer_alloc(s32 size) {
    u16* zbuf;

    zbuf = sDepthBufferHeapBlock = heap_alloc(size + 0x40);
    while ((intptr_t) zbuf % 64) {
        zbuf++;
    }
    return zbuf;
}

// func_8001A080
void depthbuffer_init(void) {
    sDepthBuffer = __depthbuffer_alloc(304 * 228 * 2);
}

// func_8001A0A8
void* depthbuffer_getDataPtr(void)
{
    return sDepthBuffer;
}

// func_8001A0B4
s32 depthbuffer_getSizeBytes(void) {
    return 304 * 228 * 2;
}

// func_8001A0C0
u16 depthbuffer_getValue(s32 x, s32 y) {
    return sDepthBuffer[y * 304 + x];
}
