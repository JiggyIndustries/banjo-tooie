#include "gc/newpause.h"

extern f32 D_808021CC_gcnewpause[6];
extern f32 D_808021E4_gcnewpause[6];

extern s16 D_808021C0_gcnewpause[6];
extern u8 D_8012762D;

Option D_80801FE0_gcnewpause[5] = {
	{ZOOMBOX_SPRITE_0C_BANJO, 0, 0, 0, 0}, {ZOOMBOX_SPRITE_00_HUD_GLOWBO, 1, 1, 0, 0}, {ZOOMBOX_SPRITE_13_BLUE_JINJO, 2, 1, 1, 0}, {ZOOMBOX_SPRITE_01_HUD_JIGGY, 3, 1, 0xE, 0}, {ZOOMBOX_SPRITE_9E_ANGEL_BOTTLES, 4, 2, 0, 1}};
Option D_80802000_gcnewpause[4] = {{ZOOMBOX_SPRITE_0C_BANJO, 0, 0, 0, 0}, {ZOOMBOX_SPRITE_00_HUD_GLOWBO, 1, 1, 0, 0}, {ZOOMBOX_SPRITE_01_HUD_JIGGY, 3, 1, 0xE, 0}, {ZOOMBOX_SPRITE_9E_ANGEL_BOTTLES, 4, 2, 0, 1}};
Option D_80802018_gcnewpause[4] = {{ZOOMBOX_SPRITE_0C_BANJO, 0, 0, 0, 0}, {ZOOMBOX_SPRITE_13_BLUE_JINJO, 2, 1, 1, 0}, {ZOOMBOX_SPRITE_01_HUD_JIGGY, 3, 1, 0xE, 0}, {ZOOMBOX_SPRITE_9E_ANGEL_BOTTLES, 4, 2, 0, 1}};
Option D_80802030_gcnewpause[3] = {{ZOOMBOX_SPRITE_0C_BANJO, 0, 0, 0, 0}, {ZOOMBOX_SPRITE_01_HUD_JIGGY, 3, 1, 0xE, 0}, {ZOOMBOX_SPRITE_9E_ANGEL_BOTTLES, 4, 2, 0, 1}};
Option D_80802044_gcnewpause[3] = {{ZOOMBOX_SPRITE_0C_BANJO, 0, 0, 0, 0}, {ZOOMBOX_SPRITE_10_MUMBO, 1, 3, 0, 1}, {ZOOMBOX_SPRITE_0D_KAZOOIE, 2, 4, 0, 1}};
Option D_80802058_gcnewpause[2] = {{ZOOMBOX_SPRITE_0C_BANJO, 0, 0, 0, 0}, {ZOOMBOX_SPRITE_0D_KAZOOIE, 1, 4, 0, 1}};
Option D_80802064_gcnewpause[2] = {{ZOOMBOX_SPRITE_0C_BANJO, 0, 0, 0, 0}, {ZOOMBOX_SPRITE_0D_KAZOOIE, 1, 4, 0, 1}};
PauseOption D_80802070_gcnewpause[7] = {
	{ASSET_1863_DIALOG_PAUSE_MENU, 1, 3, D_80802030_gcnewpause}, {ASSET_1863_DIALOG_PAUSE_MENU, 1, 4, D_80802000_gcnewpause},
	{ASSET_1863_DIALOG_PAUSE_MENU, 1, 4, D_80802018_gcnewpause}, {ASSET_1863_DIALOG_PAUSE_MENU, 1, 5, D_80801FE0_gcnewpause},
	{ASSET_1867_DIALOG_PAUSE_MENU_RESTART_QUIT, 1, 3, D_80802044_gcnewpause}, {ASSET_1868_DIALOG_PAUSE_MENU_MULTIPLAYER, 0, 2, D_80802058_gcnewpause},
	{ASSET_186E_DIALOG_PAUSE_MENU_CONTINUE_QUIT, 0, 2, D_80802064_gcnewpause}};
TotalsFlags D_808020A8_gcnewpause[12] = {
	{LEVEL_10_MAYAHEM_TEMPLE, 5}, {LEVEL_F_GLITTER_GULCH_MINE, 6}, {LEVEL_12_WITCHYWORLD, 7}, {LEVEL_14_JOLLY_ROGERS_LAGOON, 8}, {LEVEL_15_TERRYDACTYLAND, 9}, {LEVEL_16_GRUNTY_INDUSTRIES, 0xA},
	{LEVEL_17_HAILFIRE_PEAKS, 0xB}, {LEVEL_18_CLOUD_CUCKOOLAND, 0xC}, {LEVEL_19_CAULDRON_KEEP, 0xD}, {LEVEL_1A_ISLE_O_HAGS, 4}, {LEVEL_13_SPIRAL_MOUNTAIN, 3}, {LEVEL_0_NONE, 2}};
InventoryDisplay D_808020D8_gcnewpause[19] = {
	{ITEM_49_EMPTY_HONEYCOMB, 0x11, 0x3C}, {ITEM_4A_CHEATO_PAGE, 0x12, 0x3C}, {ITEM_48_GLOWBO, 0x13, 0x3C}, {ITEM_4F_GOLD_RELIC, 0x14, 0x3C}, {ITEM_4D_BIG_TOP_TICKET, 0x15, 0x3C},
	{ITEM_4B_BURGER, 0x16, 0x3C}, {ITEM_4C_FRIES, 0x17, 0x3C}, {ITEM_4E_DOUBLOON, 0x18, 0x3C}, {ITEM_51_BOGGY_FISH, 0x19, 0x3C}, {ITEM_50_BEANSTALK_SEED, 0x1A, 0x3C},
	{ITEM_52_SNS_EGG, 0x2B, 0x3C}, {ITEM_53_ICE_KEY, 0x2C, 0x3C}, {ITEM_40_NORMAL_EGGS, 4, ABILITY_31_EGGS_NORMAL}, {ITEM_41_FIRE_EGGS, 5, ABILITY_2C_EGGS_FIRE}, {ITEM_42_ICE_EGGS, 7, ABILITY_2F_EGGS_ICE},
	{ITEM_43_GRENADE_EGGS, 6, ABILITY_2D_EGGS_GRENADE}, {ITEM_44_CLOCKWORK_KAZOOIE_EGGS, 8, ABILITY_2E_EGGS_CLOCKWORK}, {ITEM_46_RED_FEATHER, 3, ABILITY_09_BK_FLYING}, {ITEM_47_GOLD_FEATHER, 9, ABILITY_12_BK_WONDERWING}};
