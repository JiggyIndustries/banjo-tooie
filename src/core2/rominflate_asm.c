// A C version of the hand-written asm segment core2/rominflate_asm.s and its data:
// inflating an asset straight from ROM through two 0x800-byte DMA buffers at
// D_80124A8C, with the Huffman tables built by func_80116914 (core2/romhuft.c).
// The asm keeps the decoder's state in s2-s7 and fp across its internal calls; here it
// is an Inflate struct. Tables are read through HuftEntry's fields, so the C struct's
// layout (16 bytes here, 8 on the N64) is what func_80116914 builds.
// Unlike gzip's inflate.c it checks nothing: no stored-length complement, no limits
// on the code counts, no invalid-code entries.

#include "common.h"
#include "core2/romhuft.h"
#include "core2/rominflate_asm.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

// Defined in core1/audio_manager.c and core2/romhuft.c, which have no header entries for them.
void func_80013224(s32 rom_addr, void* dst, s32 size);
void func_800132BC(void);
void func_80013324(s32 rom_addr, void* dst, s32 size);
void func_8001334C(void);
void func_80116914(u32* b, u32 n, u32 s, u16* d, u8* e, HuftEntry** t, s32* m);
extern s32* D_80124A8C;
extern u32 D_80137388;

// .rodata: gzip's tables. Not const, since func_80116914 takes plain pointers.
u8 D_80126640[20] = { // border, then a byte of padding
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15, 0,
};
u16 D_80126654[31] = { // cplens
    3,  4,  5,  6,  7,  8,  9,  10, 11,  13,  15,  17,  19,  23, 27, 31,
    35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258, 0,  0,
};
u8 D_80126692[32] = { // cplext, then a byte of padding
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0, 99, 99, 0,
};
u16 D_801266B2[30] = { // cpdist
    1,   2,   3,   4,   5,   7,    9,    13,   17,   25,   33,   49,   65,    97,    129,
    193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577,
};
u8 D_801266EE[30] = { // cpdext
    0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13,
};
u16 D_8012670C[18] = { // mask_bits, then a halfword of padding
    0x0000, 0x0001, 0x0003, 0x0007, 0x000F, 0x001F, 0x003F, 0x007F, 0x00FF,
    0x01FF, 0x03FF, 0x07FF, 0x0FFF, 0x1FFF, 0x3FFF, 0x7FFF, 0xFFFF, 0x0000,
};

typedef struct {
    u8* in;        // fp: the next input byte
    u32 in_count;  // s4: bytes taken from the pair of buffers, 0 to 0x1000
    u32 rom;       // s3: where the next DMA reads from
    s32 remaining; // s2: bytes still to DMA
    u32 bits;      // s6: bit buffer
    u32 bit_count; // s5
    u8* out;       // s7
} Inflate;

static void fetch(Inflate* s, u8* dst) {
    s32 size = (s->remaining < 0x800) ? s->remaining : 0x800;
    u32 rom = s->rom;

    s->rom += size;
    s->remaining -= size;
    func_80013224((s32) rom, dst, size);
}

// Shifts by table values keep only the low 5 bits (srlv).

// NEEDBITS(n): a byte at a time. On reaching the second buffer it waits for that one's
// DMA and starts the next into the first, and the other way round on wrapping.
static void func_80116F30(Inflate* s, u32 n) {
    do {
        if (s->in_count == 0x800) {
            func_800132BC();
            if (s->remaining != 0) {
                fetch(s, (u8*) D_80124A8C);
            }
        } else if (s->in_count == 0x1000) {
            s->in = (u8*) D_80124A8C;
            s->in_count = 0;
            func_800132BC();
            if (s->remaining != 0) {
                fetch(s, (u8*) D_80124A8C + 0x800);
            }
        }
        s->bits |= (u32) *s->in << (s->bit_count & 0x1F);
        s->in_count++;
        s->in++;
        s->bit_count += 8;
    } while ((s32) s->bit_count < (s32) n);
}

