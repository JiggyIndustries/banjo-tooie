#include "core2/collectable.h"

typedef struct {
    /* 0x0 */ u8 level;
    /* 0x1 */ u8 color;
    /* 0x2 */ u8 spawnFlag; // from 1; 0 when it is always there
} JinjoData;

typedef struct {
    /* 0x0 */ u8 level;
    /* 0x1 */ u8 spawnFlag; // from 1; for notes, whether it is a treble clef
} CollectableData;

// By number, from 1.
extern JinjoData sJinjoData[45];
extern CollectableData sJiggyData[90]; // jiggies
extern CollectableData sEmptyHoneycombData[25]; // empty honeycombs
extern CollectableData sGlowboData[17]; // glowbos
extern CollectableData sCheatoPageData[25]; // cheato pages
extern CollectableData sNoteData[154]; // notes
extern u8 sDoubloonSpawnSlots[30]; // doubloons' spawn flags
extern u8 sTicketSpawnSlots[4]; // tickets' spawn flags
extern u32 sSpawnedFlagBases[9];
extern s32 sCollectedFlagBases[9];
extern s32 sLevelJiggyStart;

typedef struct {
    s16 itemFlag;
    s16 itemType;
} unkD_8011AE64;

extern unkD_8011AE64 D_8011AE64[4];

typedef struct {
    /* 0x00 */ s16 itemFlag; //ItemFlag
    /* 0x02 */ s16 itemType; //ItemType
    /* 0x04 */ f32 unk4[2];
    /* 0x0C */ u8 color[3];
    /* 0x0F */ u8 unkF;
} glowingItems;
extern glowingItems sGlowingItems[9];


typedef struct
{
    f32 coords[3];
    Unk80132ED0* unkC;
    s16 spawnMap;
    s16 unk12;
} UnkD_8012B180;
UnkD_8012B180 D_8012B180[10];

void func_800CF870(s32 arg0)
{
    sLevelJiggyStart = arg0;
}

s32 func_800CF87C(void)
{
    return sLevelJiggyStart;
}

//Is this Mr Patch or SSLUMBER Jiggy
s32 collectable_isMrPatchOrSSLUMBERJiggy(s32 arg0, CollectableId arg1)
{
    s32 index;
    for (index = 0; index < 2; index++)
    {
        if ((arg0 == D_8011AE64[index].itemFlag) && (arg1 == D_8011AE64[index].itemType))
        {
            return 1;
        }
    }
    return 0;
}

//Is this King Coal or Mingy Jongo Reward
s32 collectable_isKingCoalOrMingyJongoReward(s32 arg0, CollectableId arg1)
{
    s32 index;
    for (index = 2; index < 4; index++)
    {
        if ((arg0 == D_8011AE64[index].itemFlag) && (arg1 == D_8011AE64[index].itemType))
        {
            return 1;
        }
    }
    return 0;
}

//Is this a glowing Jiggy retrieve the index if so
s32 collectable_getSpecialColorIdx(s32 arg0, CollectableId arg1)
{
    s32 i = 0;
    for (i = 0; i < 9; i++)
    {
        if ((arg0 == sGlowingItems[i].itemFlag) && (arg1 == sGlowingItems[i].itemType))
        {
            return i;
        }
    }
    return -1;
}

void func_800CF9E4(s32 arg0, s32 arg1, s32 arg2)
{
    s32 idx;
    s32 color[3];
    s32 i;

    idx = collectable_getSpecialColorIdx(arg0, arg1);
    for (i = 0; i < 3; i++)
    {
        color[i] = sGlowingItems[idx].color[i];
    }
    func_800C8D4C(arg2, sGlowingItems[idx].unk4);
    light_setColors(arg2, color);
    func_800C8F64(arg2, sGlowingItems[idx].unkF);
}

s32 collectable_getSpecialColorIdx_DUPE(s32 arg0, CollectableId arg1)
{
    return collectable_getSpecialColorIdx(arg0,arg1);
}

//Set jinjo pattern
s32 collectable_setJinjoPattern(void)
{
	s32 var_v0[0x9];
	s32 var_a0;

	s32* var_v1;


	s32 var_s0;

	s32 var_v0_2;


	s32 index;
	if (flag_getAndSetValue(FLAG2_6A0_JINJO_PATTERN_ALREADY_APPLIED_TO_GAME, 1) != 0)
	{
		return 0;
	}
	if (flag_getValue(FLAG_379_JINJO_PATTERN_SET) == 0)
	{
		//Get Random int between 0 and 0x21
		var_s0 = rand_iBounded(0, 0x21);
		flag_setMultipleValue(FLAG_37A_JINJO_PATTERN, var_s0, 5);
		flag_setValueTrue(FLAG_379_JINJO_PATTERN_SET);
	}
	else
	{
		var_s0 = flag_getMultipleValue(FLAG_37A_JINJO_PATTERN, 5);
	}
	rand_saveCurrentSeed();
	rand_setSeed(var_s0);
	//Zero out 0x24 from sp
	for (index = 0; index < 0x9; index++)
	{
		var_v0[index] = 0;
	}
	for (index = 0; index < 0x2D; index++)
	{
		//Get Random int between 0 and 9
		var_v0_2 = rand_iBounded(0, 9);
		var_v1 = &(&var_v0[0])[var_v0_2];
		var_a0 = *var_v1;
		while (var_v0_2 < var_a0)
		{
			var_v0_2 = rand_iBounded(0, 9);
			var_v1 = &(&var_v0[0])[var_v0_2];
			var_a0 = *var_v1;
		}
		*var_v1 = var_a0 + 1;
		sJinjoData[index].color = var_v0_2;
	}
	rand_restoreCurrentSeed();
	return 1;
}

