// A C version of the hand-written asm segment core1/inflate.s and its data.
// Rare's build of gzip's inflate (inflate.c) with a running checksum of the output. The
// asm's internal functions all work in func_8001C324's stack frame and pass their state
// in registers (s6, s7, gp, fp, f16-f19); here they are static functions over a struct
// holding both. Signed and unsigned operations follow the asm's slt and srl/srlv.

#include "common.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

// Declared only locally in the decomp (core1/rarezip.c).
s32 func_8001C324(u8*, u8*, void*);
void func_8001D1E0(void);
u8* func_8001D30C(void);
u32 func_8001D31C(void);
u32 func_8001D32C(void);

// Not called from C in the decomp.
s32 func_8001C2F0(u8* src, u8* dst, void* work);

extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);

// A table entry, read and written a field at a time. Sub-tables are linked by their
// index from the table area's base (s6), not by address. On a little-endian host
// v's two bytes are swapped in memory; nothing outside this file reads the table areas.
typedef struct {
    u8 e;  // extra bits; 16 + bits of a sub-table; 15 end of block; 16 literal; 99 invalid
    u8 b;  // bits of this code or subcode
    u16 v; // literal, base length or distance, or a sub-table's index
} Huft;

typedef struct {
    u8* in;      // s7
    u32 bb;      // gp: bit buffer
    s32 bk;      // fp: bits in it
    Huft* hufts; // s6: table area
    u8* out;     // f16
    s32 outcnt;  // f17: bytes written
    s64 limit;   // f18: output bound for stored blocks and copies
    s32 hcount;  // f19: table entries used, reset for each block
    // The stack frame, by its offsets from sp.
    s32 c[17];   // 0x000: codes of each length
    Huft* u[16]; // 0x044: table stack
    s32 v[288];  // 0x084: values in order of code length
    s32 x[17];   // 0x504: offsets into v, then the code stack
    s32 ll[316]; // 0x548: code lengths
    u16 tl;      // 0xA38
    u16 td;      // 0xA3A
    s32 bl;      // 0xA3C
    s32 bd;      // 0xA40
    u32 crc1;    // 0xA84
    u32 crc2;    // 0xA88
} Inflate;

// .data
u32 D_8003F760;
u32 D_8003F764; // followed by 8 bytes of padding

// .rodata
static const u16 mask_bits[17] = {
    0x0000, 0x0001, 0x0003, 0x0007, 0x000F, 0x001F, 0x003F, 0x007F, 0x00FF,
    0x01FF, 0x03FF, 0x07FF, 0x0FFF, 0x1FFF, 0x3FFF, 0x7FFF, 0xFFFF,
};

static const u16 cplens[31] = {
    3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
    35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258, 0, 0,
};

static const u16 cpdist[30] = {
    1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129,
    193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577,
};

static const u8 border[19] = {
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15,
};

static const u8 cplext[31] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
    3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0, 99, 99,
};

static const u8 cpdext[30] = { // followed by 4 bytes of padding
    0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6,
    6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13,
};

// .bss
// The fixed-code tables func_8001D1E0 builds. The asm's D_8007C710 (4 bytes), D_8007C714
// (0x9C4) and D_8007D0D8 (0x80) are one area that huft_build fills from D_8007C710 on:
// here one array, with the literal/length table at [1] (D_8007C714) and the distance
// table at [626] (D_8007D0D8).
Huft D_8007C710[658];
// Where func_8001C324 stopped reading. The asm keeps a 4-byte pointer in this 8-byte slot.
u8* D_8007D158;

// sllv and srlv: the shift amount is the register's low five bits.
static s32 asm_sllv(s32 x, s32 n) {
    return (s32) ((u32) x << (n & 31));
}

static u32 asm_srlv(u32 x, s32 n) {
    return x >> (n & 31);
}

