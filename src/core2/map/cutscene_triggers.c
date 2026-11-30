#include "core2/map/cutscene_triggers.h"

u8 D_8012AAF0;

void func_800C72C0(Struct_8011A8A0* arg0);
void func_800C72E4(Struct_8011A8A0* arg0);
void func_800C72EC(Struct_8011A8A0* arg0);
void func_800C7310(Struct_8011A8A0* arg0);
void func_800C7290(Struct_8011A8A0* arg0);
void func_800C7230(Struct_8011A8A0* arg0);
void func_800C725C(Struct_8011A8A0* arg0);

Struct_8011A8A0 D_8011A8A0[5] = {{593, NULL, func_800C72C0, func_800C72E4, NULL}, {534, NULL, func_800C72EC, func_800C7310,
    NULL}, {596, NULL, func_800C7290, NULL, NULL}, {595, NULL, func_800C7230, NULL,
    NULL}, {594, NULL, func_800C725C, NULL, NULL}};
u8 D_8011A904 = 1;
static u32 D_8011A904_rest[2] = {0x0, 0x0};

f32 func_800C71B0(Struct_8011A8A0* arg0, f32 arg1)
{
    f32 ret;
    u32 value = arg0->prop->unk6_7;

    if (value == 50) {
        ret = arg1;
    } else {
        ret = ml_map_f(value, 50.0f, 100.0f, 0.0f, 1.0f);
    }
    return ret;
}

void func_800C7230(Struct_8011A8A0* arg0)
{
    func_800FF01C(func_800C71B0(arg0, 0.2f));
}

void func_800C725C(Struct_8011A8A0* arg0)
{
    func_800C4308(func_800C71B0(arg0, 0.51f), 1.0f);
}

void func_800C7290(Struct_8011A8A0* arg0)
{
    func_800FC9B4(1, func_800C71B0(arg0, 0.2f));
}
void func_800C72C0(Struct_8011A8A0* arg0)
{
    if (D_8011A904 != 0)
    {
        D_8011A904 = 0;
        arg0->prop = NULL;
    }
}

void func_800C72E4(Struct_8011A8A0* arg0)
{
}
void func_800C72EC(Struct_8011A8A0* arg0)
{
    if (D_8011A904 != 0) {
        D_8011A904 = 0;
        arg0->prop = NULL;
    }
}

void func_800C7310(Struct_8011A8A0* arg0)
{
    _gcgoto_entrypoint_8(NULL, NULL);
}

s32 func_800C7338(s32 arg0)
{
    f32 sp1C[3];

    if (_gccubesearch_entrypoint_3(arg0, sp1C) != 0)
    {
        return 1;
    }
    return 0;
}

void func_800C7364(s32 arg0, s32 arg1, s32* arg2)
{
    if ((func_800C7338(arg0) != 0) && (*arg2 == 0))
    {
        *arg2 = arg1;
    }
}

void func_800C73A4(void)
{
    Struct_8011A8A0* entry;
    s32 value;

    entry = D_8011A8A0;
    func_800FF000(0);
    func_800FC9B4(0, 0.0f);
    for (; entry != D_8011A8A0 + 5; entry++) {
        if ((entry->prop = _gccubesearch_entrypoint_14(entry->unk0, NULL)) != NULL && entry->unk8 != NULL) {
            entry->unk8(entry);
        }
    }
    value = 0;
    func_800C7364(0x7B, 1, &value);
    func_800C7364(0x7C, 2, &value);
    func_800C7364(0x7D, 3, &value);
    func_800C7364(0x7E, 4, &value);
    func_800C7364(0x7F, 5, &value);
    if (value == 0) {
        value = 2;
    }
    viMgr_setRetracesPerFrame(value);
}

void func_800C7494(void)
{
    Struct_8011A8A0* entry;

    if (D_8012AAF0) {
        for (entry = D_8011A8A0; entry != D_8011A8A0 + 5; entry++) {
            if (entry->prop != NULL && entry->unkC != NULL) {
                entry->unkC(entry);
            }
        }
    }
}

void func_800C7500(void)
{
    Struct_8011A8A0* entry;

    for (entry = D_8011A8A0; entry != D_8011A8A0 + 5; entry++) {
        if (entry->prop != NULL && entry->unk10 != NULL) {
            entry->unk10(entry);
        }
    }
    func_800C4308(0.0f, 1.0f);
}

void func_800C7574(s32 arg0, s32 arg1)
{
    if (arg1 == 2)
    {
        D_8012AAF0 = 1;
        return;
    }
    D_8012AAF0 = 0;
}
