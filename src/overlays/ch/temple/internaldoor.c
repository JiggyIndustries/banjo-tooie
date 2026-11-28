#include "ch/temple/internaldoor.h"

typedef struct {
    /* 0x0 */ u16 sfx;
    /* 0x4 */ f32 height;
} TempleInternalDoorInfo;

void func_80800178_chtempleinternaldoor(Actor* arg0);

extern u8 D_8012762C;

void chtempleinternaldoor_update(Actor* arg0);
void func_8080000C_chtempleinternaldoor(Actor* arg0);
s32 chtempleinternaldoor_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001C0_chtempleinternaldoor = {172, 694, 0x840, 1, NULL, chtempleinternaldoor_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_8080000C_chtempleinternaldoor,
    actor_new, {{-32768, 9218}}, chtempleinternaldoor_eventHandler, NULL};
TempleInternalDoorInfo D_80800208_chtempleinternaldoor[13] = {{0x83F, 1.9e+02f}, {0x840, 1.9e+02f}, {0x841, 205.0f}, {0x842, 1.5e+02f}, {0x843,
    1.5e+02f}, {0x844, 1.5e+02f}, {0x845, 1.5e+02f}, {0x846, 1.5e+02f}, {0x847, 1.5e+02f},
    {0x848, 1.5e+02f}, {0x850, 1.5e+02f}, {0x84F, 1.5e+02f}, {0, 0.0f}};

ActorData* chtempleinternaldoor_entrypoint_0(void)
{
    return &D_808001C0_chtempleinternaldoor;
}

void func_8080000C_chtempleinternaldoor(Actor* arg0)
{
    s32 index;
    s32 arg;
    f32 height;

    index = arg0->unk74_7 - 0x32;
    switch (index) {
        case 0:
            arg = 0;
            break;

        case 1:
        case 10:
        case 11:
            if (D_8012762C == LEVEL_1B_MULTIPLAYER) {
                arg = 0;
            } else {
                func_80101FDC(arg0, 4);
                arg = 0;
            }
            break;

        default:
            arg = 0x1060A;
            break;
    }
    height = D_80800208_chtempleinternaldoor[index].height;
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, height, arg, -1)) {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_7(arg0, 5.0f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}

// func_808000F8_chtempleinternaldoor
void chtempleinternaldoor_update(Actor* arg0)
{
    _chdoor_update(arg0);
    if (arg0->unk70_10 == 1) {
        _chdoormake_entrypoint_7(arg0, 5.0f);
    }
}

// func_80800138_chtempleinternaldoor
s32 chtempleinternaldoor_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 0x95) {
        func_80800178_chtempleinternaldoor(arg0);
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

void func_80800178_chtempleinternaldoor(Actor* arg0)
{
    s32 index;

    index = arg0->unk74_7 - 0x32;
    func_80103140(arg0, D_80800208_chtempleinternaldoor[index].sfx, arg0->unk0->unk16);
}
