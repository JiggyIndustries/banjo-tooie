#include "core2/1EA0AA0.h"

typedef struct {
    u8 unk0;
    s8 unk1;
} D_8012760C_unk;
extern D_8012760C_unk D_8012760C;
extern u8 D_8012AAF0;

typedef struct {
    u8 state;
    s8 disabled;
} LocalState;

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
s16 D_8011A910[16] = {0, 0, 32, 31, 100, 101, 102, 126, 130, 0, 0, 0, 0, 0, 0, 0};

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
    _gcgoto_entrypoint_8(0, 0);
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
    func_80015178(value);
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

s32 func_800C75A0(s32 arg0)
{
    return D_8011A910[arg0];
}

u8 func_800C75B4(void) {
    return D_8012760C.unk0;
}

void func_800C75C0(void)
{
    func_800C77DC(1);
    func_800FC81C();
}

void func_800C75E8(void)
{
    D_8012760C.unk0 = 0;
    D_8012760C.unk1 = 0;
    func_800C77DC(1);
}

void func_800C7618(s32 arg0, s32 arg1)
{
    if (arg1 != 0) {
        if (func_800FCCD4(arg0)) {
            if (arg1 == 1) {
                func_800FCDE0(arg0, 0, 1.5f);
            } else {
                func_800FCDE0(arg0, -1, 1.5f);
            }
            func_800FCAE0(arg0, arg1, 1000);
        } else {
            func_800FC660(arg0);
            func_800FC788(arg0, 1);
        }
    } else {
        func_800FCAE0(arg0, arg1, 1000);
        func_800FCA90(arg0);
        func_800FC788(arg0, 0);
    }
}

void func_800C76E8(void)
{
    if (D_8012760C.unk1 == 0) {
        switch (D_8012760C.unk0) {
            case 0:
            case 1:
                break;
            default:
                func_800C7618(func_800C75A0(D_8012760C.unk0), 1);
                func_800FECB8(0xA);
                break;
        }
    }
    D_8012760C.unk1++;
}

void func_800C775C(void)
{
    if (D_8012760C.unk1 == 1) {
        switch (D_8012760C.unk0) {
            case 0:
            case 1:
                break;
            default:
                func_800C7618(func_800C75A0(D_8012760C.unk0), -1);
                func_800FEC60(0xA);
                break;
        }
    }
    D_8012760C.unk1--;
    if (D_8012760C.unk1 < 0) {
        D_8012760C.unk1 = 0;
    }
}

// Switch the zone music layer to new_state; state 1 is the main theme.
void func_800C77DC(s32 new_state)
{
    switch ((*(LocalState *) &(*(u8 *)&D_8012760C)).state) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_800C7618(func_800C75A0((*(LocalState *) &(*(u8 *)&D_8012760C)).state), 0);
            break;
        case 1:
        default:
            if (!(*(LocalState *) &(*(u8 *)&D_8012760C)).disabled)
                func_800FEC60(10);
    }
    (*(LocalState *) &(*(u8 *)&D_8012760C)).state = new_state;
    if (!(*(LocalState *) &(*(u8 *)&D_8012760C)).disabled) {
        switch ((*(LocalState *) &(*(u8 *)&D_8012760C)).state) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                func_800C7618(func_800C75A0((*(LocalState *) &(*(u8 *)&D_8012760C)).state), -1);
                break;
            case 1:
            default:
                func_800FECB8(10);
        }
    }
}

void func_800C78CC(u32 arg0)
{
    if (arg0 != 0) {
        func_800C76E8();
        return;
    }
    func_800C775C();
}

void func_800C7900(void) 
{
    s32 sp1C;
    s32 temp_v0;

    if ((D_8012760C.unk1 == 0) && ((s32)D_8012760C.unk0 >= 2) && (func_8001210C(3) != 0))
    {
        temp_v0 = func_800C75A0(D_8012760C.unk0);
        sp1C = temp_v0;
        if (func_800FCCD4(temp_v0) == 0)
        {
            func_800C7618(sp1C, -1);
        }
    }
}
