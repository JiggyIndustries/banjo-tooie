#include "core2/1EF01E0.h"

extern u64 D_8000E800[];
extern u64 D_80011000[];

u32 D_80137380;
u32 D_80137384;
u32 D_80137388;

u32 D_80137380;
u32 D_80137384;
u32 D_80137388;

HuftEntry *D_80124A80 = NULL;
static u32 D_80124A80_rest[2] = {0x0, 0x0};
s32* D_80124A8C = NULL;

void func_801168F0(void)
{
    D_80124A8C = (s32*) D_80011000;
    D_80124A80 = (HuftEntry*) D_8000E800;
}

void func_80116914(u32* b, u32 n, u32 s, u16* d, u8* e, HuftEntry** t, s32* m)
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
    do {
        c[*p]++;
        p++;
    } while (--i);
    if (c[0] == n) {
        *t = NULL;
        *m = 0;
        return;
    }

    l = *m;
    for (j = 1; j <= 16; j++) {
        if (c[j]) {
            break;
        }
    }
    k = j;
    if ((u32)l < j) {
        l = j;
    }
    for (i = 16; i; i--) {
        if (c[i]) {
            break;
        }
    }
    g = i;
    if ((u32)l > i) {
        l = i;
    }
    *m = l;

    for (y = 1 << j; j < i; j++, y <<= 1) {
        y -= c[j];
    }
    y -= c[i];
    c[i] += y;

    x[1] = j = 0;
    p = c + 1;
    xp = x + 2;
    while (--i) {
        *xp++ = (j += *p++);
    }

    p = b;
    i = 0;
    do {
        if ((j = *p++) != 0) {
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

    for (; k <= g; k++) {
        a = c[k];
        while (a--) {
            while (k > w + l) {
                h++;
                w += l;

                z = (z = g - w) > (u32)l ? l : z;
                if ((f = 1 << (j = k - w)) > a + 1) {
                    f -= a + 1;
                    xp = c + k;
                    while (++j < z) {
                        if ((f <<= 1) <= *++xp) {
                            break;
                        }
                        f -= *xp;
                    }
                }
                z = 1 << j;

                q = D_80137388 + D_80124A80;
                D_80137388 += z + 1;
                *t = q + 1;
                *(t = &(q->v.t)) = NULL;
                u[h] = ++q;

                if (h) {
                    x[h] = i;
                    r.b = (u8)l;
                    r.e = (u8)(16 + j);
                    r.v.t = q;
                    j = i >> (w - l);
                    u[h - 1][j] = r;
                }
            }

            r.b = (u8)(k - w);
            if (p >= v + n) {
                r.e = 99;
            } else if (*p < s) {
                r.e = (u8)(*p < 256 ? 16 : 15);
                r.v.n = *p;
                p++;
            } else {
                r.e = e[*p - s];
                r.v.n = d[*p++ - s];
            }

            f = 1 << (k - w);
            for (j = i >> w; j < z; j += f) {
                q[j] = r;
            }

            for (j = 1 << (k - 1); i & j; j >>= 1) {
                i ^= j;
            }
            i ^= j;

            while ((i & ((1 << w) - 1)) != x[h]) {
                h--;
                w -= l;
            }
        }
    }
}
