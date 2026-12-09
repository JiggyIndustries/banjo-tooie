#include "ch/bubbleelevator.h"

#define ELEVATOR_DATA(arg0) ((BubbleElevatorActorData*)(arg0->actorData))


void func_80800124_chbubbleelevator(Actor* arg0);
void func_80800A10_chbubbleelevator(Actor* arg0, GraphicsBuffers *arg1);
void func_80800000_chbubbleelevator(Actor* arg0);
s32 func_8080090C_chbubbleelevator(Actor* arg0, s32 arg1, s32 arg2);

BubbleWarpData D_80800C20_chbubbleelevator[2] = {{0, 2, 0, 0, 0x14, 0x136, 3e+03f, 0.5f, 1.0f}, {0x1F, 0x21, 0, 0, 5, 0x15A, -3e+03f, 1.5f, 1.0f}};
s16 D_80800C50_chbubbleelevator[4] = {19, SFX_486_BOILING_AND_BUBBLING, 2, 0};
ActorData D_80800C58_chbubbleelevator = {MARKER_356_BUBBLE_ELEVATOR, PROP_412_BUBBLE_ELEVATOR, 0xFFFF, 1, NULL, func_80800124_chbubbleelevator, func_80105834, func_80800A10_chbubbleelevator,
    0x3E8, 0, 0.0f, 0, 0, {{2, 1}}, NULL, func_80108ED0, 0, 0, func_80800000_chbubbleelevator,
    actor_new, {{-32768, 1024}}, func_8080090C_chbubbleelevator, NULL};

//Setup
void func_80800000_chbubbleelevator(Actor* arg0)
{
    s32 sp24;
    Prop* temp_v0;
    s32 var_a1;
    MapId temp_v0_2;

    ELEVATOR_DATA(arg0)->unkC = arg0->position[1];
    temp_v0 = _gccubesearch_entrypoint_0(PROP_299_POINT_D_UNKNOWN, arg0);
    if (temp_v0 != 0)
    {
        _gspropctrl_entrypoint_11(temp_v0, ELEVATOR_DATA(arg0)->unk0);
    }
    temp_v0_2 = map_getCurrent();
    if (temp_v0_2 != MAP_136_CCL_CLOUD_CUCKOOLAND) //If Map is not CCL
    {
        if (temp_v0_2 == MAP_15A_IOH_WASTELAND) //If Map is Wasteland
        {
            arg0->unk79_4 = 0;
        }
    }
    else //If Map is CCL
    {
        arg0->unk79_4 = 1;
    }
    //If world 7 is unlocked
    if (_sujiggy_entrypoint_20(7) != 0)
    {
        flag_setValueTrue(FLAG_399_CCL_OPEN);
    }
    //Check if the World Open Cheat is active
    var_a1 = cheat_isActive(0xB) != 0;
    if (var_a1 != 0)
    {
        var_a1 = _glcutDll_entrypoint_19(0x81) == 0;
    }
    sp24 = var_a1;
    //Check the world 7 unlock flag if false
    if ((flag_getValue(FLAG_399_CCL_OPEN) == 0) && (var_a1 == 0))
    {
        func_808004DC_chbubbleelevator(arg0, 8);
    }
    //0x6CA Controls whether the elevator is used when entering a level with an elevator
    else if (flag_getValue(FLAG2_6CA_USING_BUBBLE_ELEVATOR) != 0)
    {
        func_808004DC_chbubbleelevator(arg0, 1);
    }
    else
    {
        func_808004DC_chbubbleelevator(arg0, 4);
    }
    arg0->unk50 = 0.0f;
    arg0->unk54 = 0.0f;
}

//Functionality Update
void func_80800124_chbubbleelevator(Actor* arg0) 
{
    s32 sp44;
    f32 sp38[3];

    func_808008A8_chbubbleelevator(arg0);
    switch (arg0->unk70_10)
    {
    case 1:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            func_808004DC_chbubbleelevator(arg0, 2);
        }
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800C50_chbubbleelevator);
        _subaddieaudioloop_entrypoint_0(arg0, func_800F12D4(arg0->unk58, 0.0f, 5.0f, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk10, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk14));
        func_800F8294(character_getActiveIndex(), arg0->position);
        return;
    case 2:
        func_800F8294(character_getActiveIndex(), arg0->position);
        return;
    case 3:
        if (ELEVATOR_DATA(arg0)->unk1C < 1.0f)
        {
            _sudeflect_entrypoint_0(arg0->position, 75.0f, 140.0f, 0x1E);
        }
        if (timer_reachedZero_dupe(&ELEVATOR_DATA(arg0)->unk1C) != 0)
        {
            func_808004DC_chbubbleelevator(arg0, 4);
            return;
        }
    default:
        return;
    case 4:
        sp44 = 0;
        //Are we touching the bubble
        if (func_8010C500(arg0) != 0)
        {
            //Check if we're banjo and kazooie
            if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK) != 0)
            {
                func_808004DC_chbubbleelevator(arg0, 5);
            }
            else
            {
                //Have we been told about the bubble only being accessible as banjo and kazooie
                if (flag_getValue(FLAG2_6EA_BUBBLE_AS_BK_WARNING) == 0)
                {
                    //Set the listened to flag and talk to player
                    flag_setValueTrue(FLAG2_6EA_BUBBLE_AS_BK_WARNING);
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1229_DIALOG_JAMJARS_BUBBLE_AS_BK_WARNING, 3, arg0->position, ZOOMBOX_SPRITE_6F_JAMJARS);
                }
                sp44 = 1;
            }
        }
        else
        {
            sp44 = 1;
        }
        //Repel the player if they're not banjo and kazooie
        if (sp44 != 0)
        {
            _sudeflect_entrypoint_0(arg0->position, 75.0f, 140.0f, 0x1E);
            return;
        }
        break;
    case 5:
        //Used when doing the little popup animation when getting into the bubble
        //Get Player Coordinates
        character_getCoords(character_getActiveIndex(), sp38);
        //If the player coordinates is within 50.0f of the bubble start moving bubble
        if (position_isWithinRangeOf(arg0->position, 50.0f, sp38) != 0)
        {
            func_808004DC_chbubbleelevator(arg0, 6);
            return;
        }
        break;
    case 6:
        //Wait for a few seconds before initiating warp
        if (timer_reachedValueInc(&arg0->unk58, 4.75f) != 0)
        {
            func_808004DC_chbubbleelevator(arg0, 7);
        }
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800C50_chbubbleelevator);
        _subaddieaudioloop_entrypoint_0(arg0, func_800F12D4(arg0->unk58, 0.0f, 5.0f, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk10, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk14));
        //Set Player Position to the bubble's position
        func_800F8294(character_getActiveIndex(), arg0->position);
        return;
    case 7:
        timer_reachedValueInc(&arg0->unk58, 5.0f);
        func_808004DC_chbubbleelevator(arg0, 1);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800C50_chbubbleelevator);
        _subaddieaudioloop_entrypoint_0(arg0, func_800F12D4(arg0->unk58, 0.0f, 5.0f, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk10, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk14));
        //Set Player Position to the bubble's position
        func_800F8294(character_getActiveIndex(), arg0->position);
        return;
    case 9:
        if (timer_reachedZero_dupe(&ELEVATOR_DATA(arg0)->unk10) != 0)
        {
            //Set World Unlocked True
            flag_setValueTrue(FLAG_399_CCL_OPEN);
            func_808004DC_chbubbleelevator(arg0, 4);
        }
        arg0->scale = func_800F12D4(ELEVATOR_DATA(arg0)->unk10, ELEVATOR_DATA(arg0)->unk14, 0.0f, 0.05f, 1.0f);
        break;
    }
}

void func_808004DC_chbubbleelevator(Actor* arg0, s32 arg1)
{
  int new_var2;
  Actor *new_var;
  // BUG: sp2C is written as three floats, two past the end.
#ifdef AVOID_UB
  f32 sp2C[3];
#else
  f32 sp2C; // three floats: the last two lie over new_var and new_var2, which are only in registers
#endif
  switch (arg1)
  {
    case 1:
        arg0->unk58 = 5.0f;
        func_808008A8_chbubbleelevator(arg0);
        func_800F7B9C(character_getActiveIndex(), 0x7C);
        func_800F8294(character_getActiveIndex(), arg0->position);
#ifdef AVOID_UB
        ml_vec3f_assign_value(sp2C, 0.0f, func_800F1DF4(arg0->position, ELEVATOR_DATA(arg0)->unk0), 0.0f);
        character_setRotation(character_getActiveIndex(), sp2C);
#else
        ml_vec3f_assign_value(&sp2C, 0.0f, func_800F1DF4(arg0->position, ELEVATOR_DATA(arg0)->unk0), 0.0f);
        character_setRotation(character_getActiveIndex(), &sp2C);
#endif
        func_800F80E4(character_getActiveIndex(), 0);
        _capod_entrypoint_13(arg0->unk0, arg0->unk0, D_80800C20_chbubbleelevator[(u32) arg0->unk79_4].unk0, 0x2001);
        arg0->unk6C_0 = viMgr_getRetracesPerFrame();
        viMgr_setRetracesPerFrame(3);
        new_var2 = 0;
        ELEVATOR_DATA(arg0)->unk1C = new_var2;
        _subaddieDll_entrypoint_4(arg0, 1U);
        comusic_playTrack(0x4A);
        break;

    case 3:
        func_800C3F48(0x665F4000 + SFX_4B1_TWINKLY_POP);
        //Set Bubble Flag False
        flag_setValueFalse(FLAG2_6CA_USING_BUBBLE_ELEVATOR);
        arg0->unk58 = 0.0f;
        func_808008A8_chbubbleelevator(arg0);
        func_800F78EC(character_getActiveIndex(), ELEVATOR_DATA(arg0)->unk0, 840.0f, -1500.0f);
        ELEVATOR_DATA(arg0)->unk1C = 2.0f;
        arg0->unk50 = 3.0f;
        _subaddieaudioloop_entrypoint_2(arg0);
        func_800FC74C(0x4A);
        func_800F80E4(character_getActiveIndex(), 1);
        break;

    case 4:
        ELEVATOR_DATA(arg0)->unk1C = 0.0f;
        arg0->unk58 = 0.0f;
        _subaddieDll_entrypoint_4(arg0, 0U);
        if (arg0->unk6C_0 != 0)
        {
            viMgr_setRetracesPerFrame(arg0->unk6C_0);
        }
        break;

    case 5:
        //Entering Bubble
        func_800C3F48(0x7FF19000 + SFX_4D5_UNKNOWN);
        //Move the character towards the bubble
        func_800F78EC(character_getActiveIndex(), arg0->position, 840.0f, -1500.0f);
        new_var = arg0;
        _subaddieDll_entrypoint_4(new_var, 1U);
        break;

    case 6:
        //Moving Bubble
        func_800C3F48(0x665F4000 + SFX_4B1_TWINKLY_POP);
        comusic_playTrack(0x4A);
        //Set Bubbled Flag True
        flag_setValueTrue(FLAG2_6CA_USING_BUBBLE_ELEVATOR);
        arg0->unk58 = 0.0f;
        func_808008A8_chbubbleelevator(arg0);
        //Set Bubbled Animation State
        func_800F7B9C(character_getActiveIndex(), 0x7C);
        func_800F80E4(character_getActiveIndex(), 0);
        //Move Player to bubble position
        func_800F8294(character_getActiveIndex(), arg0->position);
        //Set Cutscene camera
        _capod_entrypoint_13(arg0->unk0, arg0->unk0, D_80800C20_chbubbleelevator[(u32) arg0->unk79_4].unk1, 0x4001);
        arg0->unk6C_0 = viMgr_getRetracesPerFrame();
        viMgr_setRetracesPerFrame(3);
        arg0->unk50 = 3.0f;
        break;

    case 7:
        //Reached end of bubble route
        //Warp the player
        _gcgoto_entrypoint_1(D_80800C20_chbubbleelevator[(u32) arg0->unk79_4].mapId, D_80800C20_chbubbleelevator[(u32) arg0->unk79_4].entranceId);
        _subaddieaudioloop_entrypoint_2(arg0);
        func_800FC74C(0x4A);
        break;

    case 8:
        //The world is not unlocked
        func_80103110(arg0, 0);
        break;

    case 9:
        func_80103110(arg0, 1);
        _subaddieDll_entrypoint_4(arg0, 1U);
        arg0->scale = 0.05f;
        arg0->unk50 = 3.0f;
        ELEVATOR_DATA(arg0)->unk10 = ELEVATOR_DATA(arg0)->unk14;
        func_800C3F48(0x7FFF4000 + SFX_68B_BUBBLE_ELEVATOR_APPEAR);
        break;

  }
  //Delete The Bubble
  func_80101FDC(arg0, arg1);
}

//Update bubble vertical position
void func_808008A8_chbubbleelevator(Actor* arg0)
{
    arg0->position[1] = func_800F12D4(arg0->unk58, 0.0f, 5.0f, 0.0f, D_80800C20_chbubbleelevator[arg0->unk79_4].unkC) + ELEVATOR_DATA(arg0)->unkC;
}

s32 func_8080090C_chbubbleelevator(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_07_ACTIVATE:
        ELEVATOR_DATA(arg0)->unk14 = arg2;
        func_808004DC_chbubbleelevator(arg0, 9);
        return 1;
    case EVENT_0B_CAMERA_PATH_ENDED:
        //Triggered on bubble reaching the destination
        if (arg2 == D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk0)
        {
            //Exit Bubble
            func_808004DC_chbubbleelevator(arg0, 3);
        }
        //If we're in CCL and Canary Mary is not in CCL
        if ((map_getCurrent() == MAP_136_CCL_CLOUD_CUCKOOLAND) && (arg2 == D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk0 && (flag_getValue(FLAG_504_CCL_CANARY_MARY_ARRIVED) == 0)))
        {
            return event_sendToActorsOfType(PROP_383_CCL_CANARY_MARY, EVENT_0B_CAMERA_PATH_ENDED, arg2);
        }
        return 2;
    default:
        return 0;
    }
}

//Draw Update
void func_80800A10_chbubbleelevator(Actor* arg0, GraphicsBuffers *arg1) {
    f32 sp5C;
    f32 sp58;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp38[2];

    if (arg0->unk70_10 != 8)
    {
        timer_reachedZero_dupe(&arg0->unk50);
        arg0->unk54 += (time_getDelta() * ml_map_f(arg0->unk50, 0.0f, 3.0f, 1.0f, 3.0f));
        if (arg0->unk54 > 1.0f)
        {
            arg0->unk54 = (arg0->unk54 - 1.0f);
        }
        sp5C = arg0->unk54 * 360.0f;
        sp58 = ml_map_f(arg0->unk50, 0.0f, 3.0f, 0.075f, 0.200000003f);
        ml_vec3f_copy(sp4C, arg0->position);
        sp4C[1] += 75.0f;
        viewport_getPosition_vec3f(sp40);
        func_800F18FC(sp4C, sp40, sp38);
        func_800EEBF0(sp40, sp38, 75.0f);
        ml_vec3f_add(sp4C, sp40);
        sp38[0] = (ml_sin_deg(sp5C) * sp58) + 1.0f;
        sp38[1] = (ml_cos_deg(sp5C) * sp58) + 1.0f;
        arg0->unk7C_12 = _chbubble_entrypoint_0(arg1, sp4C, sp38, arg0->scale, 4000.0f);
    }
}

ActorData* chbubbleelevator_entrypoint_0(void)
{
    return &D_80800C58_chbubbleelevator;
}