// func_800CFBC8
void collectable_setupActor(Actor* arg0, s32 itemFlag, CollectableId itemType, s32 arg3)
{
	event_sendToActor(arg0, EVENT_13_SET_ITEM_FLAG, itemFlag);
	if (collectable_isMrPatchOrSSLUMBERJiggy(itemFlag, itemType) != 0)
	{
		_subaddieDll_entrypoint_4(arg0, 1);
	}
	if (collectable_isKingCoalOrMingyJongoReward(itemFlag, itemType) != 0)
	{
		event_sendToActor(arg0, EVENT_12_STICK_TO_FLOOR, 1);
	}
	if (collectable_getSpecialColorIdx(itemFlag, itemType) != -1)
	{
		event_sendToActor(arg0, EVENT_55_COLLECTABLE_LIGHT, 1);
	}
}

//Return the relative jiggy index within the level
s32 collectable_getJiggyLevelIdx(s32 jiggyIndex)
{
    jiggyIndex = jiggyIndex - sLevelJiggyStart;
    if ((jiggyIndex >= 0) && (jiggyIndex < 0xA))
    {
        return jiggyIndex;
    }
    return -1;
}

//Get the total number of an item type in a level
s32 collectable_getTotalInLevel(CollectableId itemType, s32 Level)
{
    s32 var_a0;
    s32 var_s1;
    s32 foundInLevel;

    foundInLevel = 0;
    switch (itemType)
    {
    case TYPE_0_JINJO:
        var_s1 = collectable_getStartIdx(itemType);
        while (collectable_getTotalCount(itemType) >= var_s1)
        {
            if (Level == sJinjoData[var_s1 - 1].level)
            {
                foundInLevel += 1;
            }
            var_s1 += 1;
        }
        return foundInLevel;
    case TYPE_1_JIGGY:
        var_s1 = collectable_getStartIdx(itemType);
        while (collectable_getTotalCount(itemType) >= var_s1)
        {
            if (Level == sJiggyData[var_s1 - 1].level)
            {
                foundInLevel += 1;
            }
            var_s1 += 1;
        }
        return foundInLevel;
    case TYPE_2_EMPTY_HONEYCOMB:
        var_s1 = collectable_getStartIdx(itemType);
        while (collectable_getTotalCount(itemType) >= var_s1)
        {
            if (Level == sEmptyHoneycombData[var_s1 - 1].level)
            {
                foundInLevel += 1;
            }
            var_s1 += 1;
        }
        return foundInLevel;
    case TYPE_3_GLOWBO:
        var_s1 = collectable_getStartIdx(itemType);
        while (collectable_getTotalCount(itemType) >= var_s1)
        {
            if (Level == sGlowboData[var_s1 - 1].level)
            {
                foundInLevel += 1;
            }
            var_s1 += 1;
        }
        return foundInLevel;
    case TYPE_4_CHEATO:
        var_s1 = collectable_getStartIdx(itemType);
        while (collectable_getTotalCount(itemType) >= var_s1)
        {
            if (Level == sCheatoPageData[var_s1 - 1].level)
            {
                foundInLevel += 1;
            }
            var_s1 += 1;
        }
        return foundInLevel;
    case TYPE_5_JADE_TOTEM:
        return (collectable_getTotalCount(itemType) - collectable_getStartIdx(itemType)) + 1;
    case TYPE_6_NOTE:
        var_s1 = collectable_getStartIdx(itemType);
        while (collectable_getTotalCount(itemType) >= var_s1)
        {
            if (Level == sNoteData[var_s1 - 1].level)
            {
                if (sNoteData[var_s1 - 1].spawnFlag != 0)
                {
                    var_a0 = MARKER_1DA_TREBLE_CLEF;
                }
                else
                {
                    var_a0 = MARKER_1D9_NOTE;
                }
                foundInLevel += _chnests_entrypoint_13(var_a0);
            }
            var_s1 += 1;
        }
        return foundInLevel;
    case TYPE_7_DOUBLOON:
        return (collectable_getTotalCount(itemType) - collectable_getStartIdx(itemType)) + 1;
    case TYPE_8_BIG_TOP_TICKET:
        return (collectable_getTotalCount(itemType) - collectable_getStartIdx(itemType)) + 1;
    default:
        return -1;
    }
}

// func_800CFFBC
s32 collectable_isValidIndex(s32 arg0, CollectableId arg1)
{
    if ((arg0 >= collectable_getStartIdx(arg1)) && (collectable_getTotalCount(arg1) >= arg0))
    {
        return TRUE;
    }
    return FALSE;
}