// a - b as a signed distance (the asm's subu of two addresses).
static s64 distance(const void* a, const void* b) {
    return (s64) (intptr_t) ((uintptr_t) a - (uintptr_t) b);
}

// NEEDBITS
static void needbits(Inflate* st, s32 n) {
    while (st->bk < n) {
        st->bb |= (u32) asm_sllv(*st->in++, st->bk);
        st->bk += 8;
    }
}

// DUMPBITS
static void dumpbits(Inflate* st, s32 n) {
    st->bb = asm_srlv(st->bb, n);
    st->bk -= n;
}

static void checksum(Inflate* st, u32 c) {
    st->crc1 += c;
    st->crc2 ^= (u32) asm_sllv((s32) c, (s32) (st->crc1 & 0x17));
}

// gzip's huft_build without its over-subscription test, taking its tables from
// st->hufts + st->hcount rather than malloc. Returns 1 for an incomplete code unless its
// longest length (g) is 1. An incomplete code reads v[] past the values it filled in, up to
// n, so it gets what an earlier call left there. For a distance code that can be a
// literal/length value, which indexes d[] and e[] past their end: the asm then reads the
// rodata that follows them, here memory past the arrays. None of the game's streams do
// this; a valid one does it only for the unused code of a one-code distance tree.
static s32 huft_build(Inflate* st, s32* b, s32 n, s32 s, const u16* d, const u8* e, u16* t, s32* m) {
    s32* c = st->c;
    Huft** u = st->u;
    s32* v = st->v;
    s32* x = st->x;
    s32 hcount = st->hcount;
    u32 a;
    s32 f;
    s32 g;
    s32 h;
    u32 i;
    s32 j;
    s32 k;
    s32 l;
    s32* p;
    Huft* q;
    Huft r;
    s32 w;
    s32* xp;
    s32 y;
    s32 z;
    u32 bit;

    if (n == 0) {
        return 1;
    }
    for (j = 0; j < 17; j++) {
        c[j] = 0;
    }
    p = b;
    j = n;
    do {
        c[*p]++;
        p++;
    } while (--j != 0);
    if (c[0] == n) {
        *t = 0;
        *m = 0;
        return 0;
    }

    l = *m;
    for (j = 1; j <= 16; j++) {
        if (c[j] != 0) {
            break;
        }
    }
    k = j;
    if (l < j) {
        l = j;
    }
    for (g = 16; g != 0; g--) {
        if (c[g] != 0) {
            break;
        }
    }
    if (g < l) {
        l = g;
    }
    *m = l;

    for (y = asm_sllv(1, j); j < g; j++) {
        y -= c[j];
        y = asm_sllv(y, 1);
    }
    // c[g] += y - c[g]
    f = c[g];
    c[g] = y;
    y -= f;

    x[1] = j = 0;
    p = c + 1;
    xp = x + 2;
    for (f = g; --f != 0;) {
        *xp++ = (j += *p++);
    }

    p = b;
    i = 0;
    do {
        j = *p++;
        if (j != 0) {
            v[x[j]++] = (s32) i;
        }
    } while ((s32) ++i < n);

    x[0] = 0;
    i = 0;
    p = v;
    h = -1;
    w = -l;
    u[0] = NULL;
    q = NULL;
    z = 0;
    r.e = r.b = 0;
    r.v = 0;

    for (; k <= g; k++) {
        a = (u32) c[k];
        while (a-- != 0) {
            while (k > w + l) {
                h++;
                w += l;
                z = g - w;
                if (l < z) {
                    z = l;
                }
                j = k - w;
                f = asm_sllv(1, j);
                if ((s32) (a + 1) < f) {
                    f -= (s32) (a + 1);
                    xp = c + k;
                    // Taken even when j is already z, so a table can come out a bit wider: the
                    // fixed literal/length table's first level has 256 entries for 7 bits.
                    j++;
                    while (j < z) {
                        f = asm_sllv(f, 1);
                        if (f <= *++xp) {
                            break;
                        }
                        f -= *xp;
                        j++;
                    }
                }
                z = asm_sllv(1, j);

                q = &st->hufts[hcount];
                *t = (u16) (hcount + 1);
                t = &q->v;
                *t = 0;
                u[h] = ++q;
                if (h != 0) {
                    x[h] = (s32) i;
                    r.b = (u8) l;
                    r.e = (u8) (j + 16);
                    r.v = (u16) (hcount + 1);
                    j = (s32) asm_srlv(i, w - l);
                    u[h - 1][j] = r;
                }
                hcount += z + 1;
            }

            // Out of values, r.v keeps what it last held.
            r.b = (u8) (k - w);
            if (p >= v + n) {
                r.e = 99;
            } else if (*p < s) {
                r.v = (u16) *p;
                r.e = (*p < 256) ? 16 : 15;
                p++;
            } else {
                r.e = e[*p - s];
                r.v = d[*p - s];
                p++;
            }

            f = asm_sllv(1, k - w);
            for (j = (s32) asm_srlv(i, w); j < z; j += f) {
                q[j] = r;
            }

            for (bit = (u32) asm_sllv(1, k - 1); (i & bit) != 0; bit >>= 1) {
                i ^= bit;
            }
            i ^= bit;

            while ((i & ((u32) asm_sllv(1, w) - 1)) != (u32) x[h]) {
                h--;
                w -= l;
            }
        }
    }

    st->hcount = hcount;
    return y != 0 && g != 1;
}

