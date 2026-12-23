#include "ch/handcart.h"

#define HANDCART_DATA(arg0) ((HandcartActorData*)(arg0->actorData))


extern unk80804D84* (D_80804D84_chhandcart[4]);

void chhandcart_cart_update(Actor* arg0);
void func_8080256C_chhandcart(Actor* arg0, GraphicsBuffers *arg1);
void func_80801FF4_chhandcart(Actor *arg0);
void func_80802120_chhandcart(Actor* arg0);
s32 chhandcart_cart_eventHandler(Actor* arg0, s32 arg1, s32 arg2);
void chhandcart_canary_update(Actor* arg0);
void func_8080436C_chhandcart(Actor* arg0, GraphicsBuffers *arg1);
void func_80802B74_chhandcart(Actor* arg0);
void func_808028F0_chhandcart(Actor* arg0);
s32 chhandcart_canary_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

s16 D_808046C0_chhandcart[10] = {19, SFX_3FF_CLAW_SWIPE, 13, 204, 230, 25, 16000, 18000, 0, 0};
s16 D_808046D4_chhandcart[10] = {19, SFX_660_CANARY_MARY_MOVE, 13, 230, 281, 25, 16000, 18000, 0, 0};
s16 D_808046E8_chhandcart[6] = {19, SFX_404_BANJO_LANDING_04, 22, 20000, 0, 0};
s16 D_808046F4_chhandcart[8] = {19, SFX_4C1_UNKNOWN, 13, 243, 268, 22, 28000, 0};
s16 D_80804704_chhandcart[8] = {19, SFX_436_BANJO_WAHOO, 13, 243, 268, 24, 0, 0};
s16 D_80804714_chhandcart[8] = {19, SFX_684_UNKNOWN, 13, 217, 243, 22, 15000, 0};
char *D_80804724_chhandcart[3] = {"Wait", "Race", "Report"};
ActorAnimation D_80804730_chhandcart[27] = {
    {0.0f, 0, 0},
    {6.0f, ASSET_80_ANIM_CANARY_MARY_IDLE, 1},
    {6.0f, ASSET_80_ANIM_CANARY_MARY_IDLE, 1},
    {6.0f, ASSET_80_ANIM_CANARY_MARY_IDLE, 1},
    {6.0f, ASSET_80_ANIM_CANARY_MARY_IDLE, 1},
    {0.4f, ASSET_7D_ANIM_CANARY_MARY_MOVE, 1},
    {0.4f, ASSET_7D_ANIM_CANARY_MARY_MOVE, 1},
    {0.4f, ASSET_7D_ANIM_CANARY_MARY_MOVE, 1},
    {0.4f, ASSET_7D_ANIM_CANARY_MARY_MOVE, 1},
    {1.0f, ASSET_89_ANIM_CANARY_MARY_FALL, 1},
    {2.0f, ASSET_8A_ANIM_CANARY_MARY_LAND, 66},
    {1.0f, ASSET_85_ANIM_CANARY_MARY_TURN, 1},
    {1.0f, ASSET_89_ANIM_CANARY_MARY_FALL, 1},
    {2.0f, ASSET_8A_ANIM_CANARY_MARY_LAND, 66},
    {1.0f, ASSET_85_ANIM_CANARY_MARY_TURN, 1},
    {1.0f, ASSET_85_ANIM_CANARY_MARY_TURN, 1},
    {0.4f, ASSET_7D_ANIM_CANARY_MARY_MOVE, 1},
    {1.0f, ASSET_85_ANIM_CANARY_MARY_TURN, 1},
    {0.4f, ASSET_7D_ANIM_CANARY_MARY_MOVE, 513},
    {0.4f, ASSET_7D_ANIM_CANARY_MARY_MOVE, 1},
    {0.4f, ASSET_7D_ANIM_CANARY_MARY_MOVE, 1},
    {1.0f, ASSET_89_ANIM_CANARY_MARY_FALL, 1},
    {2.0f, ASSET_8A_ANIM_CANARY_MARY_LAND, 66},
    {6.0f, ASSET_80_ANIM_CANARY_MARY_IDLE, 1},
    {4.0f, ASSET_7E_ANIM_CANARY_MARY_CAGED, 0},
    {4.0f, ASSET_7E_ANIM_CANARY_MARY_CAGED, 0},
    {0.4f, ASSET_7D_ANIM_CANARY_MARY_MOVE, 513},
};
ActorAnimation D_80804808_chhandcart[24] = {
    {0.0f, 0, 0},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 1},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 4},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 4},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 1},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 1},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 1},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 4},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 4},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 4},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 4},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 4},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 4},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 4},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
    {1.0f, ASSET_84_ANIM_HANDCART_MOVE, 68},
};
unk80804B84 D_808048C8_chhandcart[9] = {
    {{15.0f, 40.0f, 0.0f, 1200.0f}, 0, 0},
    {{15.0f, 25.0f, 0.0f, 1000.0f}, 330, 0},
    {{15.0f, 25.0f, 0.0f, 1000.0f}, 380, 0},
    {{25.0f, -160.0f, 0.0f, 1200.0f}, 510, 0},
    {{25.0f, -160.0f, 0.0f, 1200.0f}, 600, 0},
    {{10.0f, 175.0f, 0.0f, 450.0f}, 670, 0},
    {{10.0f, 175.0f, 0.0f, 450.0f}, 850, 0},
    {{15.0f, 25.0f, 0.0f, 750.0f}, 900, 0},
    {{15.0f, 25.0f, 0.0f, 750.0f}, 1000, 0},
};
unk80804B84 D_8080497C_chhandcart[8] = {
    {{15.0f, 205.0f, 0.0f, 500.0f}, 0, 0},
    {{15.0f, 205.0f, 0.0f, 500.0f}, 330, 0},
    {{15.0f, 205.0f, 0.0f, 500.0f}, 380, 0},
    {{15.0f, 205.0f, 0.0f, 500.0f}, 440, 0},
    {{15.0f, 205.0f, 0.0f, 500.0f}, 660, 0},
    {{15.0f, 205.0f, 0.0f, 500.0f}, 850, 0},
    {{15.0f, 205.0f, 0.0f, 500.0f}, 900, 0},
    {{15.0f, 205.0f, 0.0f, 500.0f}, 1000, 0},
};
unk80804B84 D_80804A1C_chhandcart[10] = {
    {{15.0f, 0.0f, 0.0f, 750.0f}, 0, 0},
    {{20.0f, 0.0f, 0.0f, 750.0f}, 230, 0},
    {{15.0f, 0.0f, 0.0f, 500.0f}, 380, 0},
    {{15.0f, 30.0f, 0.0f, 1000.0f}, 410, 0},
    {{15.0f, 30.0f, 0.0f, 1000.0f}, 490, 0},
    {{10.0f, -160.0f, 0.0f, 900.0f}, 610, 0},
    {{10.0f, -160.0f, 0.0f, 900.0f}, 800, 0},
    {{15.0f, -60.0f, 0.0f, 1000.0f}, 850, 0},
    {{15.0f, -60.0f, 0.0f, 1000.0f}, 900, 0},
    {{15.0f, -60.0f, 0.0f, 1000.0f}, 1000, 0},
};
unk80804B84 D_80804AE4_chhandcart[8] = {
    {{15.0f, -25.0f, 0.0f, 500.0f}, 0, 0},
    {{15.0f, -25.0f, 0.0f, 500.0f}, 330, 0},
    {{15.0f, -25.0f, 0.0f, 500.0f}, 380, 0},
    {{15.0f, -25.0f, 0.0f, 500.0f}, 440, 0},
    {{15.0f, -25.0f, 0.0f, 500.0f}, 660, 0},
    {{15.0f, -25.0f, 0.0f, 500.0f}, 850, 0},
    {{15.0f, -25.0f, 0.0f, 500.0f}, 900, 0},
    {{15.0f, -25.0f, 0.0f, 500.0f}, 1000, 0},
};
unk80804B84* D_80804B84_chhandcart[4] = {D_808048C8_chhandcart, D_8080497C_chhandcart, D_80804A1C_chhandcart, D_80804AE4_chhandcart};
s32 D_80804B94_chhandcart[4] = {9, 8, 10, 8};
unk80804D84 D_80804BA4_chhandcart[15] = {
    {0.12f, 0.0f, 0.0f, 2, 12},
    {0.18f, 0.0f, 0.0f, 2, 2},
    {0.25f, 0.0f, 0.0f, 1, 0},
    {0.3f, 0.0f, 0.0f, 2, 11},
    {0.38f, 0.0f, 0.0f, 2, 3},
    {0.43f, 0.0f, 0.0f, 2, 14},
    {0.47f, 0.0f, 0.0f, 2, 15},
    {0.525f, 0.0f, 0.0f, 1, 0},
    {0.56f, 0.0f, 0.0f, 2, 5},
    {0.68f, 0.0f, 0.0f, 1, 0},
    {0.76f, 0.0f, 0.0f, 2, 6},
    {0.79f, 0.0f, 0.0f, 2, 7},
    {0.82f, 0.0f, 0.0f, 2, 8},
    {0.84f, 0.0f, 0.0f, 2, 9},
    {0.9f, 0.0f, 0.0f, 2, 10},
};
unk80804D84 D_80804C94_chhandcart[15] = {
    {0.15f, 0.0f, 0.0f, 2, 2},
    {0.18f, 0.0f, 0.0f, 2, 3},
    {0.21f, 0.0f, 0.0f, 2, 4},
    {0.24f, 0.0f, 0.0f, 1, 0},
    {0.3f, 0.0f, 0.0f, 2, 5},
    {0.35f, 0.0f, 0.0f, 2, 6},
    {0.39f, 0.0f, 0.0f, 2, 7},
    {0.42f, 0.0f, 0.0f, 1, 0},
    {0.48f, 0.0f, 0.0f, 2, 8},
    {0.56f, 0.0f, 0.0f, 2, 9},
    {0.62f, 0.0f, 0.0f, 1, 0},
    {0.7f, 0.0f, 0.0f, 2, 10},
    {0.75f, 0.0f, 0.0f, 2, 11},
    {0.79f, 0.0f, 0.0f, 2, 12},
    {0.86f, 0.0f, 0.0f, 1, 0},
};
unk80804D84 *D_80804D84_chhandcart[4] = {D_80804BA4_chhandcart, NULL,
                                         D_80804C94_chhandcart, NULL};
s32 D_80804D94_chhandcart[4] = {15, 0, 15, 0};
s16 D_80804DA4_chhandcart[10] = {518, 19, SFX_4BF_COGS_ROTATING, 22, 18000, 1, 500, 2500, 0, 0};