s32 collectable_getCollectedInLevel(CollectableId arg0, s32 arg1)
{
    s32 var_a0;
    s32 idx;
    s32 foundCollected;

    foundCollected = 0;
    switch (arg0)
    {
        case TYPE_0_JINJO:
            idx = collectable_getStartIdx(arg0);
            while (collectable_getTotalCount(arg0) >= idx)
            {
                if ((collectable_isCollected(idx, arg0) != 0) && (arg1 == sJinjoData[idx - 1].level))
                {
                    foundCollected++;
                }
                idx++;
            }

            return foundCollected;
        case TYPE_1_JIGGY:
            idx = collectable_getStartIdx(arg0);

            while (collectable_getTotalCount(arg0) >= idx)
            {
                if ((collectable_isCollected(idx, arg0) != 0) && (arg1 == sJiggyData[idx - 1].level))
                {
                    foundCollected++;
                }
                idx++;
            }

            return foundCollected;
        case TYPE_2_EMPTY_HONEYCOMB:
            idx = collectable_getStartIdx(arg0);
            while (collectable_getTotalCount(arg0) >= idx)
            {
                if ((collectable_isCollected(idx, arg0) != 0) && (arg1 == sEmptyHoneycombData[idx - 1].level))
                {
                    foundCollected++;
                }
                idx++;
            }

            return foundCollected;
        case TYPE_3_GLOWBO:
            idx = collectable_getStartIdx(arg0);
            while (collectable_getTotalCount(arg0) >= idx)
            {
                if ((collectable_isCollected(idx, arg0) != 0) && (arg1 == sGlowboData[idx - 1].level))
                {
                    foundCollected++;
                }
                idx++;
            }
            return foundCollected;
        case TYPE_4_CHEATO:
            idx = collectable_getStartIdx(arg0);
            while (collectable_getTotalCount(arg0) >= idx)
            {
                if ((collectable_isCollected(idx, arg0) != 0) && (arg1 == sCheatoPageData[idx - 1].level))
                {
                    foundCollected++;
                }
                idx++;
            }
            return foundCollected;
        case TYPE_6_NOTE:
            idx = collectable_getStartIdx(arg0);
            while (collectable_getTotalCount(arg0) >= idx)
            {
                if (collectable_isCollected(idx, arg0) != 0)
                {
                    if (arg1 == sNoteData[idx - 1].level)
                    {
                        if (sNoteData[idx - 1].spawnFlag != 0)
                        {
                            var_a0 = MARKER_1DA_TREBLE_CLEF;
                        }
                        else {
                            var_a0 = MARKER_1D9_NOTE;
                        }
                        foundCollected += _chnests_entrypoint_13(var_a0);
                    }
                }
                idx++;
            }
            return foundCollected;
        default:
            idx = collectable_getStartIdx(arg0);
            while (collectable_getTotalCount(arg0) >= idx)
            {
                if (collectable_isCollected(idx, arg0) != 0)
                {
                    foundCollected++;
                }
                idx++;
            }
            return foundCollected;
    }
}

// func_800D035C
s32 collectable_getCollectedTotal(CollectableId arg0)
{
    s32 var_a0;
    s32 idx;
    s32 foundCollected;

    foundCollected = 0;
    if (arg0 == TYPE_6_NOTE)
    {
        idx = collectable_getStartIdx(arg0);
        while (collectable_getTotalCount(arg0) >= idx)
        {
            if (collectable_isCollected(idx, arg0) != 0)
            {
                if (sNoteData[idx - 1].spawnFlag != 0)
                {
                    var_a0 = MARKER_1DA_TREBLE_CLEF;
                }
                else
                {
                    var_a0 = MARKER_1D9_NOTE;
                }
                foundCollected += _chnests_entrypoint_13(var_a0);
            }
            idx++;
        }
    }
    else
    {
        idx = collectable_getStartIdx(arg0);
        while (collectable_getTotalCount(arg0) >= idx)
        {
            if (collectable_isCollected(idx, arg0) != 0)
            {
                foundCollected++;
            }
            idx++;
        }
    }
    return foundCollected;
}

// func_800D046C
s32 collectable_isCollectedInSaveData(u8* arg0, s32 arg1, CollectableId arg2)
{
    return flag_getValueFromSaveData(arg0, collectable_getCollectedFlag(arg1, arg2));
}

// func_800D04A0
s32 collectable_getCollectedCountInSaveData(u8* arg0, CollectableId arg1)
{
    s32 idx;
    s32 count;

    count = 0;
    idx = collectable_getStartIdx(arg1);
    while (collectable_getTotalCount(arg1) >= idx)
    {
        if (collectable_isCollectedInSaveData(arg0, idx, arg1) == 1)
        {
            count++;
        }
        idx++;
    }
    return count;
}

void func_800D053C(u32 arg0, u32 arg1)
{
    s32 temp_v0;

    if (arg1 == TYPE_1_JIGGY)
    {
        temp_v0 = collectable_getJiggyLevelIdx(arg0);
        if (temp_v0 != -1)
        {
            D_8012B180[temp_v0].spawnMap = map_getCurrent();
        }
    }
}

// func_800D0594
void collectable_setMapForJiggy(s32 arg0, CollectableId arg1, s16 arg2)
{
    s32 temp_v0;

    if (arg1 == TYPE_1_JIGGY)
    {
        temp_v0 = collectable_getJiggyLevelIdx(arg0);
        if (temp_v0 != -1)
        {
            D_8012B180[temp_v0].spawnMap = arg2;
        }
    }
}

