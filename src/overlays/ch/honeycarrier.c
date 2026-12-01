#include "ch/honeycarrier.h"


s32 D_808003E0_chhoneycarrier[3] = 
{
    0xFF,
    0xFF,
    0xC0
};
f32 D_808003EC_chhoneycarrier[2] = 
{
    250.0f,
    350.0f
};
ActorData D_808003F4_chhoneycarrier=
{
    /*0x0*/ MARKER_053_EMPTY_HONEYCOMB,
    /*0x2*/ PROP_220_EMPTY_HONEYCOMB_REAL,
    /*0x4*/ ASSET_612_MODEL_EMPTY_HONEYCOMB,
    /*0x6*/ 0x1,
    /*0x8*/ 0,
    /*0xC*/ func_80800260_chhoneycarrier,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80800380_chhoneycarrier,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ 0,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ func_80800210_chhoneycarrier,
    /*0x38*/ actor_new,
    /*0x3C*/ 0x8800,
    /*0x3E*/ 0x3000,
    /*0x40*/ func_808000C4_chhoneycarrier,
    /*0x44*/ NULL,
};

//Called when the object is touched
void func_80800000_chhoneycarrier(Actor* arg0, Unk80132ED0* arg1)
{
    if ((func_800F4B4C(arg1->unk18_5) != 0) && (flag_getValue(FLAG2_663_EMPTY_HONEYCOMB_COLLISION) == 0))
    {
        if (arg0->unk6C_0 != 0)
        {
            func_800C8B84(arg0->unk6C_0);
        }
        //Set the collected flag
        collectable_collectItem(arg0->unk50, TYPE_2_EMPTY_HONEYCOMB);
        //Play collected sound effect
        coMusicPlayer_playMusic(9, 0x6D60);
        //Wait 2 seconds before trying to show the tutorial
        timedFunc_set_2(2.0f, (void (*)()) _sudialog_entrypoint_0, FLAG_032_DIALOG_EMPTY_HONEYCOMB, 0);
        //Increment Inventory Value for honeycomb
        inventory_incrementValue(ITEM_49_EMPTY_HONEYCOMB);
        _fxsparkle_entrypoint_1(arg0->position, 0);
        actorMarker_mark_delete(arg0->unk0);
    }
}

s32 func_808000C4_chhoneycarrier(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];
    switch (arg1)
    {
        case EVENT_3E_ACTOR_TOUCHED:
            func_80800000_chhoneycarrier(arg0, (Unk80132ED0*)arg2);
            break;
        case EVENT_12_STICK_TO_FLOOR:
            arg0->unk64_19 = arg2;
            break;
        case EVENT_13_SET_ITEM_FLAG:
            arg0->unk50 = (f32)arg2;
            break;
        case EVENT_55_COLLECTABLE_LIGHT:
            arg0->unk6C_0 = light_createNew();
            light_setPosition(arg0->unk6C_0, arg0->position);
            func_800C8D4C(arg0->unk6C_0, D_808003EC_chhoneycarrier);
            light_setColors(arg0->unk6C_0, D_808003E0_chhoneycarrier);
            ml_vec3f_copy(sp2C, arg0->position);
            sp2C[1] += 150.0f;
            light_setPosition(arg0->unk6C_0, sp2C);
            break;
        default:
            return 0;
    }
    if (arg2)
    {
    }
    return 1;
}

void func_80800210_chhoneycarrier(Actor* arg0)
{
    if (rand_percentChance(0.5f) != 0)
    {
        arg0->unk58 = 200.0f;
        return;
    }
    arg0->unk58 = -200.0f;
}

void func_80800260_chhoneycarrier(Actor* arg0)
{

    s32 var_s1 = 0;
    f32 sp58[3];

    arg0->rotation[1] += time_getDelta() * arg0->unk58;
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1]);
    if (arg0->unk7C_12)
    {
        for (var_s1 = 0; var_s1 < 4; var_s1++) {
            if (rand_percentChance(0.03f) != 0)
            {
                func_80103DFC(arg0, sp58);
                ml_translateAngleDist_3D(sp58, rand_fBounded(0.0f, 360.0f), rand_fBounded(0.0f, 360.0f), 60.0f);
                _fxtwinkle_entrypoint_0(sp58);
            }
        }
    }
    func_80103110(arg0, 0U);
}

void func_80800380_chhoneycarrier(Actor* arg0,GraphicsBuffers *arg1)
{
    actor_draw(arg0, arg1);
    if (arg0->unk7C_12)
    {
        func_80103110(arg0, 1);
    }
}

ActorData* chhoneycarrier_entrypoint_0(void)
{
    return &D_808003F4_chhoneycarrier;
}