s32 func_80800000_chhandcart(void)
{
    return flag_getMultipleValue(FLAG3_A4C_GGM_CANARY_MARY_RACE_STATE, 3);
}

//Start/End
void func_80800024_chhandcart(s32 arg0)
{
    flag_setMultipleValue(FLAG3_9DC_GGM_CANARY_MARY_RACE_RESULT, arg0, 2);
    func_800FDC28(0U);
    switch (arg0) 
    {
    case 1: //Lose
        func_800FC660(0x17U);
        return;
    case 2: //Win
        func_800FC660(0x16U);
        return;
    }
}

//Get Cart Progress
s32 func_80800090_chhandcart(void) 
{
    return flag_getMultipleValue(FLAG3_9DC_GGM_CANARY_MARY_RACE_RESULT, 2);
}

//Goto Map
void func_808000B4_chhandcart(Actor* arg0)
{
    switch (((CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U))->RaceState)
    {
    case 1:
        //Control which race to go to
        _gcgoto_entrypoint_1(arg0->unk64_19>0 ? MAP_170_GGM_RACE_2 : MAP_16F_GGM_RACE_1, 1);
        return;
    case 0:
    case 2:
        if (func_80800090_chhandcart() == 2)
        {
            //Success Teleport
            _gcgoto_entrypoint_1(MAP_C7_GGM_GLITTER_GULCH_MINE, arg0->unk64_19>0 ? 0x15 : 0x16);
            return;
        }
        else
        {
            //Failure Teleport
            _gcgoto_entrypoint_1(MAP_C7_GGM_GLITTER_GULCH_MINE, arg0->unk64_19>0 ? 0x16 : 0x15);
            return;
        }

    }

}

//Get the Race State
s32 func_80800194_chhandcart(Actor* arg0)
{
    CanaryMaryMemory* new_var;
    u8 tempRaceState;
    new_var = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    //Load the Race State into the actor's memory
    tempRaceState = flag_getMultipleValue(FLAG3_A4C_GGM_CANARY_MARY_RACE_STATE, 3);
    return new_var->RaceState = tempRaceState;
}

//Set Cart Progress State
void func_808001D0_chhandcart(Actor* arg0, s32 arg1) 
{
    CanaryMaryMemory* sp1C;

    sp1C = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    flag_setMultipleValue(FLAG3_A4C_GGM_CANARY_MARY_RACE_STATE, arg1, 3);
    sp1C->RaceState = (u8)arg1;
}

//Progress the Race
void func_80800214_chhandcart(Actor* arg0)
{
    switch (((CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U))->RaceState)
    {
    case 0: //If we are in the default state enter the race state
        //Mid Race
        func_808001D0_chhandcart(arg0, 1);
        func_808000B4_chhandcart(arg0);
        return;
    case 1: //If we are in the race state enter the win state
        //Won Race
        func_808001D0_chhandcart(arg0, 2);
        _gcintrotext_entrypoint_0();
        func_808000B4_chhandcart(arg0);
        return;
    case 2: //If we are in the win state reset to default
        func_808001D0_chhandcart(arg0, 0);
        func_80800024_chhandcart(0);
        return;
    }
}

void func_808002B8_chhandcart(Actor* arg0, s32 arg1)
{
    Vec3f* sp6C[1];
    f32* sp68[1];
    s16* var_s3;
    s16* var_s4;
    s32 var_s0;
    SplineMemory* splineMemory;
    u32 tempA1;
    s32 pad;
    HandcartMemory* sp4C;

    tempA1 = arg1 - 1;
    sp4C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    splineMemory = (SplineMemory*)actor_reallocAdditionalMem(arg0, 1U, _susplinet_entrypoint_18(D_80804B94_chhandcart[tempA1], 1, 1));
    _susplinet_entrypoint_19(splineMemory, D_80804B94_chhandcart[tempA1], 1, 1);
    for (var_s0 = 0; var_s0 <= 0; var_s0++)
    {
        sp6C[var_s0] = _susplinet_entrypoint_14(splineMemory, var_s0);
    }

    for (var_s0 = 0; var_s0 <= 0; var_s0++)
    {
        sp68[var_s0] = _susplinet_entrypoint_15(splineMemory, var_s0);
    }

    var_s3 = _susplinet_entrypoint_12(splineMemory);
    var_s4 = _susplinet_entrypoint_13(splineMemory);
    for (var_s0 = 0; var_s0 < D_80804B94_chhandcart[tempA1]; var_s0++)
    {
        ml_vec3f_copy(sp6C[0]->f, D_80804B84_chhandcart[tempA1][var_s0].unk0);
        var_s3[0] = D_80804B84_chhandcart[tempA1][var_s0].unk10;
        var_s4[0] = -1;
        *sp68[0] = D_80804B84_chhandcart[tempA1][var_s0].unk0[3];
        _susplinet_entrypoint_0(splineMemory, var_s0, 2, ((D_80804B84_chhandcart[tempA1][var_s0].unk12 & 1) != 0) ? (1) : (0));
        _susplinet_entrypoint_0(splineMemory, var_s0, 4, ((D_80804B84_chhandcart[tempA1][var_s0].unk12 & 2) != 0) ? (1) : (0));
        var_s3++;
        var_s4++;
        sp68[0]++;
        sp6C[0]++;
    }

    for (var_s0 = 0; var_s0 <= 0; var_s0++)
    {
        sp6C[var_s0] = _susplinet_entrypoint_14(splineMemory, var_s0);
    }

    for (var_s0 = 0; var_s0 <= 0; var_s0++)
    {
        sp68[var_s0] = _susplinet_entrypoint_15(splineMemory, var_s0);
    }

    func_800F0EF0(D_80804B94_chhandcart[tempA1], sp6C[0]->f);
    sp4C->unk8F5 = arg1;
    sp4C->unk8F6 = 0;
}

void func_80800528_chhandcart(Actor* arg0)
{
    SplineMemory* splineMemory;
    HandcartMemory* handcartMemory;
    f32 gamespeed;
    Actor* sp78;
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp44;
    s32 sp40;
    f32 sp34[3];
    splineMemory = (SplineMemory*)actor_getAdditionalMem(arg0, 1U);
    handcartMemory = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    gamespeed = time_getDelta();
    sp78 = NULL;
    if (handcartMemory->unk8F4 == 3)
    {
        switch (handcartMemory->unk8F5)
        {
        case 1:

        case 3:
            sp40 = 0;
            sp78 = arg0;
            break;

        case 2:

        case 4:
            sp78 = actorList_getFromMarker(arg0->unk3C);
            sp40 = 1;
            break;

        }

        _susplinet_entrypoint_11(splineMemory, _susplinet_entrypoint_9(splineMemory));
        _susplinet_entrypoint_10(splineMemory, func_80105AE8(sp78) * 1000.0f);
        _susplinet_entrypoint_17(splineMemory);
        _susplinet_entrypoint_7(splineMemory, 0, sp6C);
        func_800EF5A0(sp60, sp6C, 0.0f, 0.0f, -_susplinet_entrypoint_8(splineMemory, 0.0f));
        if (sp40 == 1)
        {
            ml_vec3f_assign_value(sp34, 0.0f, 75.0f, 150.0f);
        }
        else
        {
            ml_vec3f_assign_value(sp34, 0.0f, 75.0f, 0.0f);
        }
        if (_susplinet_entrypoint_6(splineMemory) != 0)
        {
            handcartMemory->unk8F6 = 0U;
        }
        if (handcartMemory->unk8F6 != 0)
        {
            sp44 = 3.0f * gamespeed;
            handcartMemory->unk904 += (mlDiffDegF(sp78->rotation[0], handcartMemory->unk904) * sp44);
            handcartMemory->unk908 += (mlDiffDegF(sp78->rotation[1], handcartMemory->unk908) * sp44);
        }
        else
        {
            handcartMemory->unk904 = sp78->rotation[0];
            handcartMemory->unk908 = sp78->rotation[1];
            handcartMemory->unk8F6 = 1U;
        }
        func_800EF4E4(sp60, handcartMemory->unk904, handcartMemory->unk908, sp60[0], sp60[1], sp60[2]);
        func_800EF4E4(sp48, handcartMemory->unk904, handcartMemory->unk908, sp34[0], sp34[1], sp34[2] * 1.0f);
        ml_vec3f_add(sp60, sp78->position);
        ml_vec3f_add(sp48, sp78->position);
        func_800A516C(sp54, sp48, sp60);
        _capod_entrypoint_1(sp60, sp54);
    }
}

void func_808007BC_chhandcart(Actor* arg0, s32 arg1) 
{
    _capod_entrypoint_2(arg0->unk0, 0x1D, arg1 | 0x800);
}

void func_808007F0_chhandcart(Actor* arg0)
{
    if (((HandcartMemory*)actor_getAdditionalMem(arg0, 0U))->unk8F4 == 3)
    {
        actor_reallocAdditionalMem(arg0, 1, 0);
    }
}

void func_80800830_chhandcart(Actor *arg0) 
{
    func_8008FB58(arg0->position, -25.0f, 100.0f);
}

void func_80800858_chhandcart(Actor* arg0, Actor* arg1, s32 arg2, s32 arg3)
{
    HandcartMemory* sp1C;
    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    func_808007F0_chhandcart(arg0);
    if (arg1 == NULL)
    {
        arg1 = arg0;
    }
    switch (sp1C->unk8F4)
    {
    case 0:
        func_808007BC_chhandcart(arg0, 0);
    case 1:
    case 3:
    case 4:
        _capod_entrypoint_8(1);
        sp1C->unk8F4 = 2U;
        _gcdialogcamera_entrypoint_6(arg1->unk0);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg2, arg3);
        break;
    }
}

void func_8080090C_chhandcart(Actor* arg0, s32 arg1, s32 arg2, ActorMarker *arg3)
{
    HandcartMemory* sp1C;
    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    func_808007F0_chhandcart(arg0);
    switch (sp1C->unk8F4)
    {
    case 0:
        func_808007BC_chhandcart(arg0, arg2);
    case 2:
    case 3:
    case 4:
        sp1C->unk8F4 = 1U;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        break;
    }
}

void func_80800998_chhandcart(Actor* arg0, u32 arg1, u32 arg2, ActorMarker* arg3) {
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*) actor_getAdditionalMem(arg0, 0U);
    func_808007F0_chhandcart(arg0);
    switch (sp1C->unk8F4) 
    {
    case 0:
        func_808007BC_chhandcart(arg0, arg2);
    case 1:
    case 2:
    case 3:
        sp1C->unk8F4 = 4U;
    case 4:
        _capod_entrypoint_20(arg3, arg1, arg2);
        break;
    }
}