// func_800D05E4
void collectable_setMarkerForJiggy(s32 arg0, CollectableId arg1, Unk80132ED0* arg2)
{
    s32 temp_v0;

    if (arg1 == TYPE_1_JIGGY)
    {
        temp_v0 = collectable_getJiggyLevelIdx(arg0);
        if (temp_v0 != -1)
        {
            D_8012B180[temp_v0].unkC = arg2;
        }
    }
}


// func_800D0634
Unk80132ED0 *collectable_getMarkerForJiggy(s32 arg0, CollectableId arg1)
{
    s32 temp_v0;

    if (arg1 == 1)
    {
        temp_v0 = collectable_getJiggyLevelIdx(arg0);
        if (temp_v0 != -1)
        {
            return  D_8012B180[temp_v0].unkC;
        }
    }
    return 0;
}

s16 func_800D0684(s32 arg0, CollectableId arg1)
{
    s32 temp_v0;

    if (arg1 == TYPE_1_JIGGY)
    {
        temp_v0 = collectable_getJiggyLevelIdx(arg0);
        if (temp_v0 != -1)
        {
            return D_8012B180[temp_v0].spawnMap;
        }
    }
    return 0;
}


s32 func_800D06D4(s32 itemIndex, CollectableId itemType)
{
    switch (itemType)
    {
    case TYPE_1_JIGGY:
        return sJiggyData[itemIndex - 1].level;
    case TYPE_0_JINJO:
        return sJinjoData[itemIndex - 1].level;
    case TYPE_4_CHEATO:
        return sCheatoPageData[itemIndex - 1].level;
    case TYPE_3_GLOWBO:
        return sGlowboData[itemIndex - 1].level;
    case TYPE_2_EMPTY_HONEYCOMB:
        return sEmptyHoneycombData[itemIndex - 1].level;
    case TYPE_5_JADE_TOTEM:
        return 0x10;
    case TYPE_6_NOTE:
        return -1;
    default:
        return -1;
    }
}

void func_800D0778(s32 arg0, s32 arg1, f32* arg2)
{
    s32 temp_v0;

    if (arg1 == TYPE_1_JIGGY)
    {
        temp_v0 = collectable_getJiggyLevelIdx(arg0);
        if (temp_v0 != -1)
        {
            ml_vec3f_copy(D_8012B180[temp_v0].coords, arg2);
        }
    }
}

void collectable_getJiggyCoords(s32 itemIndex, CollectableId arg1, f32* arg2)
{
    s32 temp_v0;

    if (arg1 == TYPE_1_JIGGY)
    {
        temp_v0 = collectable_getJiggyLevelIdx(itemIndex);
        if (temp_v0 != -1)
        {
            ml_vec3f_copy(arg2, D_8012B180[temp_v0].coords);
        }
    }
}

s32 collectable_getStartIdx(CollectableId itemType)
{
    switch (itemType)
    {
        case TYPE_0_JINJO:
            return 1;
        case TYPE_1_JIGGY:
            return 1;
        case TYPE_2_EMPTY_HONEYCOMB:
            return 1;
        case TYPE_3_GLOWBO:
            return 1;
        case TYPE_4_CHEATO:
            return 1;
        case TYPE_5_JADE_TOTEM:
            return 1;
        case TYPE_6_NOTE:
            return 1;
        case TYPE_7_DOUBLOON:
            return 1;
        case TYPE_8_BIG_TOP_TICKET:
            return 1;
        default:
            return -1;
    }
}

s32 collectable_getTotalCount(CollectableId itemType)
{
    switch (itemType)
    {
        case TYPE_0_JINJO:
            return 45;
        case TYPE_1_JIGGY:
            return 90;
        case TYPE_2_EMPTY_HONEYCOMB:
            return 25;
        case TYPE_3_GLOWBO:
            return 17;
        case TYPE_4_CHEATO:
            return 25;
        case TYPE_5_JADE_TOTEM:
            return 25;
        case TYPE_6_NOTE:
            return 153;
        case TYPE_7_DOUBLOON:
            return 30;
        case TYPE_8_BIG_TOP_TICKET:
            return 4;
        default:
            return -1;
    }
}