// Decodes codes until the end of the block. The output bound is checked for copies only,
// not literals. On an error st->outcnt keeps its value from before the block.
static s32 inflate_codes(Inflate* st, Huft* tl, Huft* td, s32 bl, s32 bd) {
    u8* out = st->out;
    s32 w = st->outcnt;
    u32 ml = mask_bits[bl];
    u32 md = mask_bits[bd];
    Huft* t;
    s32 e;
    s32 n;
    s32 d;
    u8* src;
    u8* dst;
    u8* end;
    u32 c1;
    u32 c2;
    u8 c;

    for (;;) {
        needbits(st, bl);
        t = &tl[st->bb & ml];
        e = t->e;
        while (e > 16) {
            if (e == 99) {
                return 1;
            }
            e -= 16;
            dumpbits(st, t->b);
            needbits(st, e);
            t = &st->hufts[(mask_bits[e] & st->bb) + t->v];
            e = t->e;
        }
        dumpbits(st, t->b);

        if (e == 16) {
            out[w] = (u8) t->v;
            checksum(st, t->v & 0xFF);
            w++;
            continue;
        }
        if (e == 15) {
            st->outcnt = w;
            return 0;
        }

        needbits(st, e);
        n = (s32) (t->v + (mask_bits[e] & st->bb));
        dumpbits(st, e);

        needbits(st, bd);
        t = &td[st->bb & md];
        e = t->e;
        while (e > 16) {
            if (e == 99) {
                return 1;
            }
            dumpbits(st, t->b);
            e -= 16;
            needbits(st, e);
            t = &st->hufts[(mask_bits[e] & st->bb) + t->v];
            e = t->e;
        }
        dumpbits(st, t->b);
        needbits(st, e);
        d = w - (s32) (mask_bits[e] & st->bb) - t->v;
        dumpbits(st, e);

        if (!(w + n < st->limit)) {
            return 1;
        }
        // A byte at a time, since the copy may overlap. The asm tests for the end after each
        // byte, so a length of 0 does not stop.
        src = out + d;
        dst = out + w;
        w += n;
        end = out + w;
        c1 = st->crc1;
        c2 = st->crc2;
        do {
            c = *src++;
            *dst++ = c;
            c1 += c;
            c2 ^= (u32) c << (c1 & 0x17);
        } while (dst != end);
        st->crc1 = c1;
        st->crc2 = c2;
    }
}

static s32 inflate_stored(Inflate* st) {
    s32 w = st->outcnt;
    s32 n;
    u8* p;

    dumpbits(st, st->bk & 7);
    needbits(st, 16);
    n = (s32) (st->bb & 0xFFFF);
    dumpbits(st, 16);
    needbits(st, 16);
    if (n != (s32) (~st->bb & 0xFFFF)) {
        return 1;
    }
    dumpbits(st, 16);
    if (!(w + n < st->limit)) {
        return 1;
    }
    p = st->out + w;
    w += n;
    while (n-- != 0) {
        needbits(st, 8);
        *p++ = (u8) st->bb;
        checksum(st, st->bb & 0xFF);
        dumpbits(st, 8);
    }
    st->outcnt = w;
    return 0;
}

// The tables func_8001D1E0 built. inflate_codes' result is dropped: a bad code ends the
// block without an error, and the next block starts from the bits after it.
static s32 inflate_fixed(Inflate* st) {
    Huft* hufts = st->hufts;

    st->hufts = D_8007C710;
    inflate_codes(st, &D_8007C710[1], &D_8007C710[626], 7, 5);
    st->hufts = hufts;
    return 0;
}

static s32 inflate_dynamic(Inflate* st) {
    s32 nl;
    s32 nd;
    s32 nb;
    s32 n;
    s32 i;
    s32 j;
    s32 l;
    s32 bl;
    u32 m;
    s32 tl;
    s32 k;

    needbits(st, 14);
    nl = (s32) (st->bb & 0x1F) + 257;
    nd = (s32) ((st->bb & 0x3E0) >> 5) + 1;
    nb = (s32) ((st->bb & 0x3C00) >> 10) + 4;
    dumpbits(st, 14);
    if (nl > 286 || nd > 30) {
        return 1;
    }
    j = 0;
    do {
        needbits(st, 3);
        st->ll[border[j]] = (s32) (st->bb & 7);
        dumpbits(st, 3);
    } while (++j < nb);
    for (; j < 19; j++) {
        st->ll[border[j]] = 0;
    }

    // The result is not checked.
    st->bl = 7;
    huft_build(st, st->ll, 19, 19, NULL, NULL, &st->tl, &st->bl);
    tl = st->tl;
    bl = st->bl;
    n = nl + nd;
    m = mask_bits[bl];
    i = 0;
    l = 0;
    // n is at least 258, so the asm's test before the first pass always passes.
    do {
        needbits(st, bl);
        k = (s32) (st->bb & m) + tl;
        dumpbits(st, st->hufts[k].b);
        j = st->hufts[k].v;
        if (j < 16) {
            st->ll[i++] = l = j;
        } else if (j == 16) {
            needbits(st, 2);
            j = (s32) (st->bb & 3) + 3;
            dumpbits(st, 2);
            if (n < i + j) {
                return 1;
            }
            do {
                st->ll[i++] = l;
            } while (--j != 0);
        } else if (j == 17) {
            needbits(st, 3);
            j = (s32) (st->bb & 7) + 3;
            dumpbits(st, 3);
            if (n < i + j) {
                return 1;
            }
            do {
                st->ll[i++] = 0;
            } while (--j != 0);
            l = 0;
        } else {
            needbits(st, 7);
            j = (s32) (st->bb & 0x7F) + 11;
            dumpbits(st, 7);
            if (n < i + j) {
                return 1;
            }
            do {
                st->ll[i++] = 0;
            } while (--j != 0);
            l = 0;
        }
    } while (i < n);

    // Stores the next two calls overwrite.
    st->tl = (u16) tl;
    st->td = (u16) k;
    st->bl = 9;
    if (huft_build(st, st->ll, nl, 257, cplens, cplext, &st->tl, &st->bl) != 0) {
        return 1;
    }
    st->bd = 6;
    if (huft_build(st, st->ll + nl, nd, 0, cpdist, cpdext, &st->td, &st->bd) != 0) {
        return 1;
    }
    if (inflate_codes(st, &st->hufts[st->tl], &st->hufts[st->td], st->bl, st->bd) != 0) {
        return 1;
    }
    return 0;
}

