#include "core2/1EBE020.h"

typedef struct {
    /* 0x00 */ u8* inbuf;
    /* 0x04 */ s32 inptr;
    /* 0x08 */ u8* slide;
    /* 0x0C */ u32 bb;
    /* 0x10 */ u32 bk;
    /* 0x14 */ u32 wp;
    /* 0x18 */ HuftEntry* tl;
    /* 0x1C */ HuftEntry* td;
    /* 0x20 */ s32 bl;
    /* 0x24 */ s32 bd;
    /* 0x28 */ HuftEntry* huft;
    /* 0x2C */ u32 hufts;
    /* 0x30 */ u32 romAddr;
    /* 0x34 */ void* out;
    /* 0x38 */ u8 state;
    /* 0x39 */ u8 lastBlock;
    /* 0x3A */ s16 id;
    /* 0x3C */ s16 unk3C;
} InflateState;

#define NEXTBYTE() (s->inbuf[s->inptr++])
#define NEEDBITS(n)                                  \
    {                                                \
        while (k < (n))                              \
        {                                            \
            if (s->inptr >= 0x1800)                  \
            {                                        \
                s->inptr = 0;                        \
                func_8001311C(s->inbuf, s->romAddr); \
                s->romAddr += 0x1800;                \
            }                                        \
            b |= ((u32)NEXTBYTE()) << k;             \
            k += 8;                                  \
        }                                            \
    }
#define DUMPBITS(n) { b >>= (n); k -= (n); }

extern InflateState* D_8012D560[4];
extern void* D_8012D570;
extern u8 D_801275E0;

typedef struct LocalStream {
    u32 *input;
    s32 cursor;
    void *output;
    u32 bits, bit_count, written;
    void *literal, *distance;
    s32 literal_bits, distance_bits;
    void *pool;
    u32 count, rom;
    void *allocation;
    u8 state, final;
    s16 id, limit;
} LocalStream;

s32 func_800E47CC(void);
s32 func_800E4D28(InflateState* s);
s32 func_800E4E54(InflateState* s);
s32 func_800E5EC0(InflateState* s);
s32 func_800E659C(InflateState* s);
s32 func_800E6728(InflateState* s);
int func_8001311C_raw(s32, s32);

u8 D_801231F0[20] = {0x10, 0x11, 0x12, 0, 8, 7, 9, 6, 0xA, 5, 0xB, 4, 0xC, 3, 0xD, 2, 0xE, 1, 0xF, 0};
u16 D_80123204[32] = {3, 4, 5, 6, 7, 8, 9, 0xA, 0xB, 0xD, 0xF, 0x11, 0x13, 0x17, 0x1B, 0x1F, 0x23, 0x2B,
    0x33, 0x3B, 0x43, 0x53, 0x63, 0x73, 0x83, 0xA3, 0xC3, 0xE3, 0x102, 0, 0, 0};
u8 D_80123244[32] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5,
    5, 0, 0x63, 0x63, 0};
u16 D_80123264[30] = {1, 2, 3, 4, 5, 7, 9, 0xD, 0x11, 0x19, 0x21, 0x31, 0x41, 0x61, 0x81, 0xC1, 0x101,
    0x181, 0x201, 0x301, 0x401, 0x601, 0x801, 0xC01, 0x1001, 0x1801, 0x2001, 0x3001,
    0x4001, 0x6001};
u8 D_801232A0[32] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 0xA, 0xA, 0xB,
    0xB, 0xC, 0xC, 0xD, 0xD, 0, 0};
u16 D_801232C0[40] = {0, 1, 3, 7, 0xF, 0x1F, 0x3F, 0x7F, 0xFF, 0x1FF, 0x3FF, 0x7FF, 0xFFF, 0x1FFF, 0x3FFF,
    0x7FFF, 0xFFFF, 0, 0, 0, 0, 0, 0, 0, 0x4E61, 0x4E00, 0x734E, 0x614E, 0, 0, 0x494E,
    0x4600, 0x2D49, 0x4E46, 0, 0, 0, 0, 0, 0};

s32 func_800E4730(s32 id)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (D_8012D560[i] != NULL && id == D_8012D560[i]->id)
        {
            return i;
        }
    }
    return -1;
}

s32 func_800E47CC(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (D_8012D560[i] == NULL)
        {
            return i;
        }
        if (D_8012D560[i]->id == -1)
        {
            return i;
        }
    }
    return -1;
}

