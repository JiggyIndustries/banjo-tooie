#include "core2/1EEE770.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1[3];
    /* 0x04 */ u8 unk4;
} Unk80124A50;

typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ s32 unk8;
} Unk800BEF00;

Unk80124A50 D_80124A50[1] = {{0, {0x1E, 0x50, 0xEF}, 0x20}};
s16 D_80124A58[12] = {385, 423, 424, 425, 252, 422, 0, 0, 0, 0, 0, 0};

s32 func_80114E80(s32 map)
{
    Unk80124A50* entry;

    for (entry = D_80124A50; entry->unk0 != 0; entry++) {
        if (map == entry->unk0) {
            return entry - D_80124A50;
        }
    }
    return entry - D_80124A50;
}

void func_80114EEC(Unk80115118* arg0, s32 arg1)
{
    f32 pad;
    f32 sp28;
    f32 sp24;

    sp24 = func_80013970(arg0->unk10) * 1.5f;
    sp28 = func_80013970(arg0->unk10 * 1.5f) * 1.5f;
    if (!func_800EA068(0x20)) {
        func_800C4B90(func_800A940C(func_80110840(func_80110014(arg0->unk0))), sp24, sp28);
        arg0->unkD = TRUE;
        arg0->unk10 += 2.0f;
    }
}

void func_80114FA4(s32 arg0, Unk80115118* arg1)
{
    f32 scale;
    f32 fade;
    s32 i;
    s32 color[3];
    s32 alpha;

    if (arg1->unkC && arg1->unkE) {
        if (arg1->unk8 > 3000.0f) {
            scale = 1.0f;
        } else {
            scale = arg1->unk8 * 0.00033333333f;
        }
        fade = scale * 0.4f;
        for (i = 0; i < 3; i++) {
            color[i] = D_80124A50[arg1->unk4].unk1[i] + -D_80124A50[arg1->unk4].unk1[i] * fade;
        }
        alpha = D_80124A50[arg1->unk4].unk4 + D_80124A50[arg1->unk4].unk4 * scale;
        func_800B99CC(arg0, alpha, color);
    }
}

s32 func_801150F0(Unk80115118* arg0)
{
    return arg0->unkC;
}

void func_801150F8(void* arg0) 
{
    heap_free(arg0);
}

Unk80115118* func_80115118(s32 arg0)
{
    Unk80115118* this;
    s16* entry;
    s16 map;

    this = heap_alloc(sizeof(Unk80115118));
    this->unk0 = arg0;
    this->unk4 = func_80114E80(map_getCurrent());
    this->unkC = FALSE;
    this->unkD = FALSE;
    this->unkE = TRUE;
    this->unk10 = 0.0f;
    map = map_getCurrent();
    for (entry = D_80124A58; *entry != 0; entry++) {
        if (map == *entry) {
            this->unkE = FALSE;
            break;
        }
    }
    return this;
}

void func_801151C4(Unk80115118* arg0)
{
    f32 normal[3];
    f32 pos[3];
    f32 end[3];
    f32 floor;
    Unk800BEF00* hit;
    s32 cam;
    s32 pad;

    cam = func_8010FF80((s32*)arg0->unk0);
    func_800CA7E4(cam, pos);
    if (!func_800BEAAC(pos, &floor)) {
        ml_vec3f_assign_value(end, pos[0], pos[1] + 10000.0f, pos[2]);
        hit = (Unk800BEF00*)func_800BEF00(pos, end, normal, 0x1F00);
        arg0->unkC = (hit != NULL) ? ((hit->unk8 & 0x20000) ? TRUE : FALSE) : FALSE;
    } else {
        end[0] = pos[0];
        end[2] = pos[2];
        end[1] = pos[1] + 1000.0f;
        hit = (Unk800BEF00*)func_800BEF00(pos, end, normal, 0x1F00);
        if (hit == NULL || !(hit->unk8 & 0x20000)) {
            end[1] = floor;
        }
        if (pos[1] <= end[1]) {
            arg0->unkC = TRUE;
        } else {
            arg0->unkC = FALSE;
        }
    }
    if (arg0->unkC) {
        arg0->unk8 = end[1] - pos[1];
        func_80114EEC(arg0, cam);
    }
}

Unk80115118* func_80115324(Unk80115118* arg0, s32 arg1)
{
    arg0->unk0 = arg1;
    return defrag(arg0);
}
