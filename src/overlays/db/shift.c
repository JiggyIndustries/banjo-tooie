#include "db/shift.h"

typedef struct {
    /* 0x00 */ f32 unk0[2];
    /* 0x08 */ f32 unk8[2];
    /* 0x10 */ f32 unk10[2];
    /* 0x18 */ s16 vtxIndex;
    /* 0x1A */ s16 count;
    /* 0x1C */ f32 points[1][2];
} DbShiftRecord;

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
void dbshift_entrypoint_1(DbShift *section, VertexList *model, s32 record_idx, f32 *point)
{
    Vtx *vtx;
    f32 (*entry)[2];
    s32 i;
    DbShiftRecord *record;
    f32 st[2];
    if (record_idx >= 0 && record_idx < section->count) {
        record = (DbShiftRecord *) section->entries;
        for (i = 0; i < record_idx; i++)
            record = (DbShiftRecord *) ((u8 *) record + (record->count * 8 + 0x1C));
        vtx = record->vtxIndex + func_800B2190(model);
        entry = record->points;
        for (i = 0; i < record->count; i++, entry++, vtx++) {
            func_80800000_dbshift(*entry, record->unk0, point, record->unk8, st);
            vtx->v.tc[0] = (s32) ((-st[0] * record->unk10[0] - 0.5f) * 64.0f);
            vtx->v.tc[1] = (s32) ((st[1] * record->unk10[1] - 0.5f) * 64.0f);
        }
    }
}