static u32 take(Inflate* s, u32 n) {
    u32 v;

    if (s->bit_count < n) {
        func_80116F30(s, n);
    }
    v = s->bits & D_8012670C[n];
    s->bits >>= n;
    s->bit_count -= n;
    return v;
}

// inflate_codes. Each code is looked up through as many sub-tables as it takes
// (e > 16), then e is 16 for a literal, 15 for the end of the block, otherwise the
// extra bits of a length (and then of a distance). The copy is byte by byte forwards,
// so it may overlap what it writes.
static void func_80117A08(Inflate* s, HuftEntry* tl, HuftEntry* td, s32 bl, s32 bd) {
    u32 ml = D_8012670C[bl];
    u32 md = D_8012670C[bd];

    for (;;) {
        HuftEntry* h;
        u32 e;
        u32 n;
        u32 r;
        u8* src;

        if (s->bit_count < (u32) bl) {
            func_80116F30(s, bl);
        }
        h = tl + (s->bits & ml);
        e = h->e;
        while (e >= 17) {
            s32 b = (s8) h->b; // lb here, lbu everywhere else

            e -= 16;
            s->bit_count -= b;
            s->bits >>= b & 0x1F;
            if (s->bit_count < e) {
                func_80116F30(s, e);
            }
            h = h->v.t + (s->bits & D_8012670C[e]);
            e = h->e;
        }
        s->bits >>= h->b & 0x1F;
        s->bit_count -= h->b;
        if (e == 16) {
            *s->out++ = (u8) h->v.n;
            continue;
        }
        if (e == 15) {
            return;
        }

        if (s->bit_count < e) {
            func_80116F30(s, e);
        }
        n = h->v.n + (D_8012670C[e] & s->bits);
        s->bit_count -= e;
        s->bits >>= e & 0x1F;

        if (s->bit_count < (u32) bd) {
            func_80116F30(s, bd);
        }
        h = td + (md & s->bits);
        e = h->e;
        while (e >= 17) {
            u32 b = h->b;

            e -= 16;
            s->bit_count -= b;
            s->bits >>= b & 0x1F;
            if (s->bit_count < e) {
                func_80116F30(s, e);
            }
            h = h->v.t + (D_8012670C[e] & s->bits);
            e = h->e;
        }
        s->bit_count -= h->b;
        s->bits >>= h->b & 0x1F;
        if (s->bit_count < e) {
            func_80116F30(s, e);
        }
        src = s->out - h->v.n - (D_8012670C[e] & s->bits);
        s->bit_count -= e;
        s->bits >>= e & 0x1F;

        // The asm copies n & 3 bytes, then the rest four at a time (a do-while).
        r = n & 3;
        if (r != 0) {
            n -= r;
            do {
                *s->out++ = *src++;
            } while (--r != 0);
            if (n == 0) {
                continue;
            }
        }
        do {
            s->out[0] = src[0];
            s->out[1] = src[1];
            s->out[2] = src[2];
            s->out[3] = src[3];
            s->out += 4;
            src += 4;
            n -= 4;
        } while (n != 0);
    }
}

// Stored block: to a byte boundary, then LEN; NLEN is skipped unchecked. The copy is a
// do-while, so LEN 0 runs on.
static void func_8011797C(Inflate* s) {
    u32 len;

    take(s, s->bit_count & 7);
    len = take(s, 16);
    take(s, 16);
    do {
        *s->out++ = (u8) take(s, 8);
    } while (--len != 0);
}