// Advances the stream for asset_id by one step; returns 1 once decoding is complete.
s32 func_800E488C(s32 asset_id)
{
    s32 slot;
    LocalStream *stream;
    s32 unk_0[3];
    u32 value;
    s32 unk_1;

    slot = func_800E4730(asset_id);
    if (slot == -1) {
        // Not streaming yet: claim a free slot.
        slot = func_800E47CC();
        if (slot < 0)
            return 0;
        ((LocalStream * *)&D_8012D560)[slot] = heap_alloc(0x40);
        ((LocalStream * *)&D_8012D560)[slot]->state = 1;
        ((LocalStream * *)&D_8012D560)[slot]->id = asset_id;
        ((LocalStream * *)&D_8012D560)[slot]->limit = 0x9C4;
    }
    stream = ((LocalStream * *)&D_8012D560)[slot];
    if (stream->state == 0)
        return 1;
    switch (stream->state) {
        case 1:
            // Allocate buffers, read the first chunk and the output size from the header.
            stream->allocation = 0;
            stream->bits = 0;
            stream->bit_count = 0;
            stream->written = 0;
            stream->pool = heap_alloc(0x2800);
            stream->rom = func_800D5A6C(stream->id);
            stream->input = heap_alloc(0x1800);
            func_8001311C_raw(stream->input, stream->rom);
            stream->rom += 0x1800;
            value = *stream->input;
            value = (value >> 16) << 4;
            stream->cursor = 2;
            stream->allocation = heap_alloc(value);
            if (!stream->allocation) {
                func_800E4B1C(slot);
                return 0;
            }
            stream->output = stream->allocation;
            stream->state = 2;
            return 0;
        case 2:
            stream->count = 0;
            // Read the next block header and set up its decoder.
            // Matching: unk_0 and unk_1 are extra temporaries needed for the match.
            unk_0[0] = 0;
            value = func_800E4D28(stream);
            unk_1 = unk_0[0];
            switch (value) {
                case 2: // dynamic Huffman
                    unk_0[0] = unk_1;
                    func_800E5EC0(stream);
                    stream->state = 3;
                    break;
                case 0: // stored
                    func_800E6728(stream);
                    stream->state = 4;
                    break;
                case 1: // fixed Huffman
                    func_800E659C(stream);
                    stream->state = 4;
            }
            return 0;
        case 3:
            // Decode with the per-call code budget.
            if (!func_800E4E54(stream))
                stream->state = 4;
            return 0;
        case 4:
            // Block finished: after the final one, free the buffers and write back the cache.
            if (stream->final) {
                if (stream->pool) {
                    heap_free(stream->pool);
                    stream->pool = 0;
                }
                if (stream->input) {
                    heap_free(stream->input);
                    stream->input = 0;
                }
                stream->state = 0;
                osWritebackDCache(stream->allocation, stream->written);
                return 1;
            } else {
                stream->state = 2;
                return 0;
            }
        case 0:
            return 1;
    }
    return 0;
}

s32 func_800E4AF0(s32 arg0)
{
    if (func_800E4730(arg0) < 0)
    {
        return 0;
    }
    return 1;
}

void func_800E4B1C(s32 index)
{
    if (D_8012D560[index] != NULL)
    {
        if (D_8012D560[index]->out != NULL)
        {
            heap_free(D_8012D560[index]->out);
        }
        if (D_8012D560[index]->inbuf != NULL)
        {
            heap_free(D_8012D560[index]->inbuf);
        }
        if (D_8012D560[index]->huft != NULL)
        {
            heap_free(D_8012D560[index]->huft);
        }
        heap_free(D_8012D560[index]);
        D_8012D560[index] = NULL;
    }
}

s32 func_800E4BB8(s32 arg0)
{
    s32 temp_v0;

    temp_v0 = func_800E4730(arg0);
    if (temp_v0 < 0)
    {
        return 0;
    }
    func_800E4B1C(temp_v0);
    return 1;
}

void* func_800E4BF4(s32 id)
{
    s32 index;
    void* out;

    index = func_800E4730(id);
    if (index == -1)
    {
        return NULL;
    }
    while (func_800E488C(id) == 0) {}
    out = D_8012D560[index]->out;
    heap_free(D_8012D560[index]);
    D_8012D560[index] = NULL;
    return out;
}

void func_800E4C7C(void)
{
    s32 index;
    s32 var_s0;

    var_s0 = &D_8012D560;
    for (index = 0; index < 4; index++)
    {
        var_s0 = D_8012D560[index];
        if (var_s0 != NULL)
        {
            D_8012D560[index] = defrag(var_s0);
        }
    }
    D_8012D570 = defrag(D_8012D570);
}