void func_80800A24_chhandcart(Actor* arg0, s32 arg1, s32 arg2) {
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    func_808007F0_chhandcart(arg0);
    switch (sp1C->unk8F4)
    {
    case 0:
        func_808007BC_chhandcart(arg0, arg2);
    case 1:
    case 2:
    case 4:
        sp1C->unk8F4 = 3U;
    case 3:
        _capod_entrypoint_8(0);
        func_808002B8_chhandcart(arg0, arg1);
        break;
    }
}

void func_80800AB0_chhandcart(Actor* arg0) 
{
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    func_808007F0_chhandcart(arg0);
    if (sp1C->unk8F4 != 0)
    {
        _capod_entrypoint_3(0);
        sp1C->unk8F4 = 0U;
    }
}

void func_80800B00_chhandcart(Actor* arg0) 
{
    s32 temp_v1;
    s32 var_s4;
    HandcartMemory* temp_v0;

    temp_v0 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    temp_v1 = temp_v0->unk8F5 - 1;
    if (D_80804D84_chhandcart[temp_v1] != 0) 
    {
        if (arg0->unk7C_0)
        {
            for (var_s4 = 0; var_s4 < D_80804D94_chhandcart[temp_v1]; var_s4++) 
            {
                if (func_80105998(arg0, D_80804D84_chhandcart[temp_v1][var_s4].unk0) != 0) 
                {
                    switch (D_80804D84_chhandcart[temp_v1][var_s4].unkC) 
                    {
                    case 1:
                        if (temp_v0->unk8F8 != 0)
                        {
                            func_80800A24_chhandcart(arg0, temp_v0->unk8F5, 4);
                        }
                        break;
                    case 2:
                        if (temp_v0->unk8F8 != 0)
                        {
                            func_80800998_chhandcart(arg0, D_80804D84_chhandcart[temp_v1][var_s4].unkE, 5U, arg0->unk0);
                        }
                        break;
                    case 3:
                        if (temp_v0->unk8F8 != 0) {
                            temp_v0->unk8FC = D_80804D84_chhandcart[temp_v1][var_s4].unk4;
                            temp_v0->unk900 = D_80804D84_chhandcart[temp_v1][var_s4].unk8;
                            func_8080090C_chhandcart(arg0, D_80804D84_chhandcart[temp_v1][var_s4].unkE, 4, arg0->unk0);
                        }
                        break;
                    }
                    temp_v0->unk8F9 = D_80804D84_chhandcart[temp_v1][var_s4].unkC;
                }
            }
        }
    }
}

void func_80800CD0_chhandcart(Actor* arg0)
{
    HandcartMemory* temp_v0;


    Unkfunc_800E0960_1 *sp30;

    f32 temp_f0_2;
    temp_v0 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    if (!arg0->unk5F)
    {
    }
    sp30 = func_8010262C(arg0->unk0, 2);
    temp_v0->unk918 = ml_normalizeAngle_f(temp_v0->unk918 + (HANDCART_DATA(arg0)->unkC * 0.5f));
    if (sp30 != 0)
    {
        func_800E0AFC(sp30, 0x2B, -1.0f, temp_v0->unk918, 0.0f, 0.0f);
        func_800E0AFC(sp30, 0x2C, -1.0f, temp_v0->unk918, 0.0f, 0.0f);
    }
    if (HANDCART_DATA(arg0)->unkC > 10.0f)
    {
        temp_f0_2 = ml_map_f(1.0f - (HANDCART_DATA(arg0)->unkC / 90.0f), 0.0f, 1.f, 0.5f, 3.0f);
        func_80101CDC(arg0, temp_f0_2);
        if (arg0->unk5F == 0)
        {
            arg0->unk5F = sfxsource_runCommandList(arg0->unk5F, arg0->position, D_80804DA4_chhandcart);
            return;
        }
        sfxsource_setPitch(arg0->unk5F, ml_map_f(temp_f0_2, 0.5f, 3.0f, 1.2f, 0.8f));
        sfxsource_runCommandList(arg0->unk5F, arg0->position, 0);
        return;
    }
    func_80101CDC(arg0, 1e7f);
}

void func_80800E58_chhandcart(Actor* arg0, s32 arg1)
{
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    func_800904C8(0x28);
    if (arg1 != 0)
    {
        func_800903D0((sp1C->unk928));
    }
}

void func_80800EA0_chhandcart(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804704_chhandcart);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804714_chhandcart);
}

void func_80800EE4_chhandcart(Actor* arg0, s32 arg1) 
{
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    if ((func_8009EA64() == PROP_38A_HANDCART) && (sp1C->unk8FA != 0))
    {
        sp1C->unk8FA = 0U;
        func_80800E58_chhandcart(arg0, arg1);
        HANDCART_DATA(arg0)->unkC = 0;
        func_80800CD0_chhandcart(arg0);
    }
}

void func_80800F4C_chhandcart(Actor* arg0) 
{
    u32 temp_t6;

    temp_t6 = arg0->unk70_10;
    if ((temp_t6 == 0) || (temp_t6 == 1) || (temp_t6 == 2))
    {
        _subaddieDll_entrypoint_4(arg0, 0);
        return;
    }
    _subaddieDll_entrypoint_4(arg0, 1);
}

void func_80800FA0_chhandcart(Actor* arg0, s32 arg1)
{
    HandcartMemory* sp24;
    u32 temp_t6;

    sp24 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    temp_t6 = arg0->unk70_10;
    switch (temp_t6)
    {
    case 11:
        break;
    case 4:
        func_800F4CC0(character_getActiveIndex());
        break;
    case 23:
        func_80103140(arg0, ASSET_67C_MODEL_GGM_HANDCART_1, arg0->unk0->unk16);
        break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 3:
        func_800903D0(arg0->position);
        break;
    case 4:
        sp24->unk8FA = 1;
        func_800904F4(0x27, arg0->unk0);
        func_800F4CEC(character_getActiveIndex(), 0x3B);
        break;
    case 5:
        sp24->unk8FA = 1;
        func_800904F4(0x27, arg0->unk0);
        break;
    case 7:
        func_80800EE4_chhandcart(arg0, 1);
        break;
    }
    func_80800F4C_chhandcart(arg0);
}

void func_808010D8_chhandcart(Actor* arg0, s32 arg1) {
    Actor* sp1C;

    sp1C = actorList_getFromMarker(arg0->unk3C);
    func_80800FA0_chhandcart(arg0, arg1);
    func_80802CE8_chhandcart(sp1C, arg1);
}

void func_8080111C_chhandcart(Actor* arg0)
{
    if (func_8009EA64() == PROP_38A_HANDCART) 
    {
        //Position
        func_800907C0(arg0->position);
        //Rotation
        activePlayer_setRotation(arg0->rotation);
    }
}

f32 func_8080115C_chhandcart(f32* arg0, f32 arg1)
{
    f32 gamespeed;
    f32 temp_f12;
    s32 temp_v0;
    gamespeed = time_getDelta();

    //Get Button Hold Time
    temp_v0 = controller_getHeldFrames(0, 0);
    temp_f12 = *arg0;
    //If the button has not been pressed in a bit
    if (temp_f12 < 0.0f)
    {
        //If we're holding the button
        if (temp_v0 != 0)
        {
            arg1 += ml_map_f(temp_f12, -1.0f, -0.01f, 0.0f, 3.0f);
            *arg0 = 0.01f;
            return arg1;
        }
        else //Slow the player
        {
            *arg0 = temp_f12 - gamespeed;
            arg1 *= 0.98f;
        }
    }
    //If the button has just been pressed
    else
    {
        //If we're not holding the button
        if (temp_v0 == 0)
        {
            arg1 += ml_map_f(temp_f12, 1.0f, 0.01f, 0.0f, 3.0f);
            *arg0 = -0.01f;
            return arg1;
        }
        else//Slow the player
        {

            *arg0 = temp_f12 + gamespeed;
            arg1 *= 0.98f;
        }
    }
    //Cap the player speed at 90
    if (arg1 > 90.0f)
    {
        arg1 = 90.0f;
    }
    return arg1;
}


void func_80801290_chhandcart(Actor* arg0)
{
    HandcartMemory* spBC;
    f32 gamespeed;
    f32 spAC[3];
    f32 sp7C[4][3];
    s32 i;
    s32 temp_v0;
    spBC = (HandcartMemory*)actor_getAdditionalMem(arg0, 0);
    gamespeed = time_getDelta();
    func_800EF5A0(sp7C[0], arg0->rotation, -52.0f, 0, -49.0f);
    func_800EF5A0(sp7C[1], arg0->rotation, -52.0f, 0, 30.0f);
    func_800EF5A0(sp7C[2], arg0->rotation, 52.0f, 0, -49.0f);
    func_800EF5A0(sp7C[3], arg0->rotation, 52.0f, 0, 30.0f);
    for (i = 0; i < 4; i++) {
        ml_vec3f_add(sp7C[i], arg0->position);
    }
    for (i = 0; i < 0x3C; i++) {

        if (spBC->unk87C[i] != 0)
        {
            ml_vec3f_scaled_sum(spBC->unkC[i], spBC->unkC[i], spBC->unkC[i + 0x78], gamespeed);
            if (spBC->unkC[i][1] < (0.0f * 1.0f))
            {
                spBC->unk87C[i] = 0U;
            }
            else
            {
                temp_v0 = rand_iBounded(8, 0xF);
                if (temp_v0 < spBC->unk87C[i])
                {
                    spBC->unk87C[i] -= temp_v0;
                }
                spBC->unkC[i + 0x78][1] += -300.0f * gamespeed;
                ml_vec3f_copy(spBC->unkC[i + 0x3C], sp7C[spBC->unk87C[i + 0x3C]]);
                func_800EF4E4(spAC, arg0->rotation[0], arg0->rotation[1], spBC->unkC[i][0], spBC->unkC[i][1], spBC->unkC[i][2]);
                ml_vec3f_add(spBC->unkC[i + 0x3C], spAC);
            }
        }
    }
}

void func_808014D8_chhandcart(Actor* arg0, u32 arg1)
{
    s32 var_s1;
    s32 var_s2;
    HandcartMemory* temp_v0;
    u8* var_s0;
    temp_v0 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    var_s1 = 0;
    var_s2 = 0;
    var_s0 = (u8*)temp_v0;
    for (; var_s2 < 0x3C; var_s2++)
    {
        if (var_s0[0x87C] == 0)
        {
            var_s0[0x87C] = 0xFFU;
            var_s0[0x87C + 0x3C] = (s8)arg1;
            ml_vec3f_clear(temp_v0->unkC[var_s2]);
            ml_vec3f_assign_value(temp_v0->unkC[var_s2] + 0x168, rand_fBounded(-15.0f, 15.0f), rand_fBounded(80.0f, 120.0), rand_fBounded(-50.0f, -85.0f));
            var_s1 += 1;
            if (var_s1 >= 0x4)
            {
                return;
            }
        }
        var_s0++;
    }

}