s8 D_80802124_gcnewpause[10] = {0x15, 0x11, 0xD, 0xA, 7, 5, 3, 2, -1, -1};
ItemCountDisplay D_80802130_gcnewpause[7] = {
	{1, 8, 0x1B}, {2, 0xC, 0x1C}, {4, 0x3B, 0x1D}, {3, 0xD, 0x1E}, {6, 2, 0x1F}, {0, 0x16, 0x20}, {-1, 0, 0}};
AbilityTracking D_8080215C_gcnewpause[25] = {
	{LEVEL_10_MAYAHEM_TEMPLE, ABILITY_14_GRIP_GRAB}, {LEVEL_10_MAYAHEM_TEMPLE, ABILITY_15_BREEGULL_BLASTER}, {LEVEL_10_MAYAHEM_TEMPLE, ABILITY_16_EGG_AIM}, {LEVEL_F_GLITTER_GULCH_MINE, ABILITY_19_BILL_DRILL}, {LEVEL_F_GLITTER_GULCH_MINE, ABILITY_1A_BEAK_BAYONET}, {LEVEL_12_WITCHYWORLD, ABILITY_1B_AIRBORNE_EGG_AIM}, {LEVEL_12_WITCHYWORLD, ABILITY_1C_SPLIT_UP},
	{LEVEL_12_WITCHYWORLD, ABILITY_29_PACK_WHACK}, {LEVEL_14_JOLLY_ROGERS_LAGOON, ABILITY_1E_TALON_TORPEDO}, {LEVEL_14_JOLLY_ROGERS_LAGOON, ABILITY_1F_SUB_AQUA_EGG_AIM}, {LEVEL_14_JOLLY_ROGERS_LAGOON, ABILITY_1D_WING_WHACK}, {LEVEL_15_TERRYDACTYLAND, ABILITY_26_SPRINGY_STEP_SHOES}, {LEVEL_15_TERRYDACTYLAND, ABILITY_27_TAXI_PACK}, {LEVEL_15_TERRYDACTYLAND, ABILITY_28_HATCH_EGGS},
	{LEVEL_16_GRUNTY_INDUSTRIES, ABILITY_25_CLAW_CLAMBER_BOOTS}, {LEVEL_16_GRUNTY_INDUSTRIES, ABILITY_23_SNOOZE_PACK}, {LEVEL_16_GRUNTY_INDUSTRIES, ABILITY_24_LEG_SPRING}, {LEVEL_17_HAILFIRE_PEAKS, ABILITY_21_SHACK_PACK}, {LEVEL_17_HAILFIRE_PEAKS, ABILITY_22_GLIDE}, {LEVEL_18_CLOUD_CUCKOOLAND, ABILITY_2A_SACK_PACK}, {LEVEL_1A_ISLE_O_HAGS, ABILITY_2C_EGGS_FIRE},
	{LEVEL_1A_ISLE_O_HAGS, ABILITY_2D_EGGS_GRENADE}, {LEVEL_1A_ISLE_O_HAGS, ABILITY_2E_EGGS_CLOCKWORK}, {LEVEL_1A_ISLE_O_HAGS, ABILITY_2F_EGGS_ICE}, {-1, 0}};

//Setup Pause Menu
PauseState* gcnewpause_entrypoint_0(u32 arg0)
{
	u8 dummy[0x8];
	PauseState* pauseMemory;
	s32 index;
	pauseMemory = heap_alloc(_gcnewoption_entrypoint_2() + offsetof(PauseState, optionState));
	bzero(pauseMemory, offsetof(PauseState, optionState));
	pauseMemory->unkC = arg0;
	func_80800534_gcnewpause(pauseMemory, 1U);
	for (index = 0; index < 10; index++)
	{
		pauseMemory->HeaderAndButtonOffset += D_80802124_gcnewpause[index];
	}

	return pauseMemory;
}

//Close and Free Pause Menu
void gcnewpause_entrypoint_1(PauseState* a0)
{
	func_80800534_gcnewpause(a0,0x4);
	heap_free(a0);
}

