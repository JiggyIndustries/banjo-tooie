#include "core2/1E6E870.h"

s32 func_80094F80(void)
{
	return 0x20;
}

f32 func_80094F88(PlayerState* arg0, s32 arg1)
{
    switch (arg1)
    {
    case 0:
        return player_getLeftEyelidHeight(arg0);
    case 1:
        return player_getRightEyelidHeight(arg0);
    case 2:
        return 0.0f;
    case 3:
        return 0.0f;
    }
    return 0.0f;
}

void func_80095004(PlayerState* arg0, s32 arg1, f32 arg2)
{
    switch (arg1)
    {
    case 0:
        player_setLeftEyelidHeight(arg0, arg2);
        break;
    case 1:
        player_setRightEyelidHeight(arg0, arg2);
        break;
    case 2:
        break;
    case 3:
        break;
    }
}

void func_80095068(PlayerState* arg0)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        arg0->unk78[i].unk0 = 1.0f;
        arg0->unk78[i].unk4 = 0;
        func_80095004(arg0, i, 0.0f);
    }
}

void func_800950FC(PlayerState* arg0, s32 arg1, f32 arg2)
{
    arg0->unk78[arg1].unk4 = 1;
    arg0->unk78[arg1].unk0 = arg2;
}

void func_80095124(PlayerState* arg0, s32 arg1, f32 arg2)
{
    arg0->unk78[arg1].unk4 = 5;
    arg0->unk78[arg1].unk0 = arg2;
}

void func_8009514C(PlayerState* arg0)
{
    func_80095124(arg0, 0, 0.09f);
    func_80095124(arg0, 1, 0.09f);
}

void func_8009518C(PlayerState* arg0, s32 arg1, f32 arg2)
{
    arg0->unk78[arg1].unk4 = 4;
    arg0->unk78[arg1].unk0 = arg2;
}

void func_800951B4(PlayerState* arg0)
{
    func_8009518C(arg0, 0, 0.034f);
    func_8009518C(arg0, 1, 0.034f);
}

// Per-frame update of the four blink channels.
void func_800951F4(PlayerState* player)
{
    s32 i;
    f32 delta_time;
    f32 value;
    delta_time = time_getDelta();
    for (i = 0; i < 4; i++) {
        value = func_80094F88(player, i);
        switch (player->unk78[i].unk4) {
            case 1:
                value += delta_time / player->unk78[i].unk0;
                if (value > 1.0f) {
                    value = 1.0f;
                    player->unk78[i].unk4 = 2;
                }
                func_80095004(player, i, value);
                break;
            case 2:
                player->unk78[i].unk4 = 3;
                break;
            case 3:
            case 4:
                value -= delta_time / player->unk78[i].unk0;
                if (value < 0.0f) {
                    value = 0.0f;
                    player->unk78[i].unk4 = 0;
                }
                func_80095004(player, i, value);
                break;
            case 5:
                value += delta_time / player->unk78[i].unk0;
                if (value > 1.0f) {
                    value = 1.0f;
                    player->unk78[i].unk4 = 0;
                }
                func_80095004(player, i, value);
            case 0:
                break;
        }
    }
}
