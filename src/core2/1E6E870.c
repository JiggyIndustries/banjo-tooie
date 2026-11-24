#include "core2/1E6E870.h"

#define STATE(p) (*(LocalEntry **) ((u8 *) (p) + 0x78))
typedef struct {
    f32 duration;
    u8 state;
    u8 pad[3];
} LocalEntry;

s32 func_80094F80(void)
{
	return 0x20;
}

f32 func_80094F88(PlayerState* arg0, s32 arg1)
{
    switch (arg1)
    {
    case 0:
        return func_800A0C2C(arg0);
    case 1:
        return func_800A0C38(arg0);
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
        func_800A0D74(arg0, arg2);
        break;
    case 1:
        func_800A0D84(arg0, arg2);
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
    s32 offset;
    f32 delta_time;
    f32 value;
    LocalEntry *entry;
    delta_time = time_getDelta();
    i = 0;
    offset = 0;
    do {
        value = func_80094F88(((void *)player), i);
        entry = (LocalEntry *) ((u8 *) STATE(((void *)player)) + offset);
        switch (entry->state) {
            case 1:
                value += delta_time / entry->duration;
                if (value > 1.0f) {
                    value = 1.0f;
                    entry->state = 2;
                }
                func_80095004(((void *)player), i, value);
                break;
            case 2:
                entry->state = 3;
                break;
            case 3:
            case 4:
                value -= delta_time / entry->duration;
                if (value < 0.0f) {
                    value = 0.0f;
                    entry->state = 0;
                }
                func_80095004(((void *)player), i, value);
                break;
            case 5:
                value += delta_time / entry->duration;
                if (value > 1.0f) {
                    value = 1.0f;
                    entry->state = 0;
                }
                func_80095004(((void *)player), i, value);
            case 0:
                break;
        }
        i++;
        offset += 8;
    } while (i != 4);
}