// Per-frame update of the pause menu.
u32 gcnewpause_entrypoint_2(PauseState* pauseMenu)
{
	s32 unk_0;
	s32 unk_1;
	f32 stick[2];
	func_800D2574();
	func_800C0438();
	func_800E8A68();
	switch (pauseMenu->PageIndex)
	{
	case 1:
		func_80800534_gcnewpause(pauseMenu, 2);
		break;

	case 2:
		if (func_80015FA0(pauseMenu->unkC) == 1)
		{
			if (_gcnewoption_entrypoint_37(&pauseMenu->optionState, 1))
			{
				pauseMenu->unk3 = 0;
			}
		}
		if (pauseMenu->unkE != 0)
		{
			if (timer_reachedZero(&pauseMenu->Timer))
			{
				func_80801E08_gcnewpause(pauseMenu, &pauseMenu->optionState);
			}
		}
		func_80800E10_gcnewpause(pauseMenu, pauseMenu->unk3);
		_gcnewoption_entrypoint_0(&pauseMenu->optionState);
		break;

	case 3:
		controller_copyJoystick(pauseMenu->unkC, stick);
		timer_reachedZero(&pauseMenu->Timer);
		if (pauseMenu->SoundEffectTimerPageOpen != 0)
		{
			if (--pauseMenu->SoundEffectTimerPageOpen == 0)
			{
				_gcaudiolist_entrypoint_1(2, 0x4650);
			}
		}
		if ((pauseMenu->CanExitPage == 0) && (pauseMenu->unk3 == 1))
		{
			if (func_80015FA0(pauseMenu->unkC) == 1)
			{
				func_808015F8_gcnewpause(pauseMenu, 1);
			}
			else if (controller_getHeldFrames(pauseMenu->unkC, 1) == 1)
			{
				func_808015F8_gcnewpause(pauseMenu, 0);
			}
			else if (((pauseMenu->CanMoveLeft != 0) && (stick[0] < -0.75f)) && (pauseMenu->Timer == 0.0f))
			{
				func_8080162C_gcnewpause(pauseMenu, -1);
			}
			else if (((pauseMenu->CanMoveRight != 0) && (0.75f < stick[0])) && (pauseMenu->Timer == 0.0f))
			{
				func_8080162C_gcnewpause(pauseMenu, 1);
			}
		}
		unk_0 = func_80801330_gcnewpause(pauseMenu, pauseMenu->SubPage, ((pauseMenu->CanExitPage == 0) && (pauseMenu->unk3 == -1)) ? 1 : pauseMenu->unk3);
		func_80801580_gcnewpause(pauseMenu);
		unk_1 = func_80800F2C_gcnewpause(pauseMenu, pauseMenu->SubPage, pauseMenu->unk3);
		if (((pauseMenu->CanExitPage == 0) && (pauseMenu->unk3 == -1)) && (unk_1 == 0))
		{
			pauseMenu->unk3 = 0;
			pauseMenu->CanMoveLeft = (pauseMenu->CanMoveRight = 0);
			unk_1 = 1;
			_gcaudiolist_entrypoint_1(5, 0x4650);
		}
		if ((unk_1 != 0) || (unk_0 != 0))
		{
			break;
		}
		if (pauseMenu->CanExitPage != 0)
		{
			unk_1 = func_80801718_gcnewpause(pauseMenu->SubPage, pauseMenu->CanExitPage);
			func_808017C8_gcnewpause(pauseMenu, unk_1);
			pauseMenu->CanExitPage = 0;
			pauseMenu->unk3 = 1;
			pauseMenu->Timer = 0.2f;
			_gcaudiolist_entrypoint_1(2, 0x4650);
		}
		else
		{
			if (pauseMenu->unk4 != 0)
			{
				pauseMenu->ExitType = 1;
				break;
			}
			func_80800534_gcnewpause(pauseMenu, 2);
		}

	case 4:
		break;

	case 5:
		func_80801CDC_gcnewpause(pauseMenu);
		if (timer_reachedZero(&pauseMenu->Timer))
		{
			pauseMenu->GameOverFadingIn = 0;
			func_800FCAE0(0x12, 0, 0xC8);
			func_800FCA90(0x12);
			game_setMapTransitionWithStyle(1, 0);
			pauseMenu->ExitType = 2;
			_gcfrontend_entrypoint_13();
		}
		break;

	default:
		if (func_80015FA0(pauseMenu->unkC) == 1)
		{
			pauseMenu->ExitType = 1;
		}
	}

	return pauseMenu->ExitType == 1;
}
//Draw UI
void gcnewpause_entrypoint_3(GraphicsBuffers* arg0, PauseState* pauseMenu)
{
	u8 temp_v0;

	temp_v0 = pauseMenu->PageIndex;
	switch (temp_v0)
	{
	case 2: //Draw Options
		_gcnewoption_entrypoint_1(&pauseMenu->optionState, arg0);
		break;
	case 5: //Draw Gameover
		func_80801DA0_gcnewpause(pauseMenu, arg0);
		break;
	}
	func_80801410_gcnewpause(pauseMenu, arg0);
	func_808012CC_gcnewpause(pauseMenu, arg0);
}