s32 collectable_getSpawnFlag(s32 arg0, CollectableId itemType)
{
    switch (itemType)
    {
    case TYPE_0_JINJO:
        if (sJinjoData[arg0 - 1].spawnFlag != 0)
        {
            return (sSpawnedFlagBases[itemType] + sJinjoData[arg0 - 1].spawnFlag) - 1;
        }
    default:
        break;
    case TYPE_1_JIGGY:
        if (sJiggyData[arg0 - 1].spawnFlag != 0)
        {
            return (sSpawnedFlagBases[itemType] + sJiggyData[arg0 - 1].spawnFlag) - 1;
        }
        break;
    case TYPE_4_CHEATO:
        if (sCheatoPageData[arg0 - 1].spawnFlag != 0)
        {
            return (sSpawnedFlagBases[itemType] + sCheatoPageData[arg0 - 1].spawnFlag) - 1;
        }
        break;
    case TYPE_2_EMPTY_HONEYCOMB:
        if (sEmptyHoneycombData[arg0 - 1].spawnFlag != 0)
        {
            return (sSpawnedFlagBases[itemType] + sEmptyHoneycombData[arg0 - 1].spawnFlag) - 1;
        }
        break;
    case TYPE_3_GLOWBO:
        if (sGlowboData[arg0 - 1].spawnFlag != 0)
        {
            return (sSpawnedFlagBases[itemType] + sGlowboData[arg0 - 1].spawnFlag) - 1;
        }
        break;
    case TYPE_7_DOUBLOON:
        if (sDoubloonSpawnSlots[arg0 - 1] != 0)
        {
            return (sSpawnedFlagBases[itemType] + sDoubloonSpawnSlots[arg0 - 1]) - 1;
        }
        break;
    case TYPE_8_BIG_TOP_TICKET:
        if (sTicketSpawnSlots[arg0 - 1] != 0)
        {
            return sSpawnedFlagBases[itemType] + sTicketSpawnSlots[arg0 - 1] - 1;
        }
        break;
    }
    return 0;
}
s32 collectable_getCollectedFlag(s32 arg0, CollectableId itemType)
{
    return sCollectedFlagBases[itemType] + arg0 - 1;
}

s32 collectable_isSpawned(s32 arg0, CollectableId itemType)
{
    s32 flag;

    flag = collectable_getSpawnFlag(arg0, itemType);
    if (flag == 0)
    {
        return TRUE;
    }
    return (flag_getValue(flag) || _glcutDll_entrypoint_20() || game_isReplayMinigame()) ? TRUE : FALSE;
}

void collectable_setSpawnedTrue(s32 arg0, CollectableId itemType)
{
    enum flag_e temp_v0;

    temp_v0 = collectable_getSpawnFlag(arg0, itemType);
    if (temp_v0 != 0)
    {
        flag_setValueTrue(temp_v0);
    }
}

void collectable_setSpawnedFalse(s32 arg0, CollectableId itemType)
{
    enum flag_e temp_v0;

    temp_v0 = collectable_getSpawnFlag(arg0, itemType);
    if (temp_v0 != 0)
    {
        flag_setValueFalse(temp_v0);
    }
}

s32 collectable_isCollected(s32 arg0, CollectableId itemType)
{
    s32 flag;

    flag = collectable_getCollectedFlag(arg0, itemType);
    if (flag == 0)
    {
        return -1;
    }
    return (flag_getValue(flag) || _glcutDll_entrypoint_20() || game_isReplayMinigame()) ? TRUE : FALSE;
}

void collectable_collectItem(s32 arg0, CollectableId itemType)
{
    s32 flag;

    flag = collectable_getCollectedFlag(arg0, itemType);
    if (flag != 0)
    {
        flag_setValueTrue(flag);
        switch (itemType)
        {
        case TYPE_6_NOTE:
            func_800D24E8(0xD0, collectable_getCollectedTotal(TYPE_6_NOTE), 0);
            break;
        case TYPE_1_JIGGY:
            func_800D24E8(0xD6, collectable_getCollectedTotal(TYPE_1_JIGGY), 0);
        case TYPE_0_JINJO:
            event_sendToAllActors(EVENT_B7_JIGGY_OR_JINJO_COLLECTED, (arg0 << 0x10) | (itemType & 0xFFFF));
            break;
        }
    }
}

void collectable_setJiggySpawnedAndCollected(s32 arg0, CollectableId itemType, u32 arg2)
{
    if (itemType == TYPE_1_JIGGY)
    {
        collectable_setSpawnedTrue(arg0, itemType);
        collectable_collectItem(arg0, itemType);
        if (arg2 == 0)
        {
            func_800FC660(5);
        }
    }
}

s32 collectable_getJinjoColor(s32 arg0)
{
    return sJinjoData[arg0 - 1].color;
}


Actor* collectable_itemSpawnMovement(PropId arg0, f32* coords, u32 spawnStyle, s32* arg3)
{
    *arg3 = 0;
    switch (spawnStyle)
    {
    case 0: //Random Low Velocity
        return _chbounce_entrypoint_7(0x1C, coords, arg0);
    case 1: //Small Bounce
        return _chbounce_entrypoint_7(0x1D, coords, arg0);
    case 4: //CCW
        return _chbounce_entrypoint_7(0x1E, coords, arg0);
    case 3:
        *arg3 = 1;
    case 2: //Spin CCW
        return actor_spawnWithYaw_f32(arg0, coords, 0);
    case 5: //High Velocity
        return _chbounce_entrypoint_7(0x1F, coords, arg0);
    case 6: //Random High Velocity
        return _chbounce_entrypoint_7(0x20, coords, arg0);
    default:
        return 0;
    }
}


