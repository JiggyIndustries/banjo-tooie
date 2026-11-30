#include "ba/bounds.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
}UNKD_80117EC0;

UNKD_80117EC0 D_80117EC0[3] = {
    {310, 1500, 8000, 1500, 1500, 3000, 1500},
    {341, 2000, 8000, 2000, 2000, 2000, 2000},
    {0, 500, 8000, 500, 500, 1000, 500},
};

s32 func_80098890(void) 
{
    return sizeof(ba_unknown_BC_s);
}

void func_80098898(PlayerState* self) 
{
    s32 sp3C[3];
    s32 sp30[3];
    enum map_e sp2C;
    UNKD_80117EC0* temp;

    sp2C = map_getCurrent();
    func_800BED18(sp30, sp3C);
    ml_vec3i_to_vec3f(self->unkBC->unkC, sp30);
    ml_vec3i_to_vec3f(self->unkBC->unk0, sp3C);
    temp = D_80117EC0;
    while (temp->unk0 != 0 && sp2C != temp->unk0)
    {
        temp++;
    }
    self->unkBC->unkC[0] -= (f32)temp->unk2;
    self->unkBC->unkC[1] -= (f32)temp->unk4;
    self->unkBC->unkC[2] -= (f32)temp->unk6;
    self->unkBC->unk0[0] += (f32)temp->unk8;
    self->unkBC->unk0[1] += (f32)temp->unkA;
    self->unkBC->unk0[2] += (f32)temp->unkC;
    self->unkBC->unk18 = 0;
    self->unkBC->unk19 = 0;
}

void func_800989E4(PlayerState* self) {
    f32 sp2C[3];
    s32 temp_v0;
    s32 sp24;
    s32 sp20;

    if (func_8008DAA8(self) == 0) {
        return;
    }
    if (self->unkBC->unk19 != 0)
    {
        return;
    }
    temp_v0 = func_800BF6B8();
    if (temp_v0 == 1)
    {
        return;
    }
    player_getCoords(self, sp2C);
    if (temp_v0 != 2 && (ml_vec3f_inside_box_vec3f((self->unkBC->unkC), self->unkBC->unk0, sp2C) != 0))
    {
        return;
    }
    if (self->unkBC->unk18 == 0)
    {
        self->unkBC->unk18 = 1;
        if ((game_isMultiplayer() != 0) || (game_isReplayMinigame() != 0))
        {
            _gcfrontend_entrypoint_12();
            return;
        }
        sp24 = 0;
        sp20 = 0;
        switch (player_getTransformation(self))
        {
        case TRANSFORM_11_CLOCKWORK:
            sp24 = 1;
            break;
        case TRANSFORM_B_KAZOOIE:
            if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO)
            {
                sp20 = 1;
            }
            break;
        }
        if (sp24 != 0)
        {
            func_800F7B9C(self->unk184, 0x1FU);
        }
        else if (sp20 != 0)
        {
            func_800F7B9C(self->unk184, 0x88U);
        }
        else
        {
            func_800A05DC(self);
        }
    }
    else
    {
        baphysics_set_type(self, BA_PHYSICS_7_FREEZE);
    }
}

void func_80098B4C(PlayerState* self, s32 arg1)
{
    self->unkBC->unk19 = (s8)(arg1 == 0);
}

void func_80098B5C(PlayerState* self, f32* arg1, f32* arg2)
{
    ml_vec3f_copy(arg1, self->unkBC->unkC);
    ml_vec3f_copy(arg2, self->unkBC->unk0);
}