void func_800E4CE8(void)
{
    s32 var_s0;
    for (var_s0 = 0; var_s0 < 4; var_s0++)
    {
        func_800E4B1C(var_s0);
    }
}

s32 func_800E4D28(InflateState* s)
{
    u32 t;
    u32 b;
    u32 k;

    b = s->bb;
    k = s->bk;

    NEEDBITS(1)
    s->lastBlock = b & 1;
    DUMPBITS(1)

    NEEDBITS(2)
    t = b & 3;
    DUMPBITS(2)

    s->bb = b;
    s->bk = k;
    return t;
}

s32 func_800E4E54(InflateState* s)
{
    u32 e;
    u32 w;
    u32 b;
    u32 k;
    u32 ml, md;
    s32 count;
    HuftEntry* tl;
    HuftEntry* td;
    u8* slide;

    count = 0;
    slide = s->slide;
    tl = s->tl;
    td = s->td;
    b = s->bb;
    k = s->bk;
    w = s->wp;

    ml = D_801232C0[s->bl];
    md = D_801232C0[s->bd];

    for (;;)
    {
        HuftEntry* t;

        NEEDBITS((u32)s->bl)
        if ((e = (t = tl + (b & ml))->e) > 16)
        {
            do
            {
                DUMPBITS(t->b)
                e -= 16;
                NEEDBITS(e)
            } while ((e = (t = t->v.t + (b & D_801232C0[e]))->e) > 16);
        }

        DUMPBITS(t->b)
        if (e == 16)
        {
            slide[w++] = t->v.n;
        }
        else
        {
            u32 n, d;

            if (e == 15)
            {
                break;
            }

            NEEDBITS(e)
            n = t->v.n + (b & D_801232C0[e]);
            DUMPBITS(e)

            NEEDBITS((u32)s->bd)
            if ((e = (t = td + (b & md))->e) > 16)
            {
                do
                {
                    DUMPBITS(t->b)
                    e -= 16;
                    NEEDBITS(e)
                } while ((e = (t = t->v.t + (b & D_801232C0[e]))->e) > 16);
            }

            DUMPBITS(t->b)
            NEEDBITS(e)
            d = w - t->v.n - (b & D_801232C0[e]);
            DUMPBITS(e)

            do
            {
                slide[w++] = slide[d++];
            } while (--n);
        }

        if (s->unk3C < count++)
        {
            s->wp = w;
            s->bb = b;
            s->bk = k;
            return 1;
        }
    }

    s->wp = w;
    s->bb = b;
    s->bk = k;
    return 0;
}

s32 func_800E5390(InflateState* s)
{
    u32 e;
    u32 w;
    u32 b;
    u32 k;
    u32 ml, md;
    u8* slide;
    HuftEntry* tl;
    HuftEntry* td;

    slide = s->slide;
    tl = s->tl;
    td = s->td;
    b = s->bb;
    k = s->bk;
    w = s->wp;

    ml = D_801232C0[s->bl];
    md = D_801232C0[s->bd];

    for (;;)
    {
        HuftEntry* t;

        NEEDBITS((u32)s->bl)
        if ((e = (t = tl + (b & ml))->e) > 16)
        {
            do
            {
                DUMPBITS(t->b)
                e -= 16;
                NEEDBITS(e)
            } while ((e = (t = t->v.t + (b & D_801232C0[e]))->e) > 16);
        }

        DUMPBITS(t->b)
        if (e == 16)
        {
            slide[w++] = t->v.n;
        }
        else
        {
            u32 n, d;

            if (e == 15)
            {
                break;
            }

            NEEDBITS(e)
            n = t->v.n + (b & D_801232C0[e]);
            DUMPBITS(e)

            NEEDBITS((u32)s->bd)
            if ((e = (t = td + (b & md))->e) > 16)
            {
                do
                {
                    DUMPBITS(t->b)
                    e -= 16;
                    NEEDBITS(e)
                } while ((e = (t = t->v.t + (b & D_801232C0[e]))->e) > 16);
            }

            DUMPBITS(t->b)
            NEEDBITS(e)
            d = w - t->v.n - (b & D_801232C0[e]);
            DUMPBITS(e)

            do
            {
                slide[w++] = slide[d++];
            } while (--n);
        }
    }

    s->wp = w;
    s->bb = b;
    s->bk = k;
    return 0;
}

