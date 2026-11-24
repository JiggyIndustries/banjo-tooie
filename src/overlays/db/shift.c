#include "db/shift.h"

void func_80800000_dbshift(f32 p[2], f32 a[2], f32 b[2], f32 c[2], f32 dst[2])
{
    f32 det;
    f32 d[2];

    det = func_800F2290(a, c);
    func_800F2388(d, b, p);
    dst[0] = func_800F2290(d, c) / det;
    dst[1] = func_800F2290(d, a) / det;
}

s32 dbshift_entrypoint_0(DbShift* shift)
{
    return shift->count;
}

// Writes projected S/T coordinates (x64 fixed point) for the vertices of one shift record.
void dbshift_entrypoint_1(s32 *section, s32 model, s32 record_idx, s32 point)
{
    u8 *vtx;
    u8 *entry;
    s32 i;
    u8 *record;
    f32 st[2];
    if (record_idx >= 0 && record_idx < *section) {
        record = (u8 *) section + 4;
        for (i = 0; i < record_idx; i++)
            record += *(s16 *) (record + 0x1A) * 8 + 0x1C;
        vtx = *(s16 *) (record + 0x18) * 0x10 + (u8 *) func_800B2190(model);
        entry = record + 0x1C;
        for (i = 0; i < *(s16 *) (record + 0x1A);
             i++, entry += 8, vtx += 0x10) {
            func_80800000_dbshift(entry, record, point, record + 8, st);
            *(s16 *) (vtx + 8) =
                (s32) ((-st[0] * *(f32 *) (record + 0x10) - 0.5f) * 64.0f);
            *(s16 *) (vtx + 0xA) =
                (s32) ((st[1] * *(f32 *) (record + 0x14) - 0.5f) * 64.0f);
        }
    }
}
