#include "gs/propctrl.h"

s16 D_80800140_gspropctrl[32] = {0, 50, 100, 200, 350, 500, 650, 800, 950, 1100, 1400, 1700, 2000, 2300, 2600, 2900,
    3200, 3500, 3800, 4100, 4400, 4700, 5000, 5500, 6000, 6500, 7000, 7500, 8000,
    8500, 9000, 9500};

s32 gspropctrl_entrypoint_0(Prop* prop)
{
    return prop->unkA_8;
}

s32 gspropctrl_entrypoint_1(Prop* prop, s32 pos[3])
{
    pos[0] = prop->position[0];
    pos[1] = prop->position[1];
    pos[2] = prop->position[2];
    return prop->unk6_7;
}

s32 gspropctrl_entrypoint_2(Prop* prop)
{
    return prop->unk6_1;
}

u32 gspropctrl_entrypoint_3(Prop* prop)
{
    return prop->unkC;
}

s32 gspropctrl_entrypoint_4(Prop* prop)
{
    return prop->PropID;
}

void gspropctrl_entrypoint_5(Prop* prop, u32 arg1)
{
    prop->unkC = arg1;
}

s32 gspropctrl_entrypoint_6(Prop* prop)
{
    return prop->unkA_11 + prop->unk12_0_3 * 4;
}

s32 gspropctrl_entrypoint_7(s32 index)
{
    return D_80800140_gspropctrl[index];
}

s32 gspropctrl_entrypoint_8(Prop* prop)
{
    return prop->unk6_7;
}

void gspropctrl_entrypoint_9(Prop* prop, s32 pos[3])
{
    pos[0] = prop->position[0];
    pos[1] = prop->position[1];
    pos[2] = prop->position[2];
}

void gspropctrl_entrypoint_10(Prop* prop, s16 pos[3])
{
    pos[0] = prop->position[0];
    pos[1] = prop->position[1];
    pos[2] = prop->position[2];
}

void gspropctrl_entrypoint_11(Prop* prop, f32 pos[3])
{
    pos[0] = prop->position[0];
    pos[1] = prop->position[1];
    pos[2] = prop->position[2];
}

s32 gspropctrl_entrypoint_12(Prop* prop)
{
    return prop->FlagOrRotation;
}

s32 gspropctrl_entrypoint_13(Prop* prop)
{
    return prop->unkC_0;
}