int func_800E589C(u32* b, u32 n, u32 s, u16* d, u8* e, HuftEntry** t, s32* m, InflateState* state)
{
    u32 a;
    u32 c[17];
    u32 f;
    s32 g;
    s32 h;
    u32 i;
    u32 j;
    s32 k;
    s32 l;
    u32* p;
    HuftEntry* q;
    HuftEntry r;
    HuftEntry* u[16];
    u32 v[288];
    s32 w;
    u32 x[17];
    u32* xp;
    s32 y;
    u32 z;

    bzero(c, sizeof(c));
    p = b;
    i = n;
    do
    {
        c[*p]++;
        p++;
    } while (--i);
    if (c[0] == n)
    {
        *t = NULL;
        *m = 0;
        return 0;
    }

    l = *m;
    for (j = 1; j <= 16; j++)
    {
        if (c[j])
        {
            break;
        }
    }
    k = j;
    if ((u32)l < j)
    {
        l = j;
    }
    for (i = 16; i; i--)
    {
        if (c[i])
        {
            break;
        }
    }
    g = i;
    if ((u32)l > i)
    {
        l = i;
    }
    *m = l;

    for (y = 1 << j; j < i; j++, y <<= 1)
    {
        y -= c[j];
    }
    y -= c[i];
    c[i] += y;

    x[1] = j = 0;
    p = c + 1;
    xp = x + 2;
    while (--i)
    {
        *xp++ = (j += *p++);
    }

    p = b;
    i = 0;
    do
    {
        if ((j = *p++) != 0)
        {
            v[x[j]++] = i;
        }
    } while (++i < n);

    x[0] = i = 0;
    p = v;
    h = -1;
    w = -l;
    u[0] = NULL;
    q = NULL;
    z = 0;

    for (; k <= g; k++)
    {
        a = c[k];
        while (a--)
        {
            while (k > w + l)
            {
                h++;
                w += l;

                z = (z = g - w) > (u32)l ? l : z;
                if ((f = 1 << (j = k - w)) > a + 1)
                {
                    f -= a + 1;
                    xp = c + k;
                    while (++j < z)
                    {
                        if ((f <<= 1) <= *++xp)
                        {
                            break;
                        }
                        f -= *xp;
                    }
                }
                z = 1 << j;

                q = state->huft + state->hufts;
                state->hufts += z + 1;
                *t = q + 1;
                *(t = &(q->v.t)) = NULL;
                u[h] = ++q;

                if (h)
                {
                    x[h] = i;
                    r.b = (u8)l;
                    r.e = (u8)(16 + j);
                    r.v.t = q;
                    j = i >> (w - l);
                    u[h - 1][j] = r;
                }
            }

            r.b = (u8)(k - w);
            if (p >= v + n)
            {
                r.e = 99;
            }
            else if (*p < s)
            {
                r.e = (u8)(*p < 256 ? 16 : 15);
                r.v.n = *p;
                p++;
            }
            else
            {
                r.e = e[*p - s];
                r.v.n = d[*p++ - s];
            }

            f = 1 << (k - w);
            for (j = i >> w; j < z; j += f)
            {
                q[j] = r;
            }

            for (j = 1 << (k - 1); i & j; j >>= 1)
            {
                i ^= j;
            }
            i ^= j;

            while ((i & ((1 << w) - 1)) != x[h])
            {
                h--;
                w -= l;
            }
        }
    }

    return y != 0 && g != 1;
}