static s32 inflate_block(Inflate* st, s32* e) {
    u32 t;

    needbits(st, 3);
    *e = (s32) (st->bb & 1);
    t = (st->bb >> 1) & 3;
    dumpbits(st, 3);
    if (t == 2) {
        return inflate_dynamic(st);
    }
    if (t == 0) {
        return inflate_stored(st);
    }
    if (t == 1) {
        return inflate_fixed(st);
    }
    return 2;
}

// On success, puts back the whole bytes the bit buffer had not used.
static s32 inflate(Inflate* st) {
    s32 e;
    s32 r;

    st->outcnt = 0;
    st->bb = 0;
    st->bk = 0;
    do {
        st->hcount = 0;
        r = inflate_block(st, &e);
        if (r != 0) {
            return r;
        }
    } while (e == 0);
    while (st->bk >= 8) {
        st->bk -= 8;
        st->in--;
    }
    D_8007D158 = st->in;
    return 0;
}

// func_8001C324 with interrupts disabled.
s32 func_8001C2F0(u8* src, u8* dst, void* work) {
    u32 mask = __osDisableInt();
    s32 ret = func_8001C324(src, dst, work);

    __osRestoreInt(mask);
    return ret;
}

// Inflates the deflate stream after src's 2-byte header into dst, using work for the
// tables, and returns the bytes written, or 0 on an error. The checksum goes to D_8003F760
// and D_8003F764 either way.
// The output bound is src - dst if src is above dst, else 0x70000000, lowered to work - dst
// if work is at or above dst and nearer. Stored blocks and copies that would reach it are
// errors. With 64-bit pointers the distances are 64-bit, and depend on where the buffers
// are: on the N64 work (D_8000E800) lies below every dst, so only src can bound the output.
s32 func_8001C324(u8* src, u8* dst, void* work) {
    // Zeroed: the asm's frame starts with whatever the stack held, and huft_build can
    // read stale entries of v[].
    Inflate st = { 0 };
    s64 d;
    s32 ret;

    st.crc1 = 0;
    st.crc2 = 0;
    st.in = src + 2;
    st.out = dst;
    st.hufts = work;
    st.outcnt = 0;
    st.limit = 0x70000000;
    d = distance(src, dst);
    if (d > 0) {
        st.limit = d;
    }
    d = distance(work, dst);
    if (d >= 0 && d < st.limit) {
        st.limit = d;
    }
    ret = (inflate(&st) != 0) ? 0 : st.outcnt;
    D_8003F760 = st.crc1;
    D_8003F764 = st.crc2;
    return ret;
}

// Builds the fixed-code tables in D_8007C710 for inflate_fixed.
void func_8001D1E0(void) {
    Inflate st = { 0 };
    s32 i;

    st.hufts = D_8007C710;
    st.hcount = 0;
    for (i = 0; i < 144; i++) {
        st.ll[i] = 8;
    }
    for (; i < 256; i++) {
        st.ll[i] = 9;
    }
    for (; i < 280; i++) {
        st.ll[i] = 7;
    }
    for (; i < 288; i++) {
        st.ll[i] = 8;
    }
    st.bl = 7;
    huft_build(&st, st.ll, 288, 257, cplens, cplext, &st.tl, &st.bl);
    for (i = 0; i < 30; i++) {
        st.ll[i] = 5;
    }
    st.bd = 5;
    huft_build(&st, st.ll, 30, 0, cpdist, cpdext, &st.td, &st.bd);
}

u8* func_8001D30C(void) {
    return D_8007D158;
}

u32 func_8001D31C(void) {
    return D_8003F760;
}

u32 func_8001D32C(void) {
    return D_8003F764;
}

#endif
