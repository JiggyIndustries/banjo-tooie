#include "gl/rtc.h"

void func_80800170_glrtc(u8** src, u16* dst, s32 width);
void func_808002C8_glrtc(u16* pal, u16 mask);

void func_808005B0_glrtc(u32 *out, u8 channel, s32 stride, u8 *plane, u32 indices);

void func_80800474_glrtc(u8 **src, u32 *out, u32 stride);
void func_8080031C_glrtc(u8 **src, u32 *out, s32 stride);

void glrtc_entrypoint_0(u8* arg0, void* dst)
{
    u8* header = arg0;
    u8* src = arg0 + 3;
    s32 width = header[1] * 4;
    s32 y;
    s32 x;
    u16* out16;
    u32* out32;
    s32 pad[2];

    for (y = 0; y < header[2]; y++) {
        for (x = 0; x < header[1]; x++) {
            switch (header[0]) {
            case 0:
                out16 = (u16*)dst + y * 4 * width + x * 4;
                func_80800170_glrtc(&src, out16, width);
                break;
            case 1:
                out32 = (u32*)dst + y * 4 * width + x * 4;
                func_8080031C_glrtc(&src, out32, width);
                break;
            case 2:
                out32 = (u32*)dst + y * 4 * width + x * 4;
                func_80800474_glrtc(&src, out32, width);
                break;
            }
        }
    }
}

void func_80800170_glrtc(u8** src, u16* dst, s32 width)
{
    u16 colors[2];
    u32 bits;
    u16 pal[4];
    u8* p;
    s32 i;
    s32 j;

    p = *src;
    bcopy(p, colors, 4);
    p += 4;
    pal[0] = colors[0];
    pal[1] = 1;
    pal[2] = 1;
    pal[3] = colors[1];
    func_808002C8_glrtc(pal, 0xF800);
    func_808002C8_glrtc(pal, 0x7C0);
    func_808002C8_glrtc(pal, 0x3E);
    bcopy(p, &bits, 4);
    p += 4;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            dst[j] = pal[bits & 3];
            bits >>= 2;
        }
        dst += width;
    }
    *src = p;
}

void func_808002C8_glrtc(u16* pal, u16 mask)
{
    u16 c0 = pal[0] & mask;
    u16 c3 = pal[3] & mask;
    u16 d = ((c3 - c0) / 3) & mask;

    pal[1] |= c0 + d;
    pal[2] |= c3 - d;
}

// Format 1 tile: two RGBA5551 endpoints, one index plane per colour channel (alpha 255).
void func_8080031C_glrtc(u8 **src, u32 *out, s32 stride)
{
    u16 endpoints[2];
    u8 channels[4][4];
    u8 *cursor = *src;
    u32 indices;
    s32 chan;
    u8 *plane;

    bcopy(cursor, endpoints, 4);
    cursor += 4;
    channels[0][0] = (endpoints[0] & 0xF800) >> 8;
    channels[1][0] = (endpoints[0] & 0x7C0) >> 3;
    channels[2][0] = (endpoints[0] & 0x3E) << 2;
    channels[3][0] = 255;
    channels[0][3] = (endpoints[1] & 0xF800) >> 8;
    channels[1][3] = (endpoints[1] & 0x7C0) >> 3;
    channels[2][3] = (endpoints[1] & 0x3E) << 2;
    channels[3][3] = 255;
    for (chan = 0, plane = &channels[0][0]; chan != 3; chan++, plane += 4) {
        if (plane[0] == plane[3])
            indices = 0;
        else {
            bcopy(cursor, &indices, 4);
            cursor += 4;
        }
        func_808005B0_glrtc(out, (u8) chan, stride, plane, indices);
    }
    // Matching: dead store and extra call after the loop are needed for the match.
    indices = 0;
    func_808005B0_glrtc(out, (u8) chan, stride, &channels[0][0], 0);
    *src = cursor;
}

// Format 2 tile: two 4x5-bit endpoints, one index plane per channel including alpha.
void func_80800474_glrtc(u8 **src, u32 *out, u32 stride)
{
    union {
        u64 all;
        u32 words[2];
        u8 bytes[8];
    } endpoints;
    u32 indices;
    u8 plane[4];
    s32 chan;
    u8 *cursor;
    u8 lo = 0;
    u8 hi = 0;

    cursor = *src;
    endpoints.bytes[3] = cursor[0];
    endpoints.bytes[2] = cursor[1];
    endpoints.bytes[1] = cursor[2] & 0xF;
    cursor += 5;
    endpoints.bytes[7] = cursor[-3];
    endpoints.bytes[6] = cursor[-2];
    endpoints.bytes[5] = cursor[-1];
    // Matching: empty block steers IDO's register allocation.
    if (endpoints.words[0]) {
    }
    endpoints.words[1] >>= 4;
    for (chan = 0; chan < 4; chan++) {
        lo = (endpoints.words[0] << 3) & 0xFF;
        endpoints.words[0] >>= 5;
        hi = (endpoints.words[1] << 3) & 0xFF;
        endpoints.words[1] >>= 5;
        plane[3] = hi;
        plane[0] = lo;
        if (hi == lo) {
            indices = 0;
        } else {
            bcopy(cursor, &indices, 4);
            cursor += 4;
        }
        func_808005B0_glrtc(out, (u8) chan, stride, plane, indices);
    }
    // Matching: empty block after the loop, needed for the match.
    if (chan) {
    }
    *src = cursor;
}

// Write one channel of a 4x4 tile: indices select plane[0..3]; plane[1], plane[2] are
// interpolated first unless indices is 0.
void func_808005B0_glrtc(u32 *out, u8 channel, s32 stride, u8 *plane, u32 indices)
{
    s32 i;
    s32 j;
    // char rather than s32: only used in u8 stores, so the value is the same modulo 256.
    char step;

    if (indices != 0) {
        step = (plane[3] - plane[0]) / 3;
        plane[1] = plane[0] + step;
        plane[2] = plane[3] - step;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            ((u8 *) (out + j))[channel] = plane[indices & 3];
            indices >>= 2;
        }
        out += stride;
    }
}