Unk80132ED0* collectable_itemSetup(s32 arg0, f32* coords, s32 spawnStyle, Unk80132ED0* arg3)
{
    CollectableId itemType;
    s32 itemFlag;
    Actor* sp2C;
    s32 sp28;

    itemFlag = (arg0 >> 0x10) & 0xFFFF;
    itemType = arg0 & 0xFFFF;
    switch (itemType)
    {
    case TYPE_1_JIGGY:
        sp2C = collectable_itemSpawnMovement(PROP_21F_JIGGY_REAL, coords, spawnStyle, &sp28);
        if (sp28 == 0)
        {
            event_sendToActor(sp2C, EVENT_14_PLAY_APPEAR_JINGLE, 1);
        }
        collectable_setMarkerForJiggy(itemFlag, itemType, sp2C->unk0);
        break;
    case TYPE_0_JINJO:
        sp2C = collectable_itemSpawnMovement(PROP_1F4_JINJO_REAL, coords, spawnStyle, &sp28);
        if (sp28 == 0)
        {
            event_sendToActor(sp2C, EVENT_14_PLAY_APPEAR_JINGLE, 1);
        }
        break;
    case TYPE_4_CHEATO:
        sp2C = collectable_itemSpawnMovement(PROP_136_CHEATO_PAGE_REAL, coords, spawnStyle, &sp28);
        if (sp28 == 0)
        {
            event_sendToActor(sp2C, EVENT_14_PLAY_APPEAR_JINGLE, 1);
        }
        break;
    case TYPE_2_EMPTY_HONEYCOMB:
        sp2C = collectable_itemSpawnMovement(PROP_220_EMPTY_HONEYCOMB_REAL, coords, spawnStyle, &sp28);
        break;
    case TYPE_3_GLOWBO:
        sp2C = collectable_itemSpawnMovement(PROP_21B_GLOWBO_REAL, coords, spawnStyle, &sp28);
        break;
    case TYPE_7_DOUBLOON:
        sp2C = collectable_itemSpawnMovement(PROP_4E5_DOUBLOON_REAL, coords, spawnStyle, &sp28);
        break;
    case TYPE_8_BIG_TOP_TICKET:
        sp2C = collectable_itemSpawnMovement(PROP_3C6_BIG_TOP_TICKET_REAL, coords, spawnStyle, &sp28);
        break;
    default:
#ifdef AVOID_UB
        return NULL;
#endif
        break;
    }
    collectable_setupActor(sp2C, itemFlag, itemType, 0);
    if ((arg3 != NULL) && (arg3->unk18_16))
    {
        event_setPointer(sp2C->unk0);
        event_sendToActorByMarker(arg3, EVENT_0D_COLLECTABLE_SPAWNED, arg0);
    }
    return sp2C->unk0;
}

void collectable_itemInit(s32 arg0, s32 x, s32 y, s32 z, s32 spawnStyle, Unk80132ED0* arg5)
{
    f32 temp;
    f32 coords[3];
    coords[0] = (f32)x;
    coords[1] = (f32)y;
    coords[2] = (f32)z;
    collectable_itemSetup(arg0, coords, spawnStyle, arg5);
}

void collectable_spawnItem(u32 itemIndex, CollectableId itemType, f32* spawnCoords, u32 spawnStyle, Unk80132ED0* arg4)
{
    s32 sp44[3];
    s32 temp;
    f32 sp34[3];
    if ((collectable_isSpawned(itemIndex, itemType) == 0) && (collectable_isCollected(itemIndex, itemType) == 0))
    {
        collectable_setSpawnedTrue(itemIndex, itemType);
        func_800D053C(itemIndex, itemType);
        if (spawnCoords != NULL)
        {
            ml_vec3f_to_vec3i(sp44, spawnCoords);
        }
        else
        {
            collectable_getJiggyCoords(itemIndex, itemType, sp34);
            ml_vec3f_to_vec3i(sp44, sp34);
        }
        _chbaddiesetup_entrypoint_6(&collectable_itemInit, (itemIndex << 0x10) | (itemType & 0xFFFF), sp44[0], sp44[1], sp44[2], spawnStyle, (s32) arg4);
    }
}

Unk80132ED0* func_800D10D4(s32 itemIndex, CollectableId itemType, f32* spawnCoords, u32 spawnStyle, Unk80132ED0* arg4)
{
    s32 pad;
    f32 coords[3];

    if (collectable_isSpawned(itemIndex, itemType))
    {
        return NULL;
    }
    if (collectable_isCollected(itemIndex, itemType))
    {
        return NULL;
    }
    collectable_setSpawnedTrue(itemIndex, itemType);
    func_800D053C(itemIndex, itemType);
    if (spawnCoords != NULL)
    {
        return collectable_itemSetup((itemIndex << 0x10) | (itemType & 0xFFFF), spawnCoords, spawnStyle, arg4);
    }
    collectable_getJiggyCoords(itemIndex, itemType, coords);
    return collectable_itemSetup((itemIndex << 0x10) | (itemType & 0xFFFF), coords, spawnStyle, arg4);
}

void func_800D119C(s32 itemIndex, CollectableId itemType)
{
    if (!collectable_isCollected(itemIndex, itemType) && collectable_isSpawned(itemIndex, itemType))
    {
        if (itemType == TYPE_1_JIGGY)
        {
            actorMarker_mark_delete(collectable_getMarkerForJiggy(itemIndex, TYPE_1_JIGGY));
            collectable_setMarkerForJiggy(itemIndex, TYPE_1_JIGGY, NULL);
        }
        collectable_setSpawnedFalse(itemIndex, itemType);
    }
}