void func_80801638_chhandcart(Actor* arg0, s32 arg1)
{
    if (arg0->unk7C_12)
    {
        if (arg1 != 0)
        {
            func_808014D8_chhandcart(arg0, 0);
            func_808014D8_chhandcart(arg0, 1);
            return;
        }
        func_808014D8_chhandcart(arg0, 2);
        func_808014D8_chhandcart(arg0, 3);
    }
}

f32 func_8080169C_chhandcart(Actor* arg0, u32 arg1, f32* arg2)
{
    f32 var_f0;

    f32 sp38[3];
    f32 sp2C[3];

    if (arg1 != 0)
    {
        var_f0 = 58.0f;
    }
    else
    {
        var_f0 = -58.0f;
    }
    func_800EF4E4(arg2, arg0->rotation[0], arg0->rotation[1], var_f0, 0.0f, 0.0f);
    ml_vec3f_add(arg2, arg0->position);
    ml_vec3f_copy(sp38, arg2);
    sp38[1] += 150.0f;
    arg2[1] -= 150.0f;
    if (mapModel_intersectLine(sp38, arg2, sp2C, 0x20020U) == 0)
    {
        arg2[1] = arg0->position[1];
    }
    return arg2[1];
}

void func_8080176C_chhandcart(Actor* arg0) 
{
    HandcartMemory* sp44;
    f32 sp38[3];
    f32 sp2C[3];
    f32 temp_f0;

    sp44 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    func_8080169C_chhandcart(arg0, 0, sp2C);
    func_8080169C_chhandcart(arg0, 1, sp38);
    temp_f0 = func_800F1828(sp2C, sp38);
    arg0->position[1] = (sp2C[1] + sp38[1]) * 0.5f;
    arg0->rotation[2] = sp44->unk934[2] + temp_f0;
    if (arg0->rotation[2] > 0.0f) 
    {
        arg0->position[1] += ml_sin_deg(sp44->unk934[2]) * 58.0f;
        return;
    }
    arg0->position[1] -= ml_sin_deg(sp44->unk934[2]) * 58.0f;
}

void func_80801850_chhandcart(Actor* arg0)
{
    HandcartMemory* temp_v0;
    f32 a0;
    f32 sp2C;

    s32 var_s0;

    temp_v0 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    temp_v0->unk91C = temp_v0->unk934[2];
    if (HANDCART_DATA(arg0)->unkC > 12.0f)
    {
        if (temp_v0->unk934[2] < temp_v0->unk920)
        {
            temp_v0->unk934[2] = temp_v0->unk934[2] + 1.0f;
        }
        else if (temp_v0->unk920 < temp_v0->unk934[2])
        {
            temp_v0->unk934[2] = temp_v0->unk934[2] - 1.0f;
        }
        if (temp_v0->unk920 > 0.0f)
        {
            if (temp_v0->unk920 < temp_v0->unk934[2])
            {
                temp_v0->unk934[2] = temp_v0->unk920;
            }
        }
        else if (temp_v0->unk934[2] < temp_v0->unk920)
        {
            temp_v0->unk934[2] = temp_v0->unk920;
        }
    }
    else
    {
        temp_v0->unk934[2] = temp_v0->unk934[2] * 0.65f;
    }
    if (((temp_v0->unk934[2] < -5.0f) || (temp_v0->unk934[2] > 5.0f)) && (temp_v0->unk924 != 0))
    {
        sfxsource_runCommandList(temp_v0->unk924, arg0->position, 0);
    }
    if ((temp_v0->unk91C >= 2.0f) && (temp_v0->unk934[2] < 2.0f))
    {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808046F4_chhandcart);
        temp_v0->unk934[0] = 0.1f;
        if (rand_f() < 0.5f)
        {
            temp_v0->unk934[2] = -3.0f;
        }
    }
    if ((temp_v0->unk91C <= -2.0f) && (temp_v0->unk934[2] > -2.0f))
    {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808046F4_chhandcart);
        temp_v0->unk934[1] = 0.1f;
        if (rand_f() < 0.5f)
        {
            temp_v0->unk934[2] = 3.0f;
        }
    }
    if ((rand_f() < 0.1f) && (HANDCART_DATA(arg0)->unkC > 5.0f))
    {
        if (temp_v0->unk934[2] < 0.0f)
        {
            temp_v0->unk934[0] = 0.1f;
        }
        if (temp_v0->unk934[2] > 0.0f)
        {
            temp_v0->unk934[1] = 0.1f;
        }
    }
    sp2C = time_getDelta();
    for (var_s0 = 0; var_s0 < 2; var_s0++) {
        if (temp_v0->unk934[var_s0] >= 0.0f)
        {
            temp_v0->unk934[var_s0] = temp_v0->unk934[var_s0] - sp2C;
            func_80801638_chhandcart(arg0, var_s0);
        }
    }
    func_8080176C_chhandcart(arg0);
}

void func_80801BA4_chhandcart(Actor* arg0)
{
    HandcartMemory* temp_s1;
    f32 sp28;

    sp28 = 0.1f;
    temp_s1 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    func_80105A9C(arg0, HANDCART_DATA(arg0)->unkC * 10.0f);
    func_80105834(arg0);
    temp_s1->unk920 = ml_map_f(HANDCART_DATA(arg0)->unkC, 0.0f, 100.0f, 0.0f, mlDiffDegF(arg0->rotation[1], temp_s1->unk8) * 3.0f);
    temp_s1->unk8 = arg0->rotation[1];
    if (temp_s1->unk8F7 == 0)
    {
        sp28 = 1.0f;
        temp_s1->unk8F7 = 1U;
    }
    arg0->rotation[0] += mlDiffDegF(arg0->unk50, arg0->rotation[0]) * sp28;
    arg0->rotation[1] += mlDiffDegF(arg0->unk54, arg0->rotation[1]) * sp28;
    func_80801850_chhandcart(arg0);
    func_80800CD0_chhandcart(arg0);
    func_80801290_chhandcart(arg0);
}

void func_80801CBC_chhandcart(Actor* arg0)
{
    HandcartMemory* sp1C;
    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    HANDCART_DATA(arg0)->unkC *= 0.95f;
    arg0->rotation[0] += mlDiffDegF(0.0f, arg0->rotation[0]) * 0.05f;
    sp1C->unk934[2] += (mlDiffDegF(0, sp1C->unk934[2]) * 0.05f);
}

void chhandcart_cart_update(Actor* arg0)
{
    Actor* sp3C;
    f32 gameSpeed;
    HandcartMemory* sp34;

    if (arg0->unk3C == 0)
    {
        func_80800830_chhandcart(arg0);
        return;
    }
    gameSpeed = time_getDelta();
    sp3C = actorList_getFromMarker(arg0->unk3C);
    sp34 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    switch (arg0->unk70_10)
    {
    case 2:
        func_80800830_chhandcart(arg0);
        //Check if the player is Banjo and Kazooie
        if ((activePlayer_includedInTransformMask(ALLOW_BK) != 0) && (func_8010C9B0(arg0->position, 0x64) != 0))
        {
            //Set Flag True Canary Mary Race Intro
            flag_setValueTrue(FLAG_508_DIALOG_GGM_CANARY_MARY_RACE_INTRO);
            func_80800214_chhandcart(sp3C);
        }
        break;
    case 3:
        if (func_8010CB0C(arg0->position, 0x32, 0x32, 0) != 0)
        {
            //Set Flag True Canary Mary Race Intro
            flag_setValueTrue(FLAG_508_DIALOG_GGM_CANARY_MARY_RACE_INTRO);
            func_808010D8_chhandcart(arg0, 4);
        }
        break;
    case 4:
    {
        f32 sp28[3] = {0.0f, 0.0f, 0.0f};
        f32 temp_f0;
        func_800907C0(arg0->position);
        sp28[1] = activePlayer_getYaw();
        temp_f0 = mlDiffDegF(arg0->rotation[1], sp28[1]);
        if ((temp_f0 < -35.0f) || (temp_f0 > 35.0f))
        {
            sp28[1] += temp_f0 * gameSpeed * 5.0f;
            activePlayer_setRotation(sp28);
        }
        else
        {
            func_80800214_chhandcart(sp3C);
        }
        break;
    }
    case 5:
        func_8080111C_chhandcart(arg0);
        break;
    case 6:
        HANDCART_DATA(arg0)->unkC = func_8080115C_chhandcart(&(sp34->unk4), HANDCART_DATA(arg0)->unkC);
        func_80801BA4_chhandcart(arg0);
        func_8080111C_chhandcart(arg0);
        if (func_80105A5C(arg0) != 0)
        {
            func_80800EA0_chhandcart(arg0);
            func_808010D8_chhandcart(arg0, 7);
        }
        break;
    case 9:
    case 10:
    case 11:
        HANDCART_DATA(arg0)->unkC = func_8080115C_chhandcart(&(sp34->unk4), HANDCART_DATA(arg0)->unkC);
        func_80801BA4_chhandcart(arg0);
        func_8080111C_chhandcart(arg0);
        break;
    case 7:
    case 8:
    case 12:
    case 13:
        func_80801CBC_chhandcart(arg0);
        func_80801290_chhandcart(arg0);
        break;
    case 14:
    case 15:
        func_80800830_chhandcart(arg0);
        func_80801CBC_chhandcart(arg0);
        break;
    }
    if ((sp34->unk8F5 == 1) || (sp34->unk8F5 == 3))
    {
        func_80800B00_chhandcart(arg0);
        func_80800528_chhandcart(arg0);
    }
}

ActorData D_80804DC4_chhandcart = {
    MARKER_158_GENERIC, PROP_38A_HANDCART, ASSET_67C_MODEL_GGM_HANDCART_1, 2, D_80804808_chhandcart, chhandcart_cart_update, chhandcart_cart_update,
    func_8080256C_chhandcart, 0x5DC, 0, 0.0f, 0, 0, {{8, 100}}, func_80801FF4_chhandcart, NULL,
    0x940, 0, func_80802120_chhandcart, actor_new, {{-0x8000, 2}}, chhandcart_cart_eventHandler,
    NULL
};
f32 D_80804E0C_chhandcart[3] = {0.14f, 0.65f, -1.0f};
f32 D_80804E18_chhandcart[5] = {0.07f, 0.3f, 0.56f, 0.82f, -1.0f};
f32 D_80804E2C_chhandcart[3] = {0.0f, 0.5f, -1.0f};
f32 D_80804E38_chhandcart[5] = {0.65f, 0.75f, 0.8f, 0.85f, -1.0f};
f32 D_80804E4C_chhandcart[4] = {1.4e+02f, 217.0f, 217.0f, 0.0f};
f32 D_80804E5C_chhandcart[4] = {217.0f, 217.0f, 217.0f, 108.5f};
ActorData D_80804E6C_chhandcart = {
    MARKER_158_GENERIC, PROP_51E_GGM_CANARY_MARY, ASSET_67B_MODEL_CANARY_MARY, 2, D_80804730_chhandcart, chhandcart_canary_update, chhandcart_canary_update,
    func_8080436C_chhandcart, 0x9C4, 0x2710, 0.0f, 0, 0, {{136, 1380}}, func_80802B74_chhandcart,
    NULL, 16, 0, func_808028F0_chhandcart, actor_new, {{-31744, 2}}, chhandcart_canary_eventHandler,
    NULL
};

void func_80801FF4_chhandcart(Actor *arg0) 
{

}

void func_80801FFC_chhandcart(Actor* arg0)
{
    Actor* temp_v0;
    f32 sp28;
    f32 sp1C[3];

    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(PROP_226_POINT_C_UNKNOWN, arg0->position), sp1C);
    temp_v0 = func_80108528(PROP_51E_GGM_CANARY_MARY, sp1C, 0, &arg0);
    arg0->unk3C = temp_v0->unk0;
    temp_v0->unk3C = arg0->unk0;
    func_80100120(temp_v0);
}

void func_80802068_chhandcart(Actor* arg0, s32 arg1) {
    Prop* var_v0;
    if (func_80800090_chhandcart() == 1)
    {
        arg1 = 1 - arg1;
    }
    if (arg1 != 0)
    {
        var_v0 = _gccubesearch_entrypoint_1(PROP_314_CANARY_MARY_RACE_2_PLAYER_START, arg0->position);
    }
    else
    {
        var_v0 = _gccubesearch_entrypoint_1(PROP_313_CANARY_MARY_RACE_1_PLAYER_START, arg0->position);
    }
    ml_vec3s_to_vec3f(arg0->position, var_v0->position);
    //Controls the rotation of the cart when spawned in normal GGM
    arg0->rotation[1] = var_v0->FlagOrRotation;
}

void func_80802120_chhandcart(Actor* arg0)
{
    HandcartMemory* sp34;
    Prop* var_v0;
    Prop* var_v0_2;
    sp34 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    arg0->scale = 0.425f;
    //Based on if we've spawned the first Item set which location canary mary should think we're at
    arg0->unk64_19 = collectable_isSpawned(JIGGY_C_GGM_CANARY_MARY, TYPE_1_JIGGY);
    sp34->unk8F4 = 0;
    sp34->unk4 = 0.0f;
    if (_glcutDll_entrypoint_20() != 0)
    {
        if (map_getCurrent() == MAP_C7_GGM_GLITTER_GULCH_MINE)
        {
            actor_queueSpawnCall(arg0, 0);
        }
    }
    else
    {
        if ((flag_getValue(FLAG_066_GGM_CANARY_MARY_FREED) == 0) || (collectable_isSpawned(CHEATO_PAGE_4_GGM_CANARY_MARY, TYPE_4_CHEATO) != 0))
        {
            func_80103140(arg0, ASSET_68B_MODEL_GGM_HANDCART_2, arg0->unk0->unk16);
            return;
        }
        switch (func_80800000_chhandcart())
        {
        case 0:
            if (flag_getValue(FLAG_507_GGM_CANARY_MARY_FREED_READY_TO_RACE) == 0)
            {
                func_80103140(arg0, ASSET_68B_MODEL_GGM_HANDCART_2, arg0->unk0->unk16);
            }
            func_80802068_chhandcart(arg0, 1 - arg0->unk64_19);
            break;

        case 1:
            if (arg0->unk64_19)
            {
                sp34->unk0 = _glsplinefind_entrypoint_0(PROP_314_CANARY_MARY_RACE_2_PLAYER_START, arg0->position);
                var_v0 = _gccubesearch_entrypoint_1(PROP_015_EXIT_21, arg0->position);
            }
            else
            {
                sp34->unk0 = _glsplinefind_entrypoint_0(PROP_313_CANARY_MARY_RACE_1_PLAYER_START, arg0->position);
                var_v0 = _gccubesearch_entrypoint_1(PROP_016_EXIT_22, arg0->position);
            }
            // @fake
            if (sp34->unk928[0]) {}
            ml_vec3s_to_vec3f(sp34->unk928, var_v0->position);
            func_801058C4(arg0, (s16)sp34->unk0, HANDCART_DATA(arg0)->unkC, 0);
            func_80801BA4_chhandcart(arg0);
            break;

        case 2:
            if (arg0->unk64_19)
            {
                var_v0_2 = _gccubesearch_entrypoint_0(PROP_201_CHEATO_PAGE_SPAWN, arg0);
            }
            else
            {
                var_v0_2 = _gccubesearch_entrypoint_0(PROP_1F6_JIGGY_SPAWN, arg0);
            }
            ml_vec3s_to_vec3f(sp34->rewardSpawn, var_v0_2->position);
            func_80802068_chhandcart(arg0, arg0->unk64_19);
            if (arg0->unk64_19 && (func_80800090_chhandcart() == 2))
            {
                func_80103140(arg0, ASSET_68B_MODEL_GGM_HANDCART_2, arg0->unk0->unk16);
            }
            break;

        }

        actor_queueSpawnCall(arg0, 0);
    }
}

void func_80802394_chhandcart(Actor* arg0) 
{
    actor_predrawMethod(arg0);
}

//Play Canary Mary Dialog
void func_808023B4_chhandcart(Actor* arg0, u32 arg1, u32 arg2)
{
    arg2 = arg2 | 0x4;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, ZOOMBOX_SPRITE_36_CANARY_MARY);
    arg0->unk74_30 = 1;
}

void func_80802400_chhandcart(Actor* arg0, s32 arg1) 
{
    f32 sp1C[3];

    ml_vec3f_copy(sp1C, arg0->position);
    sp1C[1] += 75.0f;
    if ((arg1 == 0) || (arg1 == 0x1B) || (arg1 == 0x1F)) 
    {
        _capod_entrypoint_19(sp1C);
    }
}

s32 chhandcart_cart_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp_a1;
    s32 var_v1;

    switch (arg1)
    {
    case EVENT_1F_ACTOR_PRE_DRAW:
        func_80802394_chhandcart(arg0);
        break;
    case EVENT_0E_CAMERA_UPDATE:
        func_80802400_chhandcart(actorList_getFromMarker(arg0->unk3C), arg2);
        return 3;

    case EVENT_0B_CAMERA_PATH_ENDED:
        temp_a1 = actorList_getFromMarker(arg0->unk3C);
        var_v1 = 0;
        if (arg2 != 0x19)
        {
            if (arg2 == 0x1D)
            {
                var_v1 = ASSET_F85_DIALOG_CANARY_MARY_GGM_RACE_2_INTRO;
            }
        }
        else
        {
            var_v1 = ASSET_FAF_DIALOG_CANARY_MARY_GGM_LEAVE;
        }
        if (var_v1 != 0)
        {
            func_80800858_chhandcart(arg0, temp_a1, 2, 1);
            func_808023B4_chhandcart(temp_a1, var_v1, 0xB);
        }
        return 4;

    case EVENT_3D_SPAWN_QUEUE_CALL:
        func_80801FFC_chhandcart(arg0);
        break;
    default:
        return 0;
    }
    return 1;

}

void func_8080256C_chhandcart(Actor* arg0, GraphicsBuffers *arg1)
{
    ImageStruct *imageStruct;
    s32 var_s0;
    f32 filler;
    f32 sp50[3];
    HandcartMemory* temp_s5;
    temp_s5 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    actor_drawWithPreDrawEvent(arg0, arg1);
    if (arg0->unk7C_12)
    {
        imageStruct = asset_load(ASSET_9E2_SPRITE_GOLD_SPARKLE);
        func_800E2588(2);
        func_800E2594(arg1, imageStruct);
        ml_vec3f_assign_value(sp50, 0.06f, 0.03f, 0.06f);
        var_s0 = 0;
        for (var_s0 = 0; var_s0 != 0x3C; var_s0++)
        {
            if (temp_s5->unk87C[var_s0] != 0)
            {
                func_800E2720(arg1, 0, 0, temp_s5->unkC[var_s0 + 0x3C], sp50, temp_s5->unk87C[var_s0]);
            }
        }

        func_800E2A14(arg1);
    }
}

ActorData* chhandcart_entrypoint_0(void) 
{
    return &D_80804DC4_chhandcart;
}

void func_80802690_chhandcart(Actor* arg0)
{
    CanaryMaryMemory* temp_v0;
    f32* sp24;

    temp_v0 = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    //GameSpeed
    temp_v0->unk0 = temp_v0->unk0 - time_getDelta();
    switch (func_801022E4(arg0))
    {
    case 0x7D:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808046C0_chhandcart, 0.1f);
        if ((temp_v0->unk0 <= 0.0f) && (rand_percentChance(0.03f) != 0) && (gcdialog_hasCurrentTextId() == 0))
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808046D4_chhandcart);
            temp_v0->unk0 = 1.5f;
            return;
        }
    default:
        return;
    case 0x89:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808046C0_chhandcart, D_80804E0C_chhandcart);
        return;
    case 0x8A:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808046C0_chhandcart, D_80804E18_chhandcart);
        return;
    case 0x85:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808046E8_chhandcart, D_80804E2C_chhandcart);
        return;
    case 0x80:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808046C0_chhandcart, D_80804E38_chhandcart);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808046E8_chhandcart, 0.9f);
        break;
    }
}

void func_8080282C_chhandcart(Actor* arg0, s32 arg1, s32 arg2) 
{
    Prop* var_v0;

    if (func_80800090_chhandcart() == 1)
    {
        arg1 = 1 - arg1;
    }
    if ((arg1 != 0) || (arg2 != 0))
    {
        var_v0 = _gccubesearch_entrypoint_1(PROP_385_CANARY_MARY_RACE_2_START, arg0->position);
    }
    else
    {
        var_v0 = _gccubesearch_entrypoint_1(PROP_384_CANARY_MARY_RACE_1_START, arg0->position);
    }
    ml_vec3s_to_vec3f(arg0->position, var_v0->position);
    //Controls the rotation of canary mary when spawned in normal GGM
    arg0->rotation[1] = var_v0->FlagOrRotation;
}

void func_808028F0_chhandcart(Actor* arg0)
{
    f32 sp2C[3];
    CanaryMaryMemory* maryMemory;
    maryMemory = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    arg0->unk64_19 = collectable_isSpawned(JIGGY_C_GGM_CANARY_MARY, TYPE_1_JIGGY);
    if (_glcutDll_entrypoint_20() != 0)
    {
        //Are we in GGM
        if (map_getCurrent() == MAP_C7_GGM_GLITTER_GULCH_MINE)
        {
            func_8080282C_chhandcart(arg0, 0, 1);
            func_808031D0_chhandcart(arg0, 0x11);
        }
        else //If we're not in GGM
        {
            actor_mark_delete(arg0);
            return;
        }
    }
    else if (flag_getValue(FLAG_066_GGM_CANARY_MARY_FREED) != 0) //Canary Mary has been freed from Cage
    {
        //Are we in Canary Cave
        if (map_getCurrent() == MAP_DB_GGM_CANARY_CAVE)
        {
            actor_mark_delete(arg0);
            return;
        }
        switch (func_80800194_chhandcart(arg0))
        {
            case 0: //Default State
                func_8080282C_chhandcart(arg0, 1 - arg0->unk64_19, 0);
                break;

            case 1: //In Race
                //Race Starting (in the Race Map)
                if (arg0->unk64_19)
                {
                    maryMemory->unkC = _glsplinefind_entrypoint_0(PROP_385_CANARY_MARY_RACE_2_START, sp2C);
                }
                else
                {
                    maryMemory->unkC = _glsplinefind_entrypoint_0(PROP_384_CANARY_MARY_RACE_1_START, sp2C);
                }
                func_80800024_chhandcart(0);
                func_808031D0_chhandcart(arg0, 5);
                break;

            case 2: //Won Race
                func_8080282C_chhandcart(arg0, arg0->unk64_19, 0);
                func_808031D0_chhandcart(arg0, 0xF);
                if (arg0->unk64_19)
                {
                    maryMemory->unkC = _glsplinefind_entrypoint_0(PROP_389_CANARY_MARY_RACE_2_END_PATH, sp2C);
                }
                func_80800214_chhandcart(arg0);
                break;
        }

        if (flag_getValue(FLAG_507_GGM_CANARY_MARY_FREED_READY_TO_RACE) == 0) //If Canary Mary isn't ready yet
        {
            maryMemory->unkC = _glsplinefind_entrypoint_0(PROP_388_CANARY_MARY_PRE_RACE_PATH, arg0->position);
            func_801058C4(arg0, (s16)maryMemory->unkC, HANDCART_DATA(arg0)->unkC, 0);
            func_808031D0_chhandcart(arg0, 0x14);
        }
    }
    else if (map_getCurrent() != MAP_DB_GGM_CANARY_CAVE) //If we aren't in Canary Cave
    {
        actor_mark_delete(arg0);
        return;
    }
    else
    {
        maryMemory->unkC = _glsplinefind_entrypoint_0(PROP_384_CANARY_MARY_RACE_1_START, sp2C);
        func_80802CE8_chhandcart(arg0, 0x18);
    }
    _suexpression_entrypoint_7(arg0, 1, 0x36);
    _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1U), 45.0f, 15.0f);
}

void func_80802B74_chhandcart(Actor* arg0) 
{
    if (arg0->unk70_10 == 0x10) 
    {
        func_800904C8(0x28);
    }
    if (actor_getAdditionalMem(arg0, 1U) != NULL) 
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}

void func_80802BC8_chhandcart(Actor* arg0)
{
    CanaryMaryMemory* canaryMary;
    f32 sp20;
    float new_var;
    sp20 = 0.1f;
    canaryMary = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    func_80105A9C(arg0, HANDCART_DATA(arg0)->unkC * 10.0f);
    func_80105834(arg0);
    new_var = (mlDiffDegF(arg0->rotation[1], canaryMary->unk4) * HANDCART_DATA(arg0)->unkC) * 0.5f;
    canaryMary->unk8 = ((new_var - canaryMary->unk8) * 0.02f);    arg0->rotation[2] = canaryMary->unk8;
    canaryMary->unk4 = arg0->rotation[1];
    if (canaryMary->unkE == 0)
    {
        sp20 = 1.0f;
        canaryMary->unkE = 1U;
    }
    arg0->rotation[0] += mlDiffDegF(arg0->unk50 * 0.1f, arg0->rotation[0]) * sp20;
    arg0->rotation[1] += mlDiffDegF(arg0->unk54, arg0->rotation[1]) * sp20;
}

void func_80802CE8_chhandcart(Actor* arg0, s32 arg1)
{
    Actor* sp2C;
    CanaryMaryMemory* canaryMary;
    s32 sp24;
    s32 sp20;
    s32 temp_v0;
    s32 temp_v0_2;
    canaryMary = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    if (arg0->unk3C != 0)
    {
        sp2C = actorList_getFromMarker(arg0->unk3C);
    }
    else
    {
        sp2C = NULL;
    }
    switch (arg0->unk70_10)
    {
    case 19:
        arg0->unk64_16 = 1;
        break;

    case 23:
        func_80800AB0_chhandcart(sp2C);
        break;

    case 15:
        func_80090708(0);
        break;

    }

    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
        case 24:
            _subaddieDll_entrypoint_0(arg0);
            break;

        case 25:
            temp_v0 = activePlayer_getTransformationBit();
            if (temp_v0 != 1)
            {
                if (temp_v0 == 0x4000)
                {
                    func_808023B4_chhandcart(arg0, ASSET_FA9_DIALOG_CANARY_MARY_GGM_FREED_AS_DETONATOR, 0xB);
                    break;
                }
            }
            else //Play Open
            {
                func_808023B4_chhandcart(arg0, ASSET_F7F_DIALOG_CANARY_MARY_GGM_FREED, 0xB);
                break;
            }
            func_80802CE8_chhandcart(arg0, 0x1A);
            break;

    case 26:
        HANDCART_DATA(arg0)->unkC = 40.0f;
        func_801058C4(arg0, *((s16*)(&canaryMary->unkC)), 40.0f, 0);
        func_80802BC8_chhandcart(arg0);
        func_800C01A8(0x6B, 0);
        _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0, 0x28B0);
        break;

        case 19:
            arg0->unk64_16 = 0;
            break;

        case 20:
            //Loading into GGM from canary cave for cutscene
            //Canary Mary Freed and ready to race
            flag_setValueTrue(FLAG_507_GGM_CANARY_MARY_FREED_READY_TO_RACE);
            HANDCART_DATA(arg0)->unkC = 40.0f;
            func_8080090C_chhandcart(sp2C, 0x1F, 0x28B0, arg0->unk0);
            break;

        case 23:
            arg0->unk58 = 1.0f;
            break;

        case 5:
            func_80800998_chhandcart(sp2C, 0U, 5U, sp2C->unk0);
            func_808023B4_chhandcart(arg0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 3);
            func_801058C4(arg0, *((s16*)(&canaryMary->unkC)), HANDCART_DATA(arg0)->unkC, 0);
            break;

        case 6:
            func_800FDC28(0x15U);
            if (arg0->unk64_19)
            {
                HANDCART_DATA(arg0)->unkC = 25.0f;
            }
            else
            {
                HANDCART_DATA(arg0)->unkC = 15.0f;
            }
            break;

        case 7:
            //Win the Race
            func_80800024_chhandcart(2);
            func_80090658(1);
            break;

        case 8:
            if (func_80105AE8(arg0) < 0.93f)
            {
                func_80800A24_chhandcart(sp2C, arg0->unk64_19 ? (4) : (2), 4);
            }
            else
            {
                func_80800998_chhandcart(sp2C, 1U, 5U, arg0->unk0);
            }
            break;

        case 9:
            //Start the Race (Touching the Cart)
            func_80800024_chhandcart(1);
            func_800FDC28(0U);
            func_80800EE4_chhandcart(sp2C, 0);
            func_80800214_chhandcart(arg0);
            break;

        case 10:
            if (func_80105AE8(sp2C) < 0.93f)
            {
                func_80800A24_chhandcart(sp2C, arg0->unk64_19 ? (3) : (1), 4);
            }
            else
            {
                func_80800998_chhandcart(sp2C, 1U, 5U, sp2C->unk0);
            }
            break;

        case 14:
            arg0->unk58 = 0.5f;
            break;

        case 16:
            if (collectable_isSpawned(JIGGY_C_GGM_CANARY_MARY, TYPE_1_JIGGY) != 0) //If we've spawned the first object
            {
                sp24 = ASSET_F88_DIALOG_CANARY_MARY_GGM_RACE_2_TOO_SLOW;
            }
            else
            {
                sp24 = ASSET_F83_DIALOG_CANARY_MARY_GGM_RACE_1_TOO_SLOW;
            }
            func_80800858_chhandcart(sp2C, arg0, 3, 1);
            func_808023B4_chhandcart(arg0, sp24, 3);
            func_800FDC28(0U);
            func_800FC660(0x17U);
            break;

        case 15:
            sp20 = 0;
            func_80090658(0);
            func_80090734(1, arg0->position);
            func_80800858_chhandcart(sp2C, arg0, 2, 1);
            temp_v0_2 = func_80800090_chhandcart();
            switch (temp_v0_2)
            {
            case 1:
                if (collectable_isSpawned(JIGGY_C_GGM_CANARY_MARY, TYPE_1_JIGGY) != 0)
                {
                    sp20 = ASSET_F87_DIALOG_CANARY_MARY_GGM_RACE_2_LOSE;
                }
                else
                {
                    sp20 = ASSET_F82_DIALOG_CANARY_MARY_GGM_RACE_1_LOSE;
                }
                break;

            case 2:
                if (collectable_isSpawned(JIGGY_C_GGM_CANARY_MARY, TYPE_1_JIGGY) != 0)
                {
                    sp20 = ASSET_F89_DIALOG_CANARY_MARY_GGM_RACE_2_WIN;
                }
                else
                {
                    sp20 = ASSET_F84_DIALOG_CANARY_MARY_GGM_RACE_1_WIN;
                }
                break;

            }

            func_808023B4_chhandcart(arg0, sp20, 0xB);
            break;

        case 18:
            HANDCART_DATA(arg0)->unkC = 40.0f;
            func_801058C4(arg0, *((s16*)(&canaryMary->unkC)), 40.0f, 0);
            func_80802BC8_chhandcart(arg0);
            func_8080090C_chhandcart(sp2C, 0x1B, 0x20B0, arg0->unk0);
            break;

    }

    func_80800F4C_chhandcart(arg0);
}

void func_808031D0_chhandcart(Actor* arg0, s32 arg1) {
    func_80802CE8_chhandcart(arg0, arg1);
    if (arg0->unk3C != 0) 
    {
        func_80800FA0_chhandcart(actorList_getFromMarker(arg0->unk3C), arg1);
    }
}

void func_80803218_chhandcart(Actor* arg0, Actor* arg1)
{
    f32 var_f12;
    f32 sp18;
    f32 gamespeed;
    float new_var;
    u32 temp_v0;
    if (arg1->unk7C_0)
    {
        var_f12 = func_80105AE8(arg1);
    }
    else
    {
        var_f12 = 1.0f;
    }
    sp18 = func_80105AE8(arg0);
    gamespeed = time_getDelta();
    if (gamespeed && gamespeed)
    {
    }
    temp_v0 = arg0->unk64_19;
    if (var_f12 <= (sp18 - 6553 / 65536.0f))
    {
        func_808031D0_chhandcart(arg0, 0x10);
        return;
    }
    if (var_f12 <= (sp18 - ((temp_v0 != 0) ? (1310 / 65536.0f) : (655 / 65536.0f))))
    {
        if ((((temp_v0 != 0) ? (80.0f) : (75.0f)) - 10.0f) < HANDCART_DATA(arg0)->unkC)
        {
            HANDCART_DATA(arg0)->unkC = HANDCART_DATA(arg0)->unkC - (((temp_v0 != 0) ? (30.0f) : (20.0f)) * gamespeed);
        }
    }
    else if ((1310 / 65536.0f + sp18) <= var_f12)
    {
        new_var = (temp_v0 != 0) ? (80.0f) : (75.0f);
        if (HANDCART_DATA(arg0)->unkC < (10.0f + new_var))
        {
            HANDCART_DATA(arg0)->unkC += ((temp_v0 != 0) ? (30.0f) : (20.0f)) * gamespeed;
        }
    }
    else if (HANDCART_DATA(arg0)->unkC < ((temp_v0 != 0) ? (80.0f) : (75.0f)))
    {
        HANDCART_DATA(arg0)->unkC += ((temp_v0 != 0) ? (30.0f) : (20.0f)) * gamespeed;
    }
}

s32 func_80803448_chhandcart(Actor* arg0)
{
    u32 sp48;
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    f32 gamespeed;
    gamespeed = time_getDelta();
    ml_vec3f_copy(sp38, arg0->position);
    sp38[1] = sp38[1] + 50.0f;
    ml_vec3f_copy(sp2C, arg0->position);
    sp2C[1] -= 50.0f;
    if ((mapModel_intersectLine(sp38, sp2C, sp20, 0x20020U) == 0) || sp2C[1] < arg0->position[1])
    {
        arg0->position[1] = (arg0->position[1] - (250.0f * gamespeed));
        return 0;
    }
    return 1;
}

void func_80803514_chhandcart(Actor* arg0)
{
    f32 temp_f0_2;
    f32 sp20;
    f32 var_f0;
    s32 temp_v0;

    arg0->unk54 = func_8010CD28(arg0);
    temp_f0_2 = mlDiffDegF(arg0->rotation[1], arg0->unk54);
    if ((temp_f0_2 < (-10.0f)) || (temp_f0_2 > 10.0f))
    {
        sp20 = func_80101F24(arg0);
        temp_v0 = func_801022E4(arg0);
        switch (temp_v0)
        {
        case 0x80:
            if ((sp20 > 0.75f) && (sp20 < 0.88f))
            {
                func_80102B2C(arg0, 6.0f);
                return;
            }
            break;

        case 0x85:
            if (((sp20 > 0.76f) && (sp20 < 0.99f)) || ((sp20 > 0.25f) && (sp20 < 0.51f)))
            {
                if (temp_f0_2 > 0.0f)
                {
                    var_f0 = -6.0f;
                }
                else
                {
                    var_f0 = 6.0f;
                }
                arg0->rotation[1] = arg0->rotation[1] + var_f0;
            }
            break;

        }

    }
}

void func_80803698_chhandcart(Actor *arg0) 
{
    _sudeflect_entrypoint_1(arg0->position, 180.0f, 0.0f, 65.0f, 0x1E);
}

void func_808036D0_chhandcart(Actor *arg0, Actor* arg1) 
{
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg1, 0U);

    if (0) {}
    if (func_80105998(arg1, 0.9399872f) != 0)
    {
        sp1C->unk8F8 = 0;
        func_80800998_chhandcart(arg1, 1, 5, arg1->unk0);
    }
}

void func_80803730_chhandcart(Actor* arg0, Actor* arg1)
{
    HandcartMemory* sp1C;
    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg1, 0U);
    if (arg0->unk0)
    {
    }
    if (func_80105998(arg0, 0.9399872f) != 0)
    {
        sp1C->unk8F8 = 0;
        func_80800998_chhandcart(arg1, 1, 5, arg0->unk0);
    }
}

void chhandcart_canary_update(Actor* arg0)
{
    f32 sp44;
    Actor* sp40;
    HandcartMemory* sp3C;
    s32 pad[2];

    sp44 = time_getDelta();
    if (arg0->unk3C != 0)
    {
        sp40 = actorList_getFromMarker(arg0->unk3C);
        sp3C = (HandcartMemory*)actor_getAdditionalMem(sp40, 0U);
    }
    else
    {
        sp40 = NULL;
        sp3C = NULL;
    }
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1U), arg0->unk0, 0);
    switch (arg0->unk70_10)
    {
    case 24:
        if (flag_getValue(GGM_CANARY_CAVE_SPECIFIC_FLAG_0_CAGE_BREAK_FINISHED) != 0) //If we have spoken to canary mary in the cage
        {
            if (func_80090270() == 0)
            {
                func_80802CE8_chhandcart(arg0, 0x19);
            }
        }
        else if (flag_getValue(GGM_CANARY_CAVE_SPECIFIC_FLAG_1_CAGE_BROKEN) == 0) //If we haven't spoken to canary mary in the cage
        {
            if ((_subaddiedialog_entrypoint_3(arg0->position, (s32)arg0->rotation[1], 0x1F4, 0x46, 6) != 0) && (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_DETONATOR) != 0))
            {
                if (flag_getAndSetValue(FLAG_42A_DIALOG_GGM_CANARY_CAVE_CANARY_MARY, 1) == 0) //If we havent spoken to canary mary set flag to true
                {
                    func_808023B4_chhandcart(arg0, ASSET_F7E_DIALOG_CANARY_MARY_GGM_FIRST_MEET, 0xB);
                }
                else if (_subaddiedialog_entrypoint_6(arg0->position, (s32)arg0->rotation[1], 0x1F4, 0x46, 6) != 0)
                {
                    func_808023B4_chhandcart(arg0, ASSET_FA7_DIALOG_CANARY_MARY_GGM_REMINDER, 0xB);
                }
            }
        }
        break;
    case 26:
        func_80802BC8_chhandcart(arg0);
        if (func_80105A5C(arg0) != 0)
        {
            //Set Canary Mary Freed (Cutscene leaving Canary Cave inside)
            flag_setValueTrue(FLAG_066_GGM_CANARY_MARY_FREED);
            _glcutDll_entrypoint_6(MAP_C7_GGM_GLITTER_GULCH_MINE, 0x1A);
        }
        break;
    case 20:
        func_80802BC8_chhandcart(arg0);
        if (func_80105A5C(arg0) != 0)
        {
            func_80105634(arg0);
            func_808031D0_chhandcart(arg0, 0x15);
        }
        break;
    case 21:
        if ((func_80803448_chhandcart(arg0) != 0) && (func_80101E14(arg0, 0.999f) != 0))
        {
            func_808031D0_chhandcart(arg0, 0x16);
        }
        break;
    case 22:
        if (func_80101DDC(arg0) != 0)
        {
            func_808031D0_chhandcart(arg0, 0x17);
        }
        break;
    case 23:
        if (arg0->unk58 > 0.0f)
        {
            arg0->unk58 = arg0->unk58 - sp44;
        }
        else
        {
            _glcutDll_entrypoint_17();
            func_808031D0_chhandcart(arg0, 2);
        }
        break;
    case 2:
        func_80803698_chhandcart(arg0);
        func_80803514_chhandcart(arg0);
        if (!arg0->unk74_30)
        {
            if (activePlayer_includedInTransformMask(ALLOW_BK) != 0)
            {
                if (flag_getValue(FLAG_508_DIALOG_GGM_CANARY_MARY_RACE_INTRO) != 0)
                {
                    if (_subaddiedialog_entrypoint_6(arg0->position, (s32)arg0->rotation[1], 0xC8, 0x46, 6) != 0)
                    {
                        //Play the dialog for interacting with Canary Mary while she's next to the cart
                        func_808023B4_chhandcart(arg0, arg0->unk64_19 ? ASSET_FAE_DIALOG_CANARY_MARY_GGM_RACE_2_REMINDER : ASSET_FAD_DIALOG_CANARY_MARY_GGM_RACE_1_REMINDER, 0xB);
                    }
                }
                else if (_subaddiedialog_entrypoint_3(arg0->position, (s32)arg0->rotation[1], 0xC8, 0x46, 6) != 0)
                {
                    flag_setValueTrue(FLAG_508_DIALOG_GGM_CANARY_MARY_RACE_INTRO);
                    func_80800858_chhandcart(sp40, arg0, 2, 0);
                    if (flag_getValue(FLAG_57A_DIALOG_GGM_CANARY_MARY_FREED) != 0) //If canary Mary has been freed get the race rules talk
                    {
                        func_808023B4_chhandcart(arg0, ASSET_F80_DIALOG_CANARY_MARY_GGM_RACE_INTRO_1, 0xB);
                    }
                    else //Alternate canary Mary introduces herself them gives the race rules talk
                    {
                        func_808023B4_chhandcart(arg0, ASSET_FB7_DIALOG_CANARY_MARY_GGM_RACE_INTRO_2, 0xB);
                    }
                }
            }
            else if (flag_getValue(FLAG_054_DIALOG_GGM_DETONATOR_CANARY_MARY) != 0) //if the Detonator has talked to canary mary
            {
                if (_subaddiedialog_entrypoint_6(arg0->position, (s32)arg0->rotation[1], 0xC8, 0x46, 6) != 0)
                {
                    func_808023B4_chhandcart(arg0, arg0->unk64_19 ? ASSET_FB2_DIALOG_CANARY_MARY_GGM_RACE_2_REMINDER_AS_DETONATOR : ASSET_FB1_DIALOG_CANARY_MARY_GGM_RACE_1_REMINDER_AS_DETONATOR, 0xB);
                }
            }
            else if (_subaddiedialog_entrypoint_3(arg0->position, (s32)arg0->rotation[1], 0xC8, 0x46, 6) != 0)
            {
                //Set Detonator talks to canary mary flag
                flag_setValueTrue(FLAG_054_DIALOG_GGM_DETONATOR_CANARY_MARY);
                func_808023B4_chhandcart(arg0, ASSET_FB0_DIALOG_CANARY_MARY_GGM_MEET_AS_DETONATOR, 0xB);
            }
        }
        break;
    case 5:
        func_80803514_chhandcart(arg0);
        func_80803698_chhandcart(arg0);
        func_80802BC8_chhandcart(arg0);
        break;
    case 6:
        func_80803218_chhandcart(arg0, sp40);
        func_80802BC8_chhandcart(arg0);
        if (func_80105998(sp40, 0.05f) != 0)
        {
            sp3C->unk8F8 = 1;
            func_80800A24_chhandcart(sp40, sp40->unk64_19 ? 3 : 1, 4);
        }
        func_808036D0_chhandcart(arg0, sp40);
        if (func_80105A5C(arg0) != 0)
        {
            func_808031D0_chhandcart(arg0, 9);
        }
        break;
    case 7:
        func_80803218_chhandcart(arg0, sp40);
        func_80802BC8_chhandcart(arg0);
        func_80803730_chhandcart(arg0, sp40);
        if (activePlayer_isStable() != 0)
        {
            func_808031D0_chhandcart(arg0, 8);
        }
        if (func_80105A5C(arg0) != 0)
        {
            func_808031D0_chhandcart(arg0, 0xC);
        }
        break;
    case 8:
        func_80803218_chhandcart(arg0, sp40);
        func_80802BC8_chhandcart(arg0);
        func_80803730_chhandcart(arg0, sp40);
        if (func_80105A5C(arg0) != 0)
        {
            func_808031D0_chhandcart(arg0, 0xC);
        }
        break;
    case 9:
        func_808036D0_chhandcart(arg0, sp40);
        if (func_80105A5C(sp40) != 0)
        {
            func_80800EA0_chhandcart(sp40);
            func_80800EE4_chhandcart(sp40, 0);
        }
        if ((func_80803448_chhandcart(arg0) != 0) && (func_80101E14(arg0, 0.999f) != 0))
        {
            func_808031D0_chhandcart(arg0, 0xA);
        }
        break;
    case 10:
        func_808036D0_chhandcart(arg0, sp40);
        func_80803698_chhandcart(arg0);
        if (func_80105A5C(sp40) != 0)
        {
            func_80800EA0_chhandcart(sp40);
            func_80800EE4_chhandcart(sp40, 0);
        }
        if (func_80101DDC(arg0) != 0)
        {
            func_808031D0_chhandcart(arg0, 0xB);
        }
        break;
    case 11:
        func_808036D0_chhandcart(arg0, sp40);
        func_80803698_chhandcart(arg0);
        func_80803514_chhandcart(arg0);
        if (func_80105A5C(sp40) != 0)
        {
            func_80800EE4_chhandcart(sp40, 0);
            func_808031D0_chhandcart(arg0, 0xE);
        }
        break;
    case 12:
        if ((func_80803448_chhandcart(arg0) != 0) && (func_80101E14(arg0, 0.999f) != 0))
        {
            func_808031D0_chhandcart(arg0, 0xD);
        }
        break;
    case 13:
        func_80803698_chhandcart(arg0);
        if (func_80101DDC(arg0) != 0)
        {
            func_808031D0_chhandcart(arg0, 0xE);
        }
        break;
    case 14:
        if (arg0->unk58 > 0.0f)
        {
            arg0->unk58 = arg0->unk58 - sp44;
        }
        else
        {
            func_80800214_chhandcart(arg0);
        }
        break;
    case 15:
        func_80803514_chhandcart(arg0);
        func_80803698_chhandcart(arg0);
        break;
    case 18:
        if (HANDCART_DATA(arg0)->unkC < 150.0f)
        {
            HANDCART_DATA(arg0)->unkC = HANDCART_DATA(arg0)->unkC + (50.0f * sp44);
        }
        func_80802BC8_chhandcart(arg0);
        if (func_80105A5C(arg0) != 0)
        {
            func_80105634(arg0);
            if (_gclevel_entrypoint_3(0x18) != 0)
            {
                _glcutDll_entrypoint_6(0x136, 0x55);
            }
            else
            {
                func_80800AB0_chhandcart(sp40);
                sp40->unk3C = 0;
                actor_mark_delete(arg0);
            }
        }
        break;
    }
    func_80802690_chhandcart(arg0);
    if ((sp3C != NULL))
    {
        switch (sp3C->unk8F5)
        {
        case 2:
        case 4:
            func_80800B00_chhandcart(sp40);
            func_80800528_chhandcart(sp40);
            break;
        }
    }
}

//Update Function
s32 chhandcart_canary_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    HandcartMemory* temp_t0;
    u32 temp_a0;
    Actor* temp_s0;
    Actor* var_a2;

    if (arg1 >= 0x30)
    {
        if (arg1 == EVENT_52_DIALOG_CAMERA_FRAMING)
        {
            goto case52;
        }
        return 0;
    }
    switch (arg1)
    {
    case EVENT_0E_CAMERA_UPDATE:
        func_80802400_chhandcart(arg0, arg2);
        return 3;
    case EVENT_2F_ACTOR_DIALOG_EVENT: //Callback from dialog ending
        temp_t0 = (HandcartMemory*)actor_getAdditionalMem(actorList_getFromMarker(arg0->unk3C), 0U);
        switch (*(s16*)&arg2)
        {
        case ASSET_F84_DIALOG_CANARY_MARY_GGM_RACE_1_WIN:
            //Won Race 1
            //Spawn jiggy of flag C
            collectable_spawnItem(JIGGY_C_GGM_CANARY_MARY, TYPE_1_JIGGY, temp_t0->rewardSpawn, 1, arg0->unk0);
            break;
        case ASSET_F89_DIALOG_CANARY_MARY_GGM_RACE_2_WIN:
            //Won Race 2
            //Spawn Cheato page of flag 4
            collectable_spawnItem(CHEATO_PAGE_4_GGM_CANARY_MARY, TYPE_4_CHEATO, temp_t0->rewardSpawn, 1, arg0->unk0);
            break;
        }
        break;
    case EVENT_0D_COLLECTABLE_SPAWNED:
        temp_s0 = actorList_getFromMarker(arg0->unk3C);
        switch (arg2 & 0xFFFF)
        {
        case 1:
            func_8080090C_chhandcart(temp_s0, 0x1D, 0x2000, event_getPointer());
            break;
        case 4:
            func_8080090C_chhandcart(temp_s0, 0x19, 0x2000, event_getPointer());
            break;
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED: //Callback from dialog ending
        if (arg0->unk3C != 0)
        {
            var_a2 = actorList_getFromMarker(arg0->unk3C);
        }
        else
        {
            var_a2 = NULL;
        }
        switch (*(s16*)&arg2)
        {
            case ASSET_F7F_DIALOG_CANARY_MARY_GGM_FREED:
            case ASSET_FA9_DIALOG_CANARY_MARY_GGM_FREED_AS_DETONATOR:
                //Set Canary Mary Cage Opened
                flag_setValueTrue(FLAG_57A_DIALOG_GGM_CANARY_MARY_FREED);
                func_80802CE8_chhandcart(arg0, 0x1A);
                break;
            case ASSET_F80_DIALOG_CANARY_MARY_GGM_RACE_INTRO_1:
            case ASSET_FB7_DIALOG_CANARY_MARY_GGM_RACE_INTRO_2:
                //Canary Mary talk before race 1
                func_80800AB0_chhandcart(var_a2);
                func_808031D0_chhandcart(arg0, 2);
                break;
            case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
                //3..2..1..Go
                func_808031D0_chhandcart(arg0, 6);
                break;
            case ASSET_F83_DIALOG_CANARY_MARY_GGM_RACE_1_TOO_SLOW:
            case ASSET_F88_DIALOG_CANARY_MARY_GGM_RACE_2_TOO_SLOW:
                //Just too slow Reset the race state
                func_808001D0_chhandcart(arg0, 0);
                func_808000B4_chhandcart(arg0);
                func_800904C8(0x28U);
                break;
            case ASSET_F82_DIALOG_CANARY_MARY_GGM_RACE_1_LOSE:
                //Mary Wins
                func_80800AB0_chhandcart(var_a2);
                func_808031D0_chhandcart(arg0, 2);
                break;
            case ASSET_F87_DIALOG_CANARY_MARY_GGM_RACE_2_LOSE:
                //Mary Wins
                func_80800AB0_chhandcart(var_a2);
                func_808031D0_chhandcart(arg0, 2);
                break;
            case ASSET_F85_DIALOG_CANARY_MARY_GGM_RACE_2_INTRO:
                //Canary Mary Wants another Race
                func_80800AB0_chhandcart(var_a2);
                func_808031D0_chhandcart(arg0, 2);
                arg0->unk64_19 = 1;
                var_a2->unk64_19 = 1;
                break;
            case ASSET_FAF_DIALOG_CANARY_MARY_GGM_LEAVE:
                //Canary Mary Leaves CCL
                func_80800AB0_chhandcart(var_a2);
                func_808031D0_chhandcart(arg0, 0x12);
                break;
        }
        arg0->unk74_30 = 0;
        break;
    case52://Such a weird thing to do
        if (func_801022E4(arg0) == 0x7D)
        {
            _gcdialogcamera_entrypoint_3(D_80804E4C_chhandcart, arg0->scale);
        }
        else
        {
            _gcdialogcamera_entrypoint_3(D_80804E5C_chhandcart, arg0->scale);
        }
        break;
    case EVENT_1F_ACTOR_PRE_DRAW:
        actor_predrawMethod(arg0);
        if ((arg0->unk70_10 == 0x18) || (arg0->unk70_10 == 0x19))
        {
            modelRender_setAppendageVisibility(3, 1);
        }
        else
        {
            modelRender_setAppendageVisibility(3, 0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_8080436C_chhandcart(Actor* arg0, GraphicsBuffers *arg1)
{
    actor_drawWithPreDrawEvent(arg0, arg1);
}

f32 chhandcart_entrypoint_1(ActorMarker *arg0)
{
    return func_80101F24(actorList_getFromMarker(arg0));
}

ActorData* chhandcart_entrypoint_2(void) 
{
    return &D_80804E6C_chhandcart;
}