//Change Page
void func_80800534_gcnewpause(PauseState* pauseMenu, u32 targetPage) 
{

	if (targetPage != pauseMenu->PageIndex) //Ensure our current page is not the target page
	{
		switch (pauseMenu->PageIndex)  //This handles destroying stuff from specific pages
		{
		case 2: //Main Option Page
			func_80800E10_gcnewpause(pauseMenu, 0U);
			_gcnewoption_entrypoint_7(&pauseMenu->optionState);
			break;
		case 3: //Any Totals Page
			_gldbstring_free(ASSET_1864_DIALOG_PAUSE_MENU_TOTALS);
			pauseMenu->textPointer = NULL;
			func_8080152C_gcnewpause(pauseMenu);
			break;
		}
		switch (targetPage) {
		case 1: //Setup Page
			func_800FC348(0, 0x7D0, 2);
			func_800FEC60(1);
			func_800FC124(0x24);
			func_80800DE0_gcnewpause(1.1f);
			gcdialog_incrementYPositionModifier();
			baMotor_forceStop();
			if (game_isReplayMinigame() != 0)
			{
				pauseMenu->ActivePauseMenuVariant = 4;
			}
			else if (game_isMultiplayer() != 0)
			{
				if (func_800A946C() == 1)
				{
					pauseMenu->ActivePauseMenuVariant = 5;
				}
				else
				{
					pauseMenu->ActivePauseMenuVariant = 6;
				}
			}
			else
			{
				pauseMenu->ActivePauseMenuVariant = 0;
				if (func_80801EF0_gcnewpause(pauseMenu) != 0)
				{
					pauseMenu->ActivePauseMenuVariant += 1;
				}
				if (func_80801F18_gcnewpause(pauseMenu) != 0)
				{
					pauseMenu->ActivePauseMenuVariant += 2;
				}
			}
			break;
		case 2: //Main Option Page
			func_80800A08_gcnewpause(pauseMenu);
			pauseMenu->unk3 = D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].unk3;
			break;
		case 3: //Totals Page
			pauseMenu->unk3 = 1;
			pauseMenu->CanExitPage = 0;
			pauseMenu->Timer = 0.2f;
			func_80801660_gcnewpause(pauseMenu);
			func_8080136C_gcnewpause(pauseMenu);
			_gcaudiolist_entrypoint_1(4U, 0x4650U);
			pauseMenu->SoundEffectTimerPageOpen = 0xB;
			break;
		case 4: //Close Pause Menu
			func_800FECB8(1);
			switch (pauseMenu->ExitType)
			{
			case 1:
				gcdialog_decrementYPositionModifier();
				func_80800DE0_gcnewpause(0.9f);
				func_800FC348(-1, 0x7D0, 2);
				func_800FC1A8();
				break;
			case 2:
			case 3:
			case 4:
				func_800FC348(-1, 0x7D0, 2);
				func_800FC1A8();
				func_800FE4E4();
				break;
			}
			break;
		case 5: //GameOver
			pauseMenu->Timer = 5.0f; //Set The amount of time in seconds to wait before the grunty fade out
			func_800FCAE0(0x24, 0, 0x7D0);
			func_800FCA90(0x24);
			func_800FC660(0x12);
			func_80801CCC_gcnewpause(pauseMenu);
			break;
		}
		pauseMenu->PageIndex = (u8)targetPage;
	}
}
//Callback Function for interfacing with option menu
void gcnewpause_entrypoint_4(ActorMarker *arg0, NewOptionMenu *arg1, s32 arg2, s32 arg3)
{
	PauseState* pauseMenu;

	pauseMenu = (PauseState*)(((u8*)arg1) - offsetof(PauseState, optionState));
	switch (arg3)
	{
	case 0: //Setup Option Text
		func_80800C54_gcnewpause(pauseMenu, arg1);
		break;

	case 3: //Execute Button Function
		func_80800CE4_gcnewpause(pauseMenu, arg1, arg2);
		break;

	case 4: //Handle any Are You Sure Popups/Start Closing Options Page
		if ((D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options[arg2].AreYouSure == 0) || (pauseMenu->unkE != 0))
		{
			if (_gcnewoption_entrypoint_37(arg1, 0))
			{
				if ((pauseMenu->unkE) == pauseMenu->unk11)
				{
					_gcaudiolist_entrypoint_0(6);
				}

				pauseMenu->unk3 = 0;
				pauseMenu->unkE = 0;
			}
		}
		else //If we have a confirmation warning
			if (_gcnewoption_entrypoint_38(arg1, 0) != 0)
			{
				if (D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options[arg2].Function == 2)
				{
					comusic_playTrack(0xE);
					gameState_save();
				}
				pauseMenu->LastOptionSelected = arg2;
				pauseMenu->unkE = 7;
				func_80801E08_gcnewpause(pauseMenu, &pauseMenu->optionState);
			}
		break;

	case 5: //Press B to Go Back
		if ((pauseMenu->unkE == 0))
		{
			if ((_gcnewoption_entrypoint_37(arg1, 1) != 0)) 
			{
				pauseMenu->unk3 = 0;
			}
		}
		else
		{
			if (_gcnewoption_entrypoint_39(arg1) != 0)
			{
				if (pauseMenu->unkE == pauseMenu->unk11)
				{
					_gcaudiolist_entrypoint_0(7);
				}
				pauseMenu->unkE = 0;
				_gcnewoption_entrypoint_12(arg1, arg2, D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options[arg2].Text);
			}
		}
		break;

	case 2: //Try and Close Pause Menu
		pauseMenu->ExitType = 1;
		break;

	}

}

void func_80800A08_gcnewpause(PauseState* pauseMenu) 
{
	s32 i;
	s32 optionSize;
	s32 menuVariant;
	Option* options;

	bzero(&pauseMenu->optionState, _gcnewoption_entrypoint_2());
	_gcnewoption_entrypoint_5(&pauseMenu->optionState, _gcnewpause_entrypoint_4, 0U, D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].unk1, 0);
	_gcnewoption_entrypoint_10(&pauseMenu->optionState, 2U);
	optionSize = D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].Size;
	options = D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options;
	_gcnewoption_entrypoint_8(&pauseMenu->optionState, optionSize);
	_gcnewoption_entrypoint_9(&pauseMenu->optionState, optionSize);
	_gcnewoption_entrypoint_46(&pauseMenu->optionState, pauseMenu->unkC);

	for (i = 0; i < optionSize; i++) 
	{
		// @fake to swap s0 and s1
		if ((!pauseMenu->ActivePauseMenuVariant) && (!pauseMenu->ActivePauseMenuVariant)) {}
		_gcnewoption_entrypoint_31(&pauseMenu->optionState, i, options[i].Icon);
	}
	_gcnewoption_entrypoint_36(&pauseMenu->optionState);
	menuVariant = pauseMenu->ActivePauseMenuVariant;

	if ((menuVariant != 5) && (menuVariant == 6)) 
	{
		unk80802190 sp5C[6] = {
	{0x6E, 0x23, 0}, {0x6E, 0x91, 0}, {0x23, 0x23, 0}, {0x23, 0x23, 1}, {0x23, 0x91, 0}, {0x23, 0x91, 1}};
		u8 sp50[12] = {0, 0, 2, 1, 4, 3, 0, 5, 4, 0, 0, 5};
		s32 s1;
		s32 a0;

		a0 = _gcstatusDll_entrypoint_11();
		a0 = sp50[pauseMenu->unkC * 3 + a0 - 2];
		i = sp5C[a0].unk0;
		s1 = sp5C[a0].unk2;

		if (sp5C[a0].unk4 != 0) 
		{
			_gcnewoption_entrypoint_49(&pauseMenu->optionState, 1U);
		}

		_gcnewoption_entrypoint_40(&pauseMenu->optionState, i, s1, 0x14U, 0.6f, 0.6f);
		pauseMenu->ConfirmTextStart = 5;
		pauseMenu->unk11 = 5;
		pauseMenu->ConfirmTextEnd = 8;
	}
	else 
	{
		_gcnewoption_entrypoint_40(&pauseMenu->optionState, 0x3C, 0x25, 0x1AU, 0.65f, 0.99f);
		pauseMenu->ConfirmTextStart = 5;
		pauseMenu->unk11 = 6;
		pauseMenu->ConfirmTextEnd = 7;
	}
	_gcnewoption_entrypoint_42(&pauseMenu->optionState, 0.1f);
	_gcnewoption_entrypoint_11(&pauseMenu->optionState);
}

void func_80800C54_gcnewpause(PauseState* arg0, NewOptionMenu* arg1) 
{
	s32 index;
	Option* options;
	s32 size;
	size = D_80802070_gcnewpause[arg0->ActivePauseMenuVariant].Size;
	options = D_80802070_gcnewpause[arg0->ActivePauseMenuVariant].options;
	index = 0;
	for (index; index < size; index++)
	{
		_gcnewoption_entrypoint_12(arg1, index, options[index].Text);
	}
	_gcnewoption_entrypoint_41(arg1, arg0->LastOptionSelected);
}

//Execute Button Function
void func_80800CE4_gcnewpause(PauseState* pauseMenu, NewOptionMenu *arg1, s32 selectedOption)
{
	Option* new_var;
	new_var = D_80802070_gcnewpause[pauseMenu->ActivePauseMenuVariant].options;
	switch (new_var[selectedOption].Function)
	{
	case 0: //Return
		pauseMenu->ExitType = 1;
		break;

	case 1: //Open a Totals Page
		func_808017C8_gcnewpause(pauseMenu, (new_var[selectedOption].SubOption < 0xE) ? (new_var[selectedOption].SubOption) : (func_808011BC_gcnewpause()));
		func_80800534_gcnewpause(pauseMenu, 3U);
		break;

	case 2: //Game Over
		func_80800534_gcnewpause(pauseMenu, 5U);
		break;

	case 3: //Restart Game
		pauseMenu->ExitType = 3;
		_gcfrontend_entrypoint_11();
		break;

	case 4: //Back to File Select
		pauseMenu->ExitType = 4;
		_gcfrontend_entrypoint_12();
		break;

	}

	pauseMenu->LastOptionSelected = (u8)selectedOption;
}

void func_80800DE0_gcnewpause(f32 a0) 
{
	func_800C4B64(a0);
	sfx_playCommandList(NULL, D_808021C0_gcnewpause);
}

//Draw Main Screen Non Option UI
void func_80800E10_gcnewpause(PauseState* pauseMenu, u32 a1)
{
	func_8080105C_gcnewpause(0xC,0x7,a1,0x0);
	//Show Health
	func_8008FBE0(a1);
	//Show Air
	hudtimer_showAirMeter(a1);
	// A replay minigame counts every item as collected, so these read 90 and 900 there.
	if (a1 != 0)
	{
		//Display the Jiggy Value
		func_800D2498(0xD6, collectable_getCollectedTotal(TYPE_1_JIGGY),0);
		//Display Note Value
		func_800D2498(0xD0, collectable_getCollectedTotal(TYPE_6_NOTE),0);
	}
	else
	{
		//Hide Jiggy UI Immediately
		func_800D284C(0xD6);
		//Hide Note UI Immediately
		func_800D284C(0xD0);
	}
}


s32 func_80800EA8_gcnewpause(PauseState* arg0, u32 arg1)
{
	s32 sp24;
	s32 temp_v0;
	sp24 = func_8080105C_gcnewpause(0U, 0xCU, arg1, 1U);
	temp_v0 = inventory_getValue(ITEM_54_MEGA_GLOWBO);
	if ((temp_v0 != 0) && (func_8080190C_gcnewpause(temp_v0, 0x2F, func_800D27A4(func_800D1C5C(ITEM_54_MEGA_GLOWBO)), 5U, arg1) != 0))
	{
		sp24 = 1;
	}
	return sp24;
}

s32 func_80800F2C_gcnewpause(PauseState* arg1, u32 arg2, u32 arg3)
{
	switch (arg2)
	{

	case 0:
		return func_80800EA8_gcnewpause(arg1, arg3);

	case 1:
		return func_80800FA8_gcnewpause(arg3);
	case 2:
		return func_80801AF8_gcnewpause(arg3);
	default:
		return func_808019A4_gcnewpause(func_808016A4_gcnewpause(arg2), arg3);
	}
}

s32 func_80800FA8_gcnewpause(u32 arg0) {
	s32 temp_s2;
	s32 var_s3 = 0;
	u32 temp_v0;
	u32 index;

	var_s3 = 0;
	for (index = 0; index != 9; index++)
	{
		if (1) {}
		temp_v0 = collectable_getNumJinjoCollectedColor(index);
		if (temp_v0 != 0)
		{
			temp_s2 = func_800D27A4(index + 0xE1);
			if (func_80801844_gcnewpause(temp_v0, collectable_getNumJinjoOfColor(index), index + 0x11, temp_s2, 1, arg0) != 0)
			{
				var_s3 = 1;
			}
		}
	}
	return var_s3;
}

//Display the Inventory Counts For Ability Dependent Items
s32 func_8080105C_gcnewpause(s32 a0, s32 a1, u32 a2, u32 a3)
{
	s32 temp_s0;
	s32 temp_v0_2;
	u32 temp_v0_3;
	u32 new_var;
	s32 index;
	u8 temp_s3;
	u32 ret;
	ret = a0 + a1;
	ret = 0;
	
	for (index = a0; index < (a0 + a1); index++)
	{
		if ((D_808020D8_gcnewpause[index].AbilityID != 0x3C) && (ability_getValue(D_808020D8_gcnewpause[index].AbilityID) == 0))
		{
			continue;
		}
		new_var = inventory_getValue(D_808020D8_gcnewpause[index].PropID);
		if (a3 != 0)
		{
			if (new_var == 0)
			{
				continue;
			}
		}
		temp_s3 = D_808020D8_gcnewpause[index].uiPosition;
		temp_v0_2 = func_800D1C5C(D_808020D8_gcnewpause[index].PropID);
		temp_s0 = func_800D27A4(temp_v0_2);
		temp_v0_3 = func_800D28E8(temp_v0_2);
		if (temp_v0_3 == 1)
		{
			if (func_80801844_gcnewpause(new_var, inventory_getMaxCount(D_808020D8_gcnewpause[index].PropID), temp_s3, temp_s0, 1, a2) != 0)
			{
				ret = 1;
				continue;
			}
		}
		else
			if (func_8080190C_gcnewpause(new_var, temp_s3, temp_s0, temp_v0_3, a2) != 0)
			{
				ret = 1;
			}
	}

	
	return ret;
}

//Try and go to the subpage for the current level when opening view totals
u32 func_808011BC_gcnewpause(void)
{
	s32 var_v1;
	s32 temp_v0;
	s32 var_a0;
	u32 var_a1;

	temp_v0 = map_getCurrent();
	if ((temp_v0 == MAP_D0_GGM_CHUFFYS_CAB) || (temp_v0 == MAP_121_GGM_INSIDE_CHUFFY_WAGON))
	{
		var_a1 = _chchuffycont_entrypoint_3();
	}
	else
	{
		var_a1 = D_8012762D;
	}
	var_a0 = 0;
	var_v1 = D_808020A8_gcnewpause[var_a0].unk1;
	while (D_808020A8_gcnewpause[var_a0].unk1 != 0)
	{
		if (var_a1 == D_808020A8_gcnewpause[var_a0].unk1)
		{
			break;
		}
		var_a0++;
	}
	return D_808020A8_gcnewpause[var_a0].SubPage;
}

u8 func_80801248_gcnewpause(s16* a0, u8* a1, u32 a2) {
	u8 temp_t1;
	u8 var_v1;

	var_v1 = 1;
	if (a2 == 1)
	{
		if (*a1 < 0xAU)
		{
			*a0 += D_80802124_gcnewpause[*a1];
			*a1 += 1;
		}
	}
	else if (*a1 > 0)
	{
		temp_t1 = *a1 - 1;
		*a1 = temp_t1;
		*a0 -= D_80802124_gcnewpause[temp_t1 & 0xFF];
	}
	else
	{
		var_v1 = 0;
	}
	return var_v1;
}
//Draw Page Titles
void func_808012CC_gcnewpause(PauseState* pauseMenu, GraphicsBuffers* a1)
{
	if (pauseMenu->DrawPageHeader != 0)
	{
		_fxkern_entrypoint_2();
		graphics_setTextPattern(0xC28);
		_fxkern_entrypoint_1(a1,pauseMenu->pageTitleOffset+0x20, _gldbstring_entrypoint_1(pauseMenu->textPointer, pauseMenu->SubPage));
	}
	return;
}

u8 func_80801330_gcnewpause(PauseState* pauseMenu, u32 a1,u32 a2)
{
	pauseMenu->DrawPageHeader = func_80801248_gcnewpause((&(pauseMenu->pageTitleOffset)), &(pauseMenu->MovePageHeaderTrigger), a2);
	return pauseMenu->DrawPageHeader;
}

void func_8080136C_gcnewpause(PauseState* pauseMenu) 
{
	s16 temp_t7;
	u8 temp_v0;
	u8 temp_v0_2;

	temp_v0 = func_800E8B74(ASSET_B59_SPRITE_B_BUTTON);
	pauseMenu->ShowBButton = temp_v0;
	func_800E8D28(temp_v0, 0.6f);
	func_800E8D5C(pauseMenu->ShowBButton, &D_808021CC_gcnewpause, 3);
	temp_v0_2 = func_800E8B74(ASSET_B57_SPRITE_ANALOG_STICK);
	pauseMenu->JoystickIndicator = temp_v0_2;
	func_800E8D28(temp_v0_2, 0.8f);
	func_800E8D5C(pauseMenu->JoystickIndicator, &D_808021E4_gcnewpause, 3);
	pauseMenu->MoveRightJoystickTrigger = 0;
	pauseMenu->MoveLeftJoystickTrigger = 0;
	temp_t7 = -pauseMenu->HeaderAndButtonOffset;
	pauseMenu->RightJoystickPos = temp_t7;
	pauseMenu->LeftJoystickPos = temp_t7;
	pauseMenu->B_Button_Pos = temp_t7;
	pauseMenu->MoveBButtonTrigger = 0;
}

void func_80801410_gcnewpause(PauseState* pauseMenu, GraphicsBuffers* arg1)
{
	s32 sp30[2];
	ImageStruct* imageData;
	s32 sp28;
	s32 pad;

	if (pauseMenu->ShowBButton != 0)
	{
		sp30[0] = 0x260;
		sp30[1] = (-pauseMenu->B_Button_Pos * 4) + 0x340;
		imageData = asset_load(ASSET_B59_SPRITE_B_BUTTON);

		sp28 = func_800E8C58(pauseMenu->ShowBButton);
		draw_2D_Image(arg1, imageData, sp28, sp30);
	}

	if (pauseMenu->JoystickIndicator != 0)
	{
		imageData = asset_load(ASSET_B57_SPRITE_ANALOG_STICK);
		sp28 = func_800E8C58(pauseMenu->JoystickIndicator);

		sp30[0] = 0x78;
		sp30[1] = (-pauseMenu->LeftJoystickPos * 4) + 0x340;
		func_800E2568(imageData->unk8 * -4, imageData->unkA * 4);
		draw_2D_Image(arg1, imageData, sp28, sp30);

		sp30[0] = 0x448;
		sp30[1] = (-pauseMenu->RightJoystickPos * 4) + 0x340;
		draw_2D_Image(arg1, imageData, sp28, sp30);
	}
}

void func_8080152C_gcnewpause(PauseState* pauseMenu)
{
	if (pauseMenu->ShowBButton != 0)
	{
		func_800E8C08(pauseMenu->ShowBButton);
		pauseMenu->ShowBButton = 0;
	}
	if (pauseMenu->JoystickIndicator != 0)
	{
		func_800E8C08(pauseMenu->JoystickIndicator);
		pauseMenu->JoystickIndicator = 0;

	}
}

void func_80801580_gcnewpause(PauseState* pauseMenu)
{
	s32 a2; 
	if (pauseMenu->unk3 != 0 || pauseMenu->CanExitPage != 0)
    {
        a2 = 1;
    }
    else
    {
        a2 = 0;
    }
	func_80801248_gcnewpause(&(pauseMenu->B_Button_Pos), &(pauseMenu->MoveBButtonTrigger), a2);
	func_80801248_gcnewpause(&(pauseMenu->LeftJoystickPos), &(pauseMenu->MoveLeftJoystickTrigger), pauseMenu->CanMoveLeft);
	func_80801248_gcnewpause(&(pauseMenu->RightJoystickPos), &(pauseMenu->MoveRightJoystickTrigger), pauseMenu->CanMoveRight);
}

void func_808015F8_gcnewpause(PauseState* pauseMenu, u32 a1)
{
	pauseMenu->unk4 = a1;
	pauseMenu->unk3 = -1;
	pauseMenu->SoundEffectTimerPageOpen = 0x0;
	_gcaudiolist_entrypoint_1(0x3, 0x4650);
}

void func_8080162C_gcnewpause(PauseState* pauseMenu,u32 a1)
{
	pauseMenu->CanExitPage = a1;
	pauseMenu->unk3 = -1;
	pauseMenu->SoundEffectTimerPageOpen = 0x0;
	_gcaudiolist_entrypoint_1(0x3, 0x4650);
}

//Setup the File for the Page titles
void func_80801660_gcnewpause(PauseState* pauseMenu)
{
	pauseMenu->textPointer=_gldbstring_entrypoint_0(pauseMenu->textPointer, ASSET_1864_DIALOG_PAUSE_MENU_TOTALS);
	pauseMenu->pageTitleOffset = -pauseMenu->HeaderAndButtonOffset;
	pauseMenu->MovePageHeaderTrigger = 0;
}

//Get the level for the subpage
s32 func_808016A4_gcnewpause(s32 a0)
{
	u32 index;
	for (index=0;D_808020A8_gcnewpause[index].unk1 != 0; index++)
	{
		if (D_808020A8_gcnewpause[index].SubPage == a0)
		{
			break;
		}
	}
	return D_808020A8_gcnewpause[index].unk1;
}
//Can See Totals Page For a Given Level
s32 func_808016F0_gcnewpause(s32 a0)
{
	return _gclevel_entrypoint_3(func_808016A4_gcnewpause(a0));
}
//Return the subpage you can go to when trying to go to a page from a direction
s32 func_80801718_gcnewpause(s32 subPage, s32 movementDirection) {
	s32 temp_v0;
	s32 var_s0;

	temp_v0 = subPage + movementDirection;
	var_s0 = temp_v0;

	if (movementDirection < 0) //Moving Left
	{

		for (var_s0; var_s0 >= 3; var_s0--)
		{
			if (func_808016F0_gcnewpause(var_s0) != 0)
			{
				break;
			}
		}
		if (var_s0 < 2) //Check if the next page would be 0x2 and return the current page which indicates you cannot go in that direction
		{
			var_s0 = subPage;
		}
	}
	else if (movementDirection > 0) //Moving Right
	{
		for (var_s0; var_s0 < 0xE; var_s0++)
		{
			if (func_808016F0_gcnewpause(var_s0) != 0) //If we can access the next level page, break
			{
				break;
			}

		}
		if (var_s0 == 0xE) //Check if the next page would be 0xE and return the current page which indicates you cannot go in that direction
		{
			var_s0 = subPage;
		}
	}
	return var_s0;
}

//Set Subpage
void func_808017C8_gcnewpause(PauseState* pauseMenu, u32 subPageTarget)
{
	u32 temp;
	temp = subPageTarget;
	pauseMenu->SubPage = subPageTarget & 0xff;
	if ((pauseMenu->SubPage == 0) || (pauseMenu->SubPage == 1)) //If we're on the Objects and Items Page/Jinjo Page disable the left/right movement
	{
		pauseMenu->CanMoveRight = 0;
		pauseMenu->CanMoveLeft = 0;
	}
	else //Check if we can move in either direction and enable the left/right movement if we can
	{
		pauseMenu->CanMoveLeft = (func_80801718_gcnewpause(pauseMenu->SubPage, -1) != pauseMenu->SubPage);
		pauseMenu->CanMoveRight = (func_80801718_gcnewpause(pauseMenu->SubPage, 1) != pauseMenu->SubPage);
	}
}

//Draw Item Counts for Level Pages
s32 func_80801844_gcnewpause(u32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 arg5) 
{
	if (arg5 == 1) {
		if (arg1 != 0) {
			func_800FA9B4(arg2, arg1);
			func_800FA708(arg0, arg2, arg3, arg4);
			return 1;
		}
		func_800FAAB4(arg2, arg3);
		return 1;
	}
	if (arg5 == -1U) {
		func_800FAAB4(arg2, arg3);
		return func_800FA934(arg2, arg3) == 0;
	}
	func_800FA818(arg2, arg3);
	return func_800FA8E8(arg2, arg3) == 1;
}

//Draw Game Totals Inventory Items UI and the timer on non level pages
s32 func_8080190C_gcnewpause(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4) 
{
	if (arg4 == 1) {
		func_800FA708(arg0, arg1, arg2, arg3);
		return 1;
	}
	if (arg4 == -1) {
		func_800FAAB4(arg1, arg2);
		return func_800FA934(arg1, arg2) == 0;
	}
	func_800FA818(arg1, arg2);
	return func_800FA8E8(arg1, arg2) == 1;
}

s32 func_808019A4_gcnewpause(u32 arg0, u32 arg1)
{
	u32 temp_s1;
	u32 temp_v0;
	u32 var_s5;
	u32 temp_a1;
	u32 index = 0;

	var_s5 = 0;
	while (D_80802130_gcnewpause[index].itemType != -1)
	{
		temp_s1 = collectable_getCollectedInLevel(D_80802130_gcnewpause[index].itemType, arg0);
		temp_a1 = collectable_getTotalInLevel(D_80802130_gcnewpause[index].itemType, arg0);
		if (((arg1 != 1) || (temp_s1 != 0)) && (func_80801844_gcnewpause(temp_s1, temp_a1, D_80802130_gcnewpause[index].uiPosition, D_80802130_gcnewpause[index].itemIcon, 6, arg1) != 0))
		{
			var_s5 = 1;
		}
		index++;
	}
	if (func_8080190C_gcnewpause(itemscore_timeScores_get(arg0), 0x22, 0x1B, 4, arg1) != 0)
	{
		var_s5 = 1;
	}
	temp_v0 = func_80801C3C_gcnewpause(arg0);
	temp_s1 = temp_v0;
	if (((arg1 != 1) || (temp_s1 != 0)) && (func_80801844_gcnewpause(temp_s1, func_80801BF0_gcnewpause(arg0), 0x21, 0x1E, 6, arg1) != 0))
	{
		var_s5 = 1;
	}
	return var_s5;
}

//Show Game Total Values
s32 func_80801AF8_gcnewpause(u32 arg0) 
{
	s16 var_a0;
	s32 temp_v0_2;
	s32 var_s3;
	u32 temp_v0;
	u32 index = 0;

	var_s3 = 0;
	var_a0 = D_80802130_gcnewpause[index].itemType;
	while (D_80802130_gcnewpause[index].itemType != -1)
	{
		temp_v0 = collectable_getCollectedTotal(D_80802130_gcnewpause[index].itemType);

		if (temp_v0 != 0 && (func_8080190C_gcnewpause(temp_v0, D_80802130_gcnewpause[index].uiPosition, D_80802130_gcnewpause[index].itemIcon, 5U, arg0) != 0))
		{
			var_s3 = 1;
		}
		var_a0 = D_80802130_gcnewpause[index].itemType;
		index++;
	}
	if (func_8080190C_gcnewpause(itemscore_timeScores_getTotal(), 0x22, 0x1B, 4U, arg0) != 0)
	{
		var_s3 = 1;
	}
	temp_v0_2 = func_80801C3C_gcnewpause(0);
	if ((temp_v0_2 != 0) && (func_8080190C_gcnewpause(temp_v0_2, 0x21, 0x1E, 5U, arg0) != 0))
	{
		var_s3 = 1;
	}
	return var_s3;
}

//Get The Max Amount of Moves for a page
u32 func_80801BF0_gcnewpause(u32 a0)
{
	u32 MoveCount = 0;
	u32 index = 0;
	while (D_8080215C_gcnewpause[index].SubPageToShow != -1)
	{
		if (a0 == 0x0 || D_8080215C_gcnewpause[index].SubPageToShow == a0)
		{
			MoveCount++;
		}
		index++;
	}
	return MoveCount;
}

//Get The Collected Moves for the Jamjars Fraction in the totals page
s32 func_80801C3C_gcnewpause(s32 a0)
{
	s32 MoveCount = 0;
	u32 index = 0;
	while (D_8080215C_gcnewpause[index].SubPageToShow != -1)
	{
		if (a0 == 0x0||D_8080215C_gcnewpause[index].SubPageToShow == a0)
		{
			if (ability_getValue(D_8080215C_gcnewpause[index].AbilityId))
			{
				MoveCount++;
			}
		}
		index++;
	}
	return MoveCount;
}

//Set Gameover initial state
void func_80801CCC_gcnewpause(PauseState* pauseMenu)
{
	pauseMenu->GameOverTransparency = 0;
	pauseMenu->GameOverFadingIn = 0x1;
}

//Handle the Fade in/out speed of the gameover text
void func_80801CDC_gcnewpause(PauseState* pauseMenu)
{
	f32 speed = time_getDelta();
	s16 temp_v0;
	if (pauseMenu->GameOverFadingIn != 0) {
		temp_v0 = pauseMenu->GameOverTransparency;
		if (temp_v0 < 0xFF) {
			pauseMenu->GameOverTransparency = temp_v0 + (speed * 200.0f);
		}
		temp_v0 = pauseMenu->GameOverTransparency;
		if (temp_v0 >= 0x100) {
			pauseMenu->GameOverTransparency = 0xFF;
		}
	}
	else {
		temp_v0 = pauseMenu->GameOverTransparency;
		if (temp_v0 > 0) {
			pauseMenu->GameOverTransparency = temp_v0 - (speed * 200.0f);
		}
		temp_v0 = pauseMenu->GameOverTransparency;
		if (temp_v0 < 0) {
			pauseMenu->GameOverTransparency = 0;
		}
	}
}

//Draw Gameover Text
void func_80801DA0_gcnewpause(PauseState* pauseMenu,GraphicsBuffers *a1)
{
	f32 coord[2];
	coord[0] = 152.0f;
	coord[1] = 171.0f;

	modelRender_setAlpha(pauseMenu->GameOverTransparency);
	modelRender_drawOnScreen(a1, coord, 0.0f, 0.25f, 0, 1, asset_load(ASSET_640_MODEL_GAME_OVER_SIGN));
}

//Handle Switching between are you sure and the button prompts
void func_80801E08_gcnewpause(PauseState* pauseMenu, NewOptionMenu* a1)
{
	pauseMenu->unkE = pauseMenu->unkE + 1;

	if (pauseMenu->unkE >= pauseMenu->ConfirmTextEnd)
	{
		pauseMenu->unkE = pauseMenu->ConfirmTextStart;
	}

	_gcnewoption_entrypoint_12(a1, pauseMenu->LastOptionSelected, pauseMenu->unkE);
	pauseMenu->Timer = 1.5f;
}

//Is there any inventory items between a0 and a1
s32 func_80801E80_gcnewpause(s32 a0, s32 a1)
{
	s32 s0 = 0;
	for (s0 = a0; s0 < a0 + a1;s0++)
	{
		if (inventory_getValue(D_808020D8_gcnewpause[s0].PropID) != 0)
		{
			return 0x1;
		}

	}
	return 0x0;
}

s32 func_80801EF0_gcnewpause(PauseState *a0)
{
	return func_80801E80_gcnewpause(0,0xC);
}

//Check if any Jinjo is collected
u32 func_80801F18_gcnewpause(PauseState *a0)
{
	u32 s0;
	for (s0 = 0; s0 < 9; s0++)
	{
		if (collectable_getNumJinjoCollectedColor(s0) != 0)
		{
			return 0x1;
		}
	}
	return 0x0;
}

s16 D_808021C0_gcnewpause[6] = {19, SFX_466_PAUSE_MENU_ENTER, 29, 24, 0, 0};
f32 D_808021CC_gcnewpause[6] = {0.0f, 0.0f, 0.5f, 1.0f, 1.0f, 0.0f};
f32 D_808021E4_gcnewpause[6] = {0.0f, 0.0f, 0.4f, 1.0f, 1.0f, 0.0f};