// Fixed block. The asm stores the lookup bits it means to pass (7 and 5) in
// stack slots it doesn't pass, and hands func_80116914 two uninitialized slots instead.
// func_80116914 clamps them to the shortest and longest code lengths (7-9 and 5), and
// every width in that range decodes the same; here they are 7 and 5.
static void func_80117824(Inflate* s) {
    u32 ll[288];
    HuftEntry* tl;
    HuftEntry* td;
    s32 bl = 7;
    s32 bd = 5;
    s32 i;

    for (i = 0; i < 144; i++) {
        ll[i] = 8;
    }
    for (; i < 256; i++) {
        ll[i] = 9;
    }
    for (; i < 280; i++) {
        ll[i] = 7;
    }
    for (; i < 288; i++) {
        ll[i] = 8;
    }
    func_80116914(ll, 288, 257, D_80126654, D_80126692, &tl, &bl);
    for (i = 0; i < 30; i++) {
        ll[i] = 5;
    }
    func_80116914(ll, 30, 0, D_801266B2, D_801266EE, &td, &bd);
    func_80117A08(s, tl, td, bl, bd);
}

// Dynamic block. A repeat code is not checked against the count left: one that runs past
// it leaves the count wrapped and the loop going.
static void func_801174F4(Inflate* s) {
    u32 ll[320];
    HuftEntry* tl;
    HuftEntry* td;
    s32 bl;
    s32 bd;
    u32 nl;
    u32 nd;
    u32 nb;
    u32 n;
    u32 last;
    u32 mask;
    u32* p;
    u32 j;

    nl = take(s, 5) + 0x101;
    nd = take(s, 5) + 1;
    nb = take(s, 4) + 4;
    for (j = 0; j < nb; j++) {
        ll[D_80126640[j]] = take(s, 3);
    }
    for (; j < 19; j++) {
        ll[D_80126640[j]] = 0;
    }
    bl = 7;
    func_80116914(ll, 19, 19, NULL, NULL, &tl, &bl);

    mask = (u32) (s32) (s16) D_8012670C[bl]; // lh here
    n = nl + nd;
    p = ll;
    last = 0;
    while (n != 0) {
        HuftEntry* h;
        u32 r;

        if (s->bit_count < (u32) bl) {
            func_80116F30(s, bl);
        }
        h = tl + (s->bits & mask);
        j = h->v.n;
        s->bits >>= h->b & 0x1F;
        s->bit_count -= h->b;
        if (j < 16) {
            *p++ = j;
            n--;
            last = j;
            continue;
        }
        if (j == 16) {
            r = take(s, 2) + 3;
        } else if (j == 17) {
            r = take(s, 3) + 3;
            last = 0;
        } else {
            r = take(s, 7) + 11;
            last = 0;
        }
        n -= r;
        do {
            *p++ = last;
        } while (--r != 0);
    }

    bl = 9;
    func_80116914(ll, nl, 257, D_80126654, D_80126692, &tl, &bl);
    bd = 6;
    func_80116914(ll + nl, nd, 0, D_801266B2, D_801266EE, &td, &bd);
    func_80117A08(s, tl, td, bl, bd);
}

// One block; returns 0 after the last. Block type 3 is treated as a stored block.
static s32 func_80117448(Inflate* s) {
    u32 last;
    u32 type;

    D_80137388 = 0;
    last = take(s, 1);
    type = take(s, 2);
    if (type == 2) {
        func_801174F4(s);
    } else if (type == 1) {
        func_80117824(s);
    } else {
        func_8011797C(s);
    }
    return 1 - last;
}

// Inflates arg1 bytes at ROM address arg0 into arg2, skipping the asset's 2-byte header.
// Returns the end of the output.
u8* func_80117248(u32 arg0, s32 arg1, struct ModelBin* arg2) {
    Inflate s;
    u8* buffer = (u8*) D_80124A8C;
    s32 size;
    u32 rom;

    s.in = buffer;
    s.remaining = arg1;
    s.out = (u8*) arg2;
    s.rom = arg0;

    size = (s.remaining < 0x800) ? s.remaining : 0x800;
    rom = s.rom;
    s.rom += size;
    s.remaining -= size;
    func_80013324((s32) rom, buffer, size);
    if (s.remaining != 0) {
        fetch(&s, buffer + 0x800);
    }

    s.in += 2;
    s.in_count = 2;
    s.bits = 0;
    s.bit_count = 0;
    while (func_80117448(&s) != 0) {
    }
    func_8001334C();
    return s.out;
}

#endif
