#include "ch/egg/golden.h"
#include "su/eggmem.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} EggGoldenData;

#define EGGGOLDEN_DATA(a) ((EggGoldenData *) (a)->actorData)

void func_80800110_chegggolden(Actor* arg0);
ActorData D_808003F0_chegggolden =
{
    /*0x0*/ MARKER_26C_NORMAL_EGG,
    /*0x2*/ PROP_15F_GOLDEN_EGG,
    /*0x4*/ ASSET_9C3_SPRITE_GOLDEN_EGG,
    /*0x6*/ 0x1,
    /*0x8*/ 0,
    /*0xC*/ func_80800110_chegggolden,
    /*0x10*/ func_80105834,
    /*0x14*/ _subaddiedraw25d_entrypoint_2,
    /*0x18*/ 0x0000,
    /*0x1A*/ 0x0000,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0x0000,
    /*0x22*/ 0x0000,
    /*0x24*/ 0x0000,
    /*0x26*/ 0x4,
    /*0x28*/ _suegg_entrypoint_2,
    /*0x2C*/ _suegg_entrypoint_0,
    /*0x30*/ 0x4C,
    /*0x32*/ 0,
    /*0x34*/ _suegg_entrypoint_5,
    /*0x38*/ actor_new,
    /*0x3C*/ 0x8800,
    /*0x3E*/ 0,
    /*0x40*/ _suegg_entrypoint_17,
    /*0x44*/ NULL
};

void func_80800000_chegggolden(Actor* arg0)
{
    f32 temp2;
    f32 temp;
    f32 sp64[3];

    f32 sp58[3];
    f32 temp_f20;

    EggMem* temp_s1;

    temp_s1 = (EggMem*)actor_getAdditionalMem(arg0, 0U);
    if (func_800A946C() < 3)
    {
        ml_getScaledVec3f(sp64, EGGGOLDEN_DATA(arg0)->unk10, 0.5f);
        temp_s1->unk28 = temp_s1->unk28 - time_getDelta();
        temp_f20 = ml_map_f(temp_s1->timer, 0, 1.8f, 0.0333f, 0.1f);

        while (temp_s1->unk28 <= 0.0f)
        {
            temp_s1->unk28 = temp_s1->unk28 + temp_f20;
            ml_vec3f_copy(sp58, arg0->position);
            _fxegg_entrypoint_6(arg0->position, arg0->scale, sp64);
        }

    }
}

void func_80800110_chegggolden(Actor* arg0)
{
    EggMem* sp2C;

    sp2C = (EggMem*)actor_getAdditionalMem(arg0, 0U);
    switch (arg0->unk70_10)
    {
    case 1:
        if (_suegg_entrypoint_8(arg0) == 0)
        {
            if (ml_vec3f_is_zero(EGGGOLDEN_DATA(arg0)->unk10) != 0)
            {
                sp2C->hit = 1;
            }
            else
            {
                func_80800000_chegggolden(arg0);
                _suegg_entrypoint_16(arg0);
                if (_suegg_entrypoint_14(arg0) != 0)
                {
                    sp2C->hit = 1;
                }
            }
        }
        break;
    case 2:
        if (_suegg_entrypoint_8(arg0) == 0)
        {
            arg0->scale = ml_map_f(sp2C->timer, 0.0f, 0.134f, 0.1f, 0.25f);
            if (_sueggmove_entrypoint_3(arg0) != 0)
            {
                sfx_playFadeShorthand(0x7FEBB800 + SFX_418_EGG_BOUNCE_1, arg0->position, 0x04B000FA);
            }
            if (_suegg_entrypoint_13(arg0) != 0)
            {
                sp2C->hit = 1;
            }
            else if (_suegg_entrypoint_12(arg0) != 0)
            {
                _sueggmisc_entrypoint_1(arg0);
            }
            else
            {
                func_80800000_chegggolden(arg0);
                _suegg_entrypoint_16(arg0);
            }
        }
        break;
    }
    if (sp2C->hit)
    {
        _suegg_entrypoint_3(arg0);
    }
}

ActorData* chegggolden_entrypoint_0(void)
{
    return &D_808003F0_chegggolden;
}

Actor* chegggolden_entrypoint_1(f32 arg0[3], f32 arg1[3], f32 arg2[3], s32 arg3)
{
    Actor* temp_v0;

    _sueggmove_entrypoint_10(arg0, arg1);
    temp_v0 = _suegg_entrypoint_11(PROP_15F_GOLDEN_EGG, arg1, arg3);
    temp_v0->scale = 0.134f;
    _suegg_entrypoint_1(temp_v0, 30.0f);
    _sueggmove_entrypoint_5(temp_v0, 1);
    _sueggmove_entrypoint_6(temp_v0, -2200.0f, -22000.0f);
    _sueggmove_entrypoint_7(temp_v0, arg2);
    temp_v0->unk70_10 = 2;
    return temp_v0;
}


Actor* chegggolden_entrypoint_2(f32 arg0[3], f32 arg1[3], f32 arg2[3], s32 arg3)
{
    Actor* temp_v0;

    _sueggmove_entrypoint_10(arg0, arg1);
    temp_v0 = _suegg_entrypoint_11(PROP_15F_GOLDEN_EGG, arg1, arg3);
    temp_v0->scale = 0.25f;
    _sueggmove_entrypoint_5(temp_v0, 0);
    _sueggmove_entrypoint_6(temp_v0, 0.0f, -100000.0f);
    _suegg_entrypoint_1(temp_v0, 30.0f);
    _sueggmove_entrypoint_7(temp_v0, arg2);
    temp_v0->unk70_10 = 1;
    return temp_v0;
}