// func_800D1218
void collectable_getJiggyMarkerPosition(s32 arg0, CollectableId arg1, f32* arg2)
{
    Unk80132ED0 *temp_v0;

    temp_v0 = collectable_getMarkerForJiggy(arg0, arg1);
    if (temp_v0 != NULL) 
    {
        ml_vec3f_copy(arg2, actorList_getFromMarker(temp_v0)->position);
    }
}

void func_800D1254(s32 arg0, CollectableId arg1, f32* arg2)
{
    s32 pad;
    Actor* temp_v0_2;
    Unk80132ED0 *temp_v0;

    temp_v0 = collectable_getMarkerForJiggy(arg0, arg1);
    if (temp_v0 != NULL)
    {
        temp_v0_2 = actorList_getFromMarker(temp_v0);
        ml_vec3f_copy(temp_v0_2->position, arg2);
        func_80103014(temp_v0_2);
    }
}

s32 collectable_getNumJinjoOfColor(u32 JinjoColor)
{
    s32 idx;
    s32 count;

    count = 0;
    idx = collectable_getStartIdx(TYPE_0_JINJO);
    while (collectable_getTotalCount(TYPE_0_JINJO) >= idx)
    {
        if (JinjoColor == sJinjoData[idx - 1].color)
        {
            count++;
        }
        idx++;
    }
    return count;
}

s32 collectable_getNumJinjoCollectedColor(s32 JinjoColor)
{
    s32 var_s0;
    u32 var_s2;

    var_s2 = 0;
    var_s0 = collectable_getStartIdx(TYPE_0_JINJO);

    while (collectable_getTotalCount(TYPE_0_JINJO) >= var_s0)
    {
        if ((JinjoColor == sJinjoData[var_s0 - 1].color) && (collectable_isCollected(var_s0, TYPE_0_JINJO) != 0))
        {
            var_s2 += 1;
        }
        var_s0 += 1;
    }

    return var_s2;
}

s32 func_800D13E8(s32 arg0, s32 arg1)
{
    s32 idx;

    if (arg0 == TYPE_6_NOTE)
    {
        idx = collectable_getStartIdx(arg0);
        while (collectable_getTotalCount(arg0) >= idx)
        {
            if (arg1 == sNoteData[idx - 1].level)
            {
                return idx - 1;
            }
            idx++;
        }
    }
    return 0;
}

// D_8011AB40
JinjoData sJinjoData[45] = {
    {0x10, 0x9, 0x0}, {0x10, 0x9, 0x0}, {0x10, 0x9, 0x0}, {0x10, 0x9, 0x0}, {0x10, 0x9, 0x0},
    {0xF, 0x9, 0x0}, {0xF, 0x9, 0x0}, {0xF, 0x9, 0x0}, {0xF, 0x9, 0x0}, {0xF, 0x9, 0x0},
    {0x12, 0x9, 0x0}, {0x12, 0x9, 0x0}, {0x12, 0x9, 0x0}, {0x12, 0x9, 0x0}, {0x12, 0x9, 0x0},
    {0x14, 0x9, 0x0}, {0x14, 0x9, 0x0}, {0x14, 0x9, 0x0}, {0x14, 0x9, 0x0}, {0x14, 0x9, 0x1},
    {0x15, 0x9, 0x0}, {0x15, 0x9, 0x0}, {0x15, 0x9, 0x0}, {0x15, 0x9, 0x0}, {0x15, 0x9, 0x0},
    {0x16, 0x9, 0x0}, {0x16, 0x9, 0x0}, {0x16, 0x9, 0x0}, {0x16, 0x9, 0x0}, {0x16, 0x9, 0x0},
    {0x17, 0x9, 0x0}, {0x17, 0x9, 0x0}, {0x17, 0x9, 0x0}, {0x17, 0x9, 0x0}, {0x17, 0x9, 0x0},
    {0x18, 0x9, 0x0}, {0x18, 0x9, 0x0}, {0x18, 0x9, 0x0}, {0x18, 0x9, 0x0}, {0x18, 0x9, 0x0},
    {0x1A, 0x9, 0x0}, {0x1A, 0x9, 0x0}, {0x1A, 0x9, 0x0}, {0x1A, 0x9, 0x0}, {0x13, 0x9, 0x0}};
// D_8011ABC8
CollectableData sJiggyData[90] = {
    {0x10, 0}, {0x10, 0}, {0x10, 2}, {0x10, 1}, {0x10, 4}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 3},
    {0xF, 6}, {0xF, 5}, {0xF, 0}, {0xF, 0}, {0xF, 46}, {0xF, 20}, {0xF, 0}, {0xF, 0}, {0xF, 0}, {0xF, 0},
    {0x12, 12}, {0x12, 16}, {0x12, 21}, {0x12, 17}, {0x12, 41}, {0x12, 0}, {0x12, 15}, {0x12, 0}, {0x12, 0}, {0x12, 7},
    {0x14, 44}, {0x14, 8}, {0x14, 11}, {0x14, 0}, {0x14, 0}, {0x14, 14}, {0x14, 36}, {0x14, 9}, {0x14, 0}, {0x14, 34},
    {0x15, 0}, {0x15, 0}, {0x15, 18}, {0x15, 24}, {0x15, 13}, {0x15, 32}, {0x15, 25}, {0x15, 0}, {0x15, 19}, {0x15, 0},
    {0x16, 0}, {0x16, 0}, {0x16, 49}, {0x16, 42}, {0x16, 0}, {0x16, 23}, {0x16, 0}, {0x16, 0}, {0x16, 31}, {0x16, 0},
    {0x17, 37}, {0x17, 26}, {0x17, 22}, {0x17, 45}, {0x17, 0}, {0x17, 48}, {0x17, 0}, {0x17, 30}, {0x17, 40}, {0x17, 0},
    {0x18, 39}, {0x18, 35}, {0x18, 28}, {0x18, 47}, {0x18, 43}, {0x18, 38}, {0x18, 0}, {0x18, 33}, {0x18, 0}, {0x18, 0},
    {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 29}};