s32 func_800E5EC0(InflateState* s)
{
    s32 i;
    u32 j;
    u32 l;
    u32 m;
    u32 n;
    HuftEntry* tl;
    HuftEntry* td;
    s32 bl;
    s32 bd;
    u32 nb;
    u32 nl;
    u32 nd;
    u32 ll[286 + 30];
    u32 b;
    u32 k;

    bl = s->bl;
    bd = s->bd;
    tl = s->tl;
    td = s->td;
    k = s->bk;
    b = s->bb;

    NEEDBITS(5)
    nl = 257 + (b & 0x1F);
    DUMPBITS(5)
    NEEDBITS(5)
    nd = 1 + (b & 0x1F);
    DUMPBITS(5)
    NEEDBITS(4)
    nb = 4 + (b & 0xF);
    DUMPBITS(4)

    for (j = 0; j < nb; j++)
    {
        NEEDBITS(3)
        ll[D_801231F0[j]] = b & 7;
        DUMPBITS(3)
    }
    for (; j < 19; j++)
    {
        ll[D_801231F0[j]] = 0;
    }

    bl = 7;
    func_800E589C(ll, 19, 19, NULL, NULL, &tl, &bl, s);

    n = nl + nd;
    m = D_801232C0[bl];
    i = l = 0;
    while ((u32)i < n)
    {
        NEEDBITS((u32)bl)
        j = (td = tl + (b & m))->b;
        DUMPBITS(j)
        j = td->v.n;

        if (j < 16)
        {
            ll[i++] = l = j;
        }
        else if (j == 16)
        {
            NEEDBITS(2)
            j = 3 + (b & 3);
            DUMPBITS(2)
            while (j--)
            {
                ll[i++] = l;
            }
        }
        else if (j == 17)
        {
            NEEDBITS(3)
            j = 3 + (b & 7);
            DUMPBITS(3)
            while (j--)
            {
                ll[i++] = 0;
            }
            l = 0;
        }
        else
        {
            NEEDBITS(7)
            j = 11 + (b & 0x7F);
            DUMPBITS(7)
            while (j--)
            {
                ll[i++] = 0;
            }
            l = 0;
        }
    }

    s->bb = b;
    s->bk = k;

    bl = 9;
    func_800E589C(ll, nl, 257, D_80123204, D_80123244, &tl, &bl, s);
    bd = 6;
    func_800E589C(ll + nl, nd, 0, D_80123264, D_801232A0, &td, &bd, s);

    s->bl = bl;
    s->bd = bd;
    s->tl = tl;
    s->td = td;
    return 0;
}

s32 func_800E659C(InflateState* s)
{
    s32 i;
    HuftEntry* tl;
    HuftEntry* td;
    s32 bl;
    s32 bd;
    u32 l[288];

    for (i = 0; i < 144; i++)
    {
        l[i] = 8;
    }
    for (; i < 256; i++)
    {
        l[i] = 9;
    }
    for (; i < 280; i++)
    {
        l[i] = 7;
    }
    for (; i < 288; i++)
    {
        l[i] = 8;
    }
    bl = 7;
    func_800E589C(l, 288, 257, D_80123204, D_80123244, &tl, &bl, s);

    for (i = 0; i < 30; i++)
    {
        l[i] = 5;
    }
    bd = 5;
    func_800E589C(l, 30, 0, D_80123264, D_801232A0, &td, &bd, s);

    s->bl = bl;
    s->bd = bd;
    s->tl = tl;
    s->td = td;
    func_800E5390(s);
    return 0;
}

s32 func_800E6728(InflateState* s)
{
    u32 n;
    u32 w;
    u32 b;
    u32 k;
    u8* slide;

    slide = s->slide;
    b = s->bb;
    k = s->bk;
    w = s->wp;

    n = k & 7;
    DUMPBITS(n)

    NEEDBITS(16)
    n = b & 0xFFFF;
    DUMPBITS(16)
    NEEDBITS(16)
    DUMPBITS(16)

    while (n--)
    {
        NEEDBITS(8)
        slide[w++] = b;
        DUMPBITS(8)
    }

    s->wp = w;
    s->bb = b;
    s->bk = k;
    return 0;
}

void func_800E692C(void) {
    D_8012D570 = heap_alloc(0x40);
}
// Synchronously loads and decompresses an asset. Allocates on heap_side unless dest is
// given; returns the buffer (0 if the allocation fails).
void* func_800E6950(s32 asset_id, s32 heap_side, void* dest)
{
    union {
        s32 side;
        void *buffer;
    } target;
    u32 rom_addr;
    u32 size;
    s32 header[1];

    target.side = heap_side;
    rom_addr = func_800D5A6C(asset_id);
    rom_read_word(rom_addr, (u32*)header);
    // Decompressed size is (header >> 16) * 16.
    // Matching: the stores back to header[0] are needed for the match.
    size = header[0];
    header[0] = (size >>= 16);
    size = header[0] * 16;
    header[0] = size;
    func_800D5FDC(header[0]);
    if (!dest) {
        target.buffer = heap_alloc_sided(size, target.side);
        if (!target.buffer) {
            return 0;
        }
    } else {
        target.buffer = dest;
    }
    func_80117248(rom_addr, func_800D5950(asset_id), target.buffer);
    // Matching: empty block steers IDO's register allocation.
    if (!target.buffer) {
    }
    osWritebackDCache(target.buffer, size);
    return target.buffer;
}

s32 func_800E6A00(void) {
    return D_801275E0;
}