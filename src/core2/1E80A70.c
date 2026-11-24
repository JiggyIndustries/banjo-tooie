#include "core2/1E80A70.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    s16 mapValue;
    u8 unk12;
    u8 entranceIndex;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    s8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
} D_80127630_unk;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} Unk80127670;

extern u8 D_8012762C;
extern D_80127630_unk D_80127630;
extern s32 D_80127650;

extern GraphicsBuffers D_80127658;
extern Unk80127670 D_80127670;
extern s32 D_80127674;
extern void* D_801276BC;
typedef struct
{
    Viewport* unk0;
    f32* unk4;
    f32 unk8;
} unk_D_80127688;
extern unk_D_80127688 D_80127688[];

extern s16 D_80127632;

s32 D_8011A3F0 = 0;
s32 D_8011A3F4 = 600;
s32 D_8011A3F8[8] = {2, 9, 1, 5, 0, 1, 6, -1};
s32 D_8011A418 = 0;
static u32 D_8011A418_rest[1] = {0x0};
s16 D_8011A420[10][4] = {{0, 0, 2, 2}, {0, 0, 2, 1}, {0, 1, 2, 1}, {0, 0, 1, 1}, {1, 0, 1, 1}, {0, 1, 1,
    1}, {1, 1, 1, 1}, {0, 0, 1, 2}, {1, 0, 1, 2}, {0, 0, 0, 0}};

GraphicsBuffers* graphics_getGraphicsBuffer()
{
    return &D_80127658;
}

void func_800A718C(void)
{
    func_800E3BFC(0.0f, 0.0f, 0.0f);
    func_800E3C58(-30.0f, 30.0f, 0.0f);
    func_800E3900(6e+03f);
    func_800E3CE8();
}

void func_800A71E0(void)
{
    s32 i;

    func_800D58CC();
    func_8001A570();
    func_8001B840();
    for (i = 0; i < 0xF; i++)
    {
        func_8001B518(1);
        func_800DF874();
        _cosectionstor_entrypoint_2();
        func_800C9484();
        func_800B5E3C();
        func_800D58AC();
        func_800E4C7C();
        func_800CA174();
        func_800FCD5C();
        func_800A9D00();
        func_800C9484();
        func_800B4380();
        func_8008BA5C();
        func_800DA1E0();
        inventory_defrag();
    }
}

void func_800A72A4(s32 map, s32 exit, s32 arg2, s32 arg3)
{
    s32 level = D_8012762C;
    s32 newLevel = _gcsectionDll_entrypoint_4(map);

    func_800E96E0();
    _gcsectionDll_entrypoint_1(1);
    if (arg3 != 0 || arg2 != 0 || newLevel != level)
    {
        _gclevel_entrypoint_1();
        if (arg3 != 0)
        {
            _gcgame_entrypoint_1();
            _gcgame_entrypoint_0(1);
        }
        _gclevel_entrypoint_0(map, exit);
    }
    _gcsectionDll_entrypoint_0(map, exit);
    func_801101C0();
    func_800A8D70(map, exit);
    func_80081724();
    func_800EA0CC(map, exit, 0);
    func_800A718C();
}

void func_800A7380(s32 arg0)
{
    func_800EA0A8();
    func_800A8F68();
    func_800C2AB8();
    func_800FB968();
    func_8001A2B0();
    func_800D6C64();
    func_800D58CC();
    func_8008B768();
    func_80081724();
    if (arg0 != 0)
    {
        func_800A71E0();
    }
}

// Draws the scene once per viewport, then HUD and writeback.
void func_800A73F4(s32 unk_0, s32 unk_1)
{
    s32 start_4;
    s32 start_8;
    start_4 = *(s32 *) ((s8 *) &D_80127658 + 4);
    start_8 = *(s32 *) ((s8 *) &D_80127658 + 8);
    func_800A8670();
    func_800A9378();
    func_800F5184();
    func_800A8BA8(&D_80127658, unk_1);
    if (func_800A8BD4(&D_80127658, -1, unk_1) != 0) {
        do {
            func_800E9F20(func_800A89F8(), unk_1);
        } while (func_800A8BD4(&D_80127658, -1, unk_1) != 0);
    }
    func_800A8CCC(&D_80127658, unk_1);
    if (D_80127632 == 5) {
        func_800A9AA4(&D_80127658);
    }
    if (func_800EA358() != 0) {
        func_800EB51C(3, &D_80127658);
    }
    func_800C0984(&D_80127658);
    func_800C9358(&D_80127658, unk_1);
    func_800C0130(&D_80127658);
    if (func_800EA358() != 0) {
        func_800EB51C(4, &D_80127658);
    }
    func_800FA508(&D_80127658);
    func_800B7448(&D_80127658);
    func_800C940C(&D_80127658, unk_1);
    func_800E7EF4(&D_80127658);
    osWritebackDCache(start_4, ((s32) (*(s32 *) ((s8 *) &D_80127658 + 4) - start_4) >> 6) << 6);
    osWritebackDCache(start_8, ((s32) (*(s32 *) ((s8 *) &D_80127658 + 8) - start_8) >> 4) * 0x10);
    func_800F51A8();
    func_800D36A8();
    func_800FFC90();
    // Matching: the "* 0" argument is needed for the match.
    func_800A89BC((((s32) (*(s32 *) ((s8 *) &D_80127658 + 8) - start_8) >> 4) * 0x10) * 0);
}

void func_800A7584(s32 arg0, s32 arg1)
{
    D_80127630.unk1A = arg0 + 1;
    D_80127630.unk1B = arg1;
}

void func_800A759C(s32 mode, s32 arg1)
{
    s32 prevMode = D_80127630.unk2;

    if ((D_80127630.unk2 == 3 && mode != 4) || (D_80127630.unk2 == 4 && mode != 3))
    {
        func_800C9B84();
    }
    if (D_80127630.unk2 == 4 && mode != 4)
    {
        func_800C0920();
    }
    if (D_80127630.unk2 == 5)
    {
        func_800A9AF8();
    }
    D_80127630.unk2 = mode;
    switch (D_80127630.unk2)
    {
        case 2:
            func_800EA148(3);
            break;
        case 5:
            func_800A9998();
        case 3:
            if (prevMode != 4)
            {
                func_800EA148(2);
            }
            if (arg1 != 0 && D_80127630.unk17 == 0)
            {
                func_800C9598();
            }
            D_80127630.unkC = 0.0f;
            break;
        case 4:
            func_800EA334(0);
            func_8001608C();
            func_800C08F8();
            break;
    }
}

void func_800A76F4(s32 mode)
{
    s32 unk16;
    s32 unk15;
    s32 transition;
    s32 map;
    s32 exit;
    s32 prevMode;

    func_800FB968();
    _glintrosyncDll_entrypoint_0(D_80127630.mapValue);
    func_8001A2B0();
    unk16 = D_80127630.unk16;
    unk15 = D_80127630.unk15;
    transition = D_80127630.unk14;
    map = D_80127630.mapValue;
    exit = D_80127630.entranceIndex;
    prevMode = D_80127630.unk0;
    D_80127630.unk16 = 0;
    D_80127630.unk15 = 0;
    D_80127630.unk14 = 0;
    D_80127630.mapValue = 0;
    D_80127630.entranceIndex = 0;
    func_800A759C(2, 0);
    D_80127630.unk1C = mode;
    func_800A5CF0(0);
    if ((func_800DA9E4(FLAG2_647_UNK, 0) == 0 || _gcsectionDll_entrypoint_4(D_80127630.mapValue) == D_8012762C) && flag_getValue(FLAG2_650_UNK) == 0)
    {
        _cosectionstor_entrypoint_3(map_getCurrent());
    }
    func_800A7380(1);
    func_800A72A4(map, exit, unk15, unk16);
    func_800A5CF0(1);
    func_800A5C94();
    func_80081724();
    _glintrosyncDll_entrypoint_1();
    D_80127630.unk0 = prevMode;
    D_80127630.unk1C = 2;
    func_800A759C(mode, transition);
    func_80015768();
}

void func_800A7840(s32 arg0)
{
    Gfx* gfxStart;
    Gfx* gfxEnd;

    func_8001A4B8(&D_80127658);
    if (D_80127630.unk4 != 0)
    {
        func_8001A4B8(&D_80127658);
    }
    gfxStart = D_80127658.gfx;
    func_800A73F4(func_80014F58(), arg0);
    if (D_80127630.unk4 == 0)
    {
        gfxEnd = D_80127658.gfx;
        func_80015410();
        if (D_80127650 == 0 && func_8001BD50(0.4f) != 0)
        {
            func_800A7FD4();
        }
        func_800E82EC();
        func_8001A270((s32)gfxStart, (s32)gfxEnd);
    }
    func_80015878();
    func_800E4628();
    D_80127630.unk4 = 0;
    D_80127650 = 0;
}

void func_800A791C(s32 arg0, s32 arg1, s32 arg2)
{
    func_800A79D4(arg0, arg1);
    func_800A7A90(arg2);
    func_800A7B18(1U);
}

void func_800A794C(s32 map, s32 exit, s32 transition)
{
    func_800FE8EC(map);
    func_800A7A18(map, exit);
    func_800A7A90(transition);
    func_800A7B18(1);
}

void func_800A7990(s32 map, s32 exit, s32 transition)
{
    func_800FE8EC(map);
    func_800A7A6C(map, exit);
    func_800A7A90(transition);
    func_800A7B18(1);
}

void func_800A79D4(s32 map, s32 exit)
{
    func_800FE4E4();
    D_80127630.unk16 = 1;
    D_80127630.unk15 = 0;
    D_80127630.mapValue = map;
    D_80127630.entranceIndex = exit;
}

void func_800A7A18(s32 map, s32 exit)
{
    func_800FE8EC(map);
    D_80127630.unk16 = 0;
    D_80127630.unk15 = 1;
    D_80127630.mapValue = map;
    D_80127630.entranceIndex = exit;
}

void func_800A7A5C(void) 
{
    D_80127630.unk18 = 1;
}

void func_800A7A6C(s32 map, s32 exit)
{
    D_80127630.unk16 = 0;
    D_80127630.mapValue = map;
    D_80127630.entranceIndex = exit;
    D_80127630.unk15 = D_80127630.unk18;
    D_80127630.unk18 = 0;
}

void func_800A7A90(s32 transition)
{
    D_80127630.unk14 = transition;
    D_80127630.unk17 = 0;
    if (transition != 0 && func_800C9510() == 0)
    {
        func_800C9610();
    }
}

void func_800A7AD4(s32 transition, s32 style)
{
    D_80127630.unk14 = transition;
    D_80127630.unk17 = style;
    if (transition != 0 && func_800C9510() == 0)
    {
        func_800C964C(style);
    }
}

//Set Warp Bit To On
void func_800A7B18(u32 warpVal)
{
    D_80127630.unk12 = warpVal;
}

void func_800A7B24(void)
{
    func_800A759C(2, 0);
    func_80013430();
    func_800B5DF4();
    func_800CA060();
    func_800DF35C();
    func_800A7380(0);
    _gcsectionDll_entrypoint_1(0);
    _gclevel_entrypoint_1();
    _gcgame_entrypoint_1();
    func_8008B64C();
    func_800FB908();
    func_800C2A90();
    func_800A8710();
    func_800E4290();
    _glcutDll_entrypoint_2();
}

void func_800A7BB8(s32 map)
{
    func_800A5CF0(1);
    D_80127630.unk12 = 0;
    D_80127630.mapValue = D_80127630.entranceIndex = D_80127630.unk14 = D_80127630.unk17 = D_80127630.unk15 = D_80127630.unk16 = 0;
    D_80127630.unk1A = 0;
    D_80127630.unk1B = 0;
    D_80127630.unk4 = 0;
    func_800A8240();
    func_800DA238();
    func_800DA268();
    _glglobaldata_entrypoint_0();
    _glglobalsettings_entrypoint_1();
    _glgamedata_entrypoint_0();
    func_800D3970();
    func_800E4278();
    func_800A861C();
    func_800C2A08();
    func_800FB808();
    _glcutDll_entrypoint_3();
    func_800CA098();
    func_800D34A0();
    func_800B5DD4();
    func_800133A0();
    func_800DF38C();
    func_8008B610();
    rand_setInitSeed();
    func_8001A290();
    func_800D8F84();
    _gsattract_entrypoint_4();
    func_800EBB5C();
    _gcgame_entrypoint_0(0);
    D_80127630.unk2 = 2;
    D_80127630.unk8 = 0.0f;
    func_800D8FA0(0);
    _gclevel_entrypoint_0(map, 0);
    _gcsectionDll_entrypoint_0(map, 0);
    func_800A71E0();
    func_800A72A4(map, 0, 0, 0);
    D_80127630.unk0 = 0;
    func_800A759C(3, 1);
}

void func_800A7D30(void)
{
    if (D_80127630.unk8 == 0.0f)
    {
        func_800D8FA0(0);
    }
    else
    {
        func_800D8FA0(func_80014F4C());
    }
}

s32 func_800A7D84(void)
{
    s32 sp1C;
    s32 temp_v0;

    D_80127630.unk8 += time_getDelta();


    if (func_800C9510() == 0)
    {

        temp_v0 = D_80127630.unk12;
        D_80127630.unk12 = 0U;
        if (temp_v0 != 0)
        {
            switch (temp_v0)
            {
            case 1:
                func_800A76F4(3);
                return 0;
            case 2:
                func_800A76F4(D_80127630.unk2);
                return 0;
            case 3:
                func_800A9924(D_80127630.mapValue, D_80127630.entranceIndex);
                func_800A76F4(5);
                return 0;
            }
        }
        temp_v0 = D_80127630.unk1A;
    }

    if (D_80127630.unk1A != 0)
    {
        func_800A759C(D_80127630.unk1A - 1, D_80127630.unk1B);
        D_80127630.unk1A = 0U;
    }
    sp1C = func_800EA170();

    if ((D_8011A3F4 != 0) && (D_8011A3F0 == 0))
    {
        func_800A8278();
    }
    func_800C7900();
    func_800C427C();
    func_800FB968();
    switch (D_80127630.unk2)
    {
        case 5:
            func_800A9A14();
            break;
        case 3:
            D_80127630.unkC += time_getDelta();
            if ((0.6f < D_80127630.unkC) && (func_800C0A34() != 0))
            {
                func_800A759C(4, 0U);
            }
            else if (sp1C == 0)
            {
                func_800A759C(3, 1U);
            }
            break;
        case 4:
            if (func_800C0948() != 0)
            {
                func_800EA334(1);
                func_800EA34C(1);
                func_800A759C(3, 0U);
                func_800FFC14();
                func_800F8850();
            }
    }
    if (func_800A819C() != 0)
    {
        func_800CA0A8();
    }
    func_800C92A8();
    return 1;

}

void func_800A7FB4(s32 arg0, s32 arg1)
{
    func_800A7584(arg0,arg1);
}


void func_8001B84C(void);
void func_8001B840(void);
void defragment_overlays(void);
void func_8001B518(s32);
void func_801015C8(void);
void func_80017840(void);
void func_800D8674(void);
void func_8008BA5C(void);
void func_800B5A6C(void);
void func_800A5654(void);
void func_800DF874(void);
void func_800A95C4(void);
void func_800F86D8(void);
void func_800F91EC(void);
void func_800B562C(void);
void func_800BD600(void);
void func_800CCFEC(void);
void func_800A5D6C(void);
void func_800B5E3C(void);
void func_800DA1E0(void);
void func_8010E030(void);
void func_800C075C(void);
void func_800C08C0(void);
void func_801005B8(void);
void func_800D6D68(void);
void func_80100E54(void);
void func_800BFFF4(void);
void func_800C9074(void);
void func_800DBB64(void);
void func_800E8B3C(void);
void func_800A86D8(void);
void func_800EE670(void);
void func_800ABA20(void);
void func_800FA608(void);
void func_800E8A20(void);
void func_800A9D00(void);
void func_800C9484(void);
void func_800B4380(void);
void func_800EB7A8(void);
void func_800D88C0(void);
void func_800FFE08(void);
void func_8001B858(void);

// do_tidy
void func_800A7FD4(void) {
    D_80127650 = 1;
    func_8001B84C();
    func_8001B840();
    defragment_overlays();
    func_8001B518(0);
    func_801015C8();
    func_80017840();
    func_800D8674();
    func_8008BA5C();
    func_800B5A6C();
    func_800A5654();
    func_800DF874();
    func_800A95C4();
    func_800F86D8();
    func_800F91EC();
    func_800B562C();
    func_800BF58C();
    func_800BD600();
    func_800CCFEC();
    func_800A5D6C();
    func_800B5E3C();
    func_800DA1E0();
    inventory_defrag();
    func_8010E030();
    func_800C075C();
    if (D_80127630.unk2 == 4) {
        func_800C08C0();
    }
    func_801005B8();
    func_800D6D68();
    func_80100E54();
    func_800BFFF4();
    func_800C9074();
    func_800DBB64();
    func_800E8B3C();
    func_800A86D8();
    func_800EE670();
    func_800ABA20();
    func_800FA608();
    func_800E8A20();
    func_800A9D00();
    func_800C9484();
    func_800B4380();
    func_800EB7A8();
    func_800D88C0();
    func_800FFE08();
    func_8001B858();
}

void func_800A8168(void) {
    D_80127630.unk4 = 1;
}

s16 func_800A8178(void) {
    return D_80127630.unk4;
}

s16 func_800A8184(void) {
    return D_80127630.unk2;
}

u8 func_800A8190(void) {
    return D_80127630.unk1C;
}

int func_800A819C(void) {
    return D_80127630.unk2 == 3 || D_80127630.unk2 == 5;
}

int func_800A81C4(void) {
    s32 a, b;
    if (D_80127630.mapValue == 0) {
        return 0;
    }
    a = _gcsectionDll_entrypoint_4(D_80127630.mapValue);
    b = _gcsectionDll_entrypoint_4(map_getCurrent());
    return b != a && D_80127630.unk6 == 0;
}

void func_800A8230(void) {
    D_80127630.unk6 = 1;
}

void func_800A8240(void) {
    D_80127630.unk6 = 0;
}

s16 func_800A824C(void) {
    return D_80127630.unk6;
}

f32 func_800A8258(void) {
    return D_80127630.unk8;
}

int func_800A8264(void) {
    return D_80127630.unk12 != 0;
}

void func_800A8278(void)
{
    s32 i;
    s32 next;
    s32 buttons[14];

    D_8011A3F4--;
    func_80015E80(0, buttons);
    func_80015F28(0, &buttons[6]);
    func_80015FFC(0, &buttons[9]);
    buttons[13] = func_80015F84(0);
    next = D_8011A3F8[D_8011A418];
    if (buttons[next] == 1)
    {
        D_8011A418++;
    }
    for (i = 0; i < 14; i++)
    {
        if (i != next && buttons[i] == 1)
        {
            D_8011A418 = 0;
            break;
        }
    }
    if (D_8011A3F8[D_8011A418] == -1)
    {
        D_8011A3F0 = 1;
    }
}

s32 func_800A8380(s32 index)
{
    s32 base;

    if (D_80127670.unk8 == 0)
    {
        base = 1;
    }
    else
    {
        base = 7;
    }
    switch (D_80127670.unk0)
    {
        case 2:
            return base + index;
        case 3:
            if (base == 1)
            {
                return (index != 0) ? index + 4 : base;
            }
            return (index != 0) ? (index + 1) * 2 : base;
        case 4:
            return index + 3;
    }
    return 0;
}

void func_800A8424(s32 layout, s32* x, s32* y, s32* w, s32* h)
{
    *x = D_8011A420[layout][0] * D_80127670.unkC;
    if (D_8011A420[layout][0] == 1)
    {
        *x += 1;
    }
    *y = D_8011A420[layout][1] * D_80127670.unk10;
    if (D_8011A420[layout][1] != 0)
    {
        *y += 1;
    }
    *w = D_8011A420[layout][2] * D_80127670.unkC;
    if (D_8011A420[layout][2] == 1)
    {
        *w -= 1;
    }
    *h = D_8011A420[layout][3] * D_80127670.unk10;
    if (D_8011A420[layout][3] == 1)
    {
        *h -= 1;
    }
}

void func_800A84EC(s32 index, s32 layout)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    if (D_80127688[index].unk0 != NULL)
    {
        func_800158E4(D_80127688[index].unk0);
    }
    func_800A8424(layout, &x, &y, &w, &h);
    D_80127688[index].unk0 = func_8001592C(x, y, w, h);
    D_80127688[index].unk8 = 40.0f;
    if (D_80127688[index].unk4 != NULL)
    {
        func_80015CE8(D_80127688[index].unk0, D_80127688[index].unk4);
    }
    func_800C54CC(index, 40.0f, 1.0f);
}

void func_800A85A8(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (D_80127688[i].unk0 != NULL)
        {
            func_800A84EC(i, func_800A8380(i));
        }
    }
    func_800A84EC(4, 0);
}

void func_800A861C(void)
{
    D_80127670.unk8 = 0;
    D_80127688[4].unk4 = func_800CA334();
    func_800E42B4(D_80127688[4].unk4);
    func_800A84EC(4, 0);
    func_800C5464();
    func_800A89BC(4);
}

void func_800A8670(void)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        if (D_80127688[i].unk0 != NULL && D_80127688[i].unk4 != NULL)
        {
            func_800C54F0(i);
        }
    }
}

void func_800A86D8(void)
{
    if (D_801276BC != 0)
    {
        D_801276BC = func_800CA384(D_801276BC);
    }
}

void func_800A8710(void)
{
    s32 i;

    func_800CA364(D_80127688[4].unk4);
    D_80127688[4].unk4 = NULL;
    for (i = 0; i < 5; i++)
    {
        if (D_80127688[i].unk0 != NULL)
        {
            func_800158E4(D_80127688[i].unk0);
            D_80127688[i].unk0 = NULL;
        }
    }
}

s32 func_800A877C(s32 index)
{
    if (D_80127688[index].unk0 != NULL)
    {
        return TRUE;
    }
    if (index >= D_80127670.unk0)
    {
        D_80127670.unk0 = index + 1;
        func_800A85A8();
    }
    func_800A84EC(index, func_800A8380(index));
    return TRUE;
}

s32 func_800A87FC(s32 index)
{
    s32 i;

    if (D_80127688[index].unk0 == NULL)
    {
        return FALSE;
    }
    func_800158E4(D_80127688[index].unk0);
    D_80127688[index].unk0 = NULL;
    D_80127688[index].unk4 = NULL;
    if (index + 1 == D_80127670.unk0)
    {
        D_80127670.unk0 = 0;
        for (i = 0; i < 4; i++)
        {
            if (D_80127688[index].unk0 != NULL)
            {
                D_80127670.unk0++;
            }
        }
        func_800A85A8();
    }
    if (D_80127670.unk0 == 0)
    {
        func_800E42B4(D_801276BC);
    }
    return TRUE;
}

f32* func_800A88C4(s32 index, f32* arg1)
{
    f32* prev;

    if (D_80127688[index].unk0 == NULL)
    {
        return NULL;
    }
    prev = D_80127688[index].unk4;
    D_80127688[index].unk4 = arg1;
    func_80015CE8(D_80127688[index].unk0, arg1);
    if (index == D_80127670.unk4)
    {
        func_800E42B4(D_80127688[index].unk4);
    }
    return prev;
}

f32* func_800A8948(s32 arg0)
{
    s32 temp_v0;

    if (D_80127688[arg0].unk0 == 0)
    {
        return 0;
    }
    temp_v0 = D_80127688[arg0].unk4;
    D_80127688[arg0].unk4 = 0;
    return temp_v0;
}

f32* func_800A8984(s32 arg0)
{
    return D_80127688[arg0].unk4;
}

s32 func_800A89A0(s32 arg0) 
{
    return D_80127688[arg0].unk0;
}

void func_800A89BC(s32 arg0)
{
    D_80127674 = arg0;
    func_800E42B4(D_80127688[arg0].unk4);
}

s32 func_800A89F8()
{
    return D_80127674;
}

void func_800A8A04(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    func_80015CC0(D_80127688[arg0].unk0, arg1, arg2, arg3, arg4);
}

void func_800A8A44(s32 index, s32* x, s32* y, s32* w, s32* h)
{
    func_800A8424(func_800A8380(index), x, y, w, h);
}

void func_800A8A88(s32 index, f32 arg1)
{
    D_80127688[index].unk8 = arg1;
    if (D_80127688[index].unk4 != NULL)
    {
        func_800CA558(D_80127688[index].unk4, arg1);
    }
}

f32 func_800A8AD4(s32 arg0) 
{
    return D_80127688[arg0].unk8;
}

f32 func_800A8AF0(s32 arg0)
{
    return func_80015D14(D_80127688[arg0].unk0);
}

void func_800A8B24(Gfx** gfx, s32 arg1)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    Viewport* viewport = D_80127688[D_80127670.unk4].unk0;

    func_80015CC0(viewport, &x, &y, &w, &h);
    func_800E7FB0(x, y, w, h);
    func_800E7EC0(gfx);
    func_800157EC(viewport, gfx);
}

void func_800A8BA8(Gfx** arg0, s32 arg1)
{
    D_80127674 = -1;
    func_800E7E70(arg0);
}

s32 func_800A8BD4(Gfx** gfx, s32 arg1, s32 arg2)
{
    if (arg1 >= 0)
    {
        D_80127670.unk4 = arg1 - 1;
    }
    if (D_80127670.unk4 >= 0 && D_80127688[D_80127670.unk4].unk4 != NULL)
    {
        func_800C5668(D_80127670.unk4, gfx);
    }
    for (D_80127670.unk4++; D_80127670.unk4 < 4; D_80127670.unk4++)
    {
        if (D_80127688[D_80127670.unk4].unk0 != NULL)
        {
            break;
        }
    }
    if (D_80127670.unk4 >= 4)
    {
        return FALSE;
    }
    func_800A89BC(D_80127670.unk4);
    func_800A8B24(gfx, arg2);
    return TRUE;
}

void func_800A8CCC(Gfx** arg0, s32 arg1)
{
    func_800A89BC(4);
    func_800A8B24(arg0, arg1);
}

void func_800A8D00(s32 width, s32 height)
{
    if (width != D_80127670.unkC * 2 || height != D_80127670.unk10 * 2)
    {
        D_80127670.unkC = width / 2;
        D_80127670.unk10 = height / 2;
        func_800A85A8();
    }
}