// D_8011AC7C
CollectableData sEmptyHoneycombData[25] = {
    {0x10, 0}, {0x10, 0}, {0x10, 0}, {0xF, 4}, {0xF, 0}, {0xF, 3}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x14, 1},
    {0x14, 0}, {0x14, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x17, 0}, {0x17, 0},
    {0x17, 0}, {0x18, 2}, {0x18, 0}, {0x18, 0}, {0x1A, 0}};
// D_8011ACB0
CollectableData sGlowboData[17] = {
    {0x10, 0}, {0x10, 0}, {0xF, 0}, {0xF, 0}, {0x12, 0}, {0x12, 0}, {0x14, 0}, {0x14, 0}, {0x15, 0}, {0x15, 0},
    {0x16, 0}, {0x16, 0}, {0x17, 0}, {0x17, 0}, {0x18, 0}, {0x18, 0}, {0x1A, 0}};
// D_8011ACD4
CollectableData sCheatoPageData[25] = {
    {0x10, 0}, {0x10, 0}, {0x10, 0}, {0xF, 4}, {0xF, 0}, {0xF, 0}, {0x12, 0}, {0x12, 0}, {0x12, 3}, {0x14, 1},
    {0x14, 2}, {0x14, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x16, 6}, {0x16, 0}, {0x16, 0}, {0x17, 0}, {0x17, 0},
    {0x17, 0}, {0x18, 8}, {0x18, 5}, {0x18, 7}, {0x13, 0}};
// D_8011AD08
CollectableData sNoteData[154] = {
    {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0},
    {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 0}, {0x10, 1}, {0xF, 0}, {0xF, 0}, {0xF, 0},
    {0xF, 0}, {0xF, 0}, {0xF, 0}, {0xF, 0}, {0xF, 0}, {0xF, 0}, {0xF, 0}, {0xF, 0}, {0xF, 0}, {0xF, 0},
    {0xF, 0}, {0xF, 0}, {0xF, 0}, {0xF, 1}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0},
    {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0}, {0x12, 0},
    {0x12, 1}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0},
    {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 1}, {0x15, 0}, {0x15, 0},
    {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0},
    {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x15, 0}, {0x15, 1}, {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0},
    {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0}, {0x16, 0},
    {0x16, 0}, {0x16, 1}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0},
    {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 0}, {0x17, 1}, {0x18, 0},
    {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 0},
    {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 0}, {0x18, 1}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0},
    {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0}, {0x1A, 0},
    {0x1A, 0}, {0x1A, 0}, {0x1A, 1}, {0x0, 0}};
// D_8011AE3C
u8 sDoubloonSpawnSlots[30] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0};
// D_8011AE5C
u8 sTicketSpawnSlots[4] = {1, 2, 3, 4};
// D_8011AE60
s32 sLevelJiggyStart = 0; // start of the current level's jiggy flags
unkD_8011AE64 D_8011AE64[4] = {{0x17, 1}, {0xA, 1}, {0xB, 1}, {0x47, 1}};
// D_8011AE74
glowingItems sGlowingItems[9] = {
    {0xB, 1, {500.0f, 750.0f}, {0xFF, 0xFF, 0x96}, 3},
    {0x13, 1, {500.0f, 750.0f}, {0xFF, 0xFF, 0x96}, 3},
    {0x14, 1, {500.0f, 750.0f}, {0xFF, 0xFF, 0x96}, 3},
    {0x17, 1, {500.0f, 750.0f}, {0xFF, 0xFF, 0x96}, 3},
    {0x1F, 1, {500.0f, 750.0f}, {0xFF, 0xFF, 0x96}, 3},
    {0x25, 1, {500.0f, 750.0f}, {0xFF, 0xFF, 0x96}, 3},
    {0x2D, 1, {500.0f, 750.0f}, {0xFF, 0xFF, 0x96}, 3},
    {0x3B, 1, {500.0f, 750.0f}, {0xFF, 0xFF, 0x96}, 3},
    {0x3E, 1, {500.0f, 750.0f}, {0xFF, 0xFF, 0x96}, 3}};
// Where the flags of each collectable type start: collected, then spawned.
// D_8011AF04
s32 sCollectedFlagBases[9] = {0x1F4, 0x250, 0x222, 0x23F, 0x2DB, 0x2FC, 0x44F, 0x13F, 0x50C};
// D_8011AF28
u32 sSpawnedFlagBases[9] = {0x221, 0x2AA, 0x23B, 0x250, 0x2F4, 0, 0, 0x509, 0x510};
