#include "ch/conga.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 textId;
} CongaData;

#define CONGA_DATA(a) ((CongaData*)((a)->actorData))

void func_80800374_chconga(Actor* arg0, s32 arg1, s32 arg2);
s32 func_80800478_chconga(Actor* arg0, s32 arg1, s32 arg2);
s32 func_808004BC_chconga(Actor* arg0, s32 arg1);
void func_80800538_chconga(Actor* arg0);
void func_80800618_chconga(Actor* arg0);

#ifdef NON_MATCHING
#define D_808006FE_chconga (D_808006F8_chconga.unk6)
#else
extern s16 D_808006FE_chconga;
#endif

void func_80800118_chconga(Actor* arg0);
void func_80800280_chconga(Actor* arg0);
void func_8080000C_chconga(Actor* arg0);
s32 func_808002A0_chconga(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800670_chconga[6] = {{0.0f, 0, 0}, {6.7f, 254, 0}, {6.7f, 254, 0}, {6.7f, 254, 0}, {0.8f, 0x3ED, 0}, {6.7f, 254, 0}};
ActorData D_808006A0_chconga = {437, 819, 0x693, 1, D_80800670_chconga, func_80800118_chconga, func_80800118_chconga,
    actor_draw, 0, 0, 3.0f, 0, 0, {{4, 288}}, func_80800280_chconga, NULL, 0x14,
    0, func_8080000C_chconga, actor_new, {{-32768, 1042}}, func_808002A0_chconga,
    NULL};
f32 D_808006E8_chconga[4] = {343.0f, 343.0f, 343.0f, 171.5f};
subaddiedialog_UnkStruct0 D_808006F8_chconga = {FLAG_0A1_DIALOG_WW_CONGA, 400, 0, 0, 1, 0x120E, 0, 82, 0, 12, 6, 60, 2};
s16 D_80800714_chconga[8] = {19, 1047, 13, 358, 384, 22, 12000, 0};
f32 D_80800724_chconga[7] = {0.42f, 0.48f, 0.54f, 0.68f, 0.75f, 0.81f, -1.0f};

ActorData* chconga_entrypoint_0(void)
{
    return &D_808006A0_chconga;
}
void func_8080000C_chconga(Actor* arg0)
{
    s32 retry;
    s32 isBK;
    s32 sp1C;

    retry = flag_getValue(FLAG_17F_HAS_ENTERED_MR_PATCH_FIGHT);
    isBK = character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK);
    sp1C = game_isReplayMinigame();
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
    } else if (flag_getValue(FLAG_09C_WW_MR_PATCH_DEFEATED)) {
        actor_mark_delete(arg0);
        return;
    } else if (sp1C && !retry) {
        func_80102424(arg0, 4);
        func_80105A9C(arg0, 400.0f);
    } else if (retry && isBK) {
        actor_mark_delete(arg0);
        return;
    }
    _subaddieitem_entrypoint_0(actor_getAdditionalMem(arg0, 0), 0x4E2, -1, 3);
    _subaddieitem_entrypoint_1(actor_getAdditionalMem(arg0, 0), 4);
}

void func_80800118_chconga(Actor* arg0)
{
    f32 sp2C[3];

    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    switch (arg0->unk70_10) {
        case 1:
            inventory_showValue(ITEM_4D_BIG_TOP_TICKET);
            func_80800538_chconga(arg0);
            func_80800618_chconga(arg0);
            break;

        case 2:
            inventory_showValue(ITEM_4D_BIG_TOP_TICKET);
            func_80800618_chconga(arg0);
            break;

        case 3:
            inventory_showValue(ITEM_4D_BIG_TOP_TICKET);
            func_80103DFC(arg0, sp2C);
            if (_subaddieitem_entrypoint_3(arg0, sp2C, actor_getAdditionalMem(arg0, 0))) {
                flag_setValueTrue(FLAG_04A_WW_BIG_TOP_TICKETS_GIVEN);
                func_80102424(arg0, 2);
                _subaddiedialog_entrypoint_11(arg0->unk0, CONGA_DATA(arg0)->textId, 0xE, arg0->position, 0x52);
                if (ability_getValue(ABILITY_1B_AIRBORNE_EGG_AIM) && ability_getValue(ABILITY_2D_EGGS_GRENADE)) {
                    event_sendToActorsOfType(0x46E, 7, 0);
                }
            }
            break;

        case 4:
            func_80105854(arg0);
            break;

        case 5:
            func_80800618_chconga(arg0);
            break;
    }
    _sudeflect_entrypoint_0(arg0->position, 150.0f, 175.0f, 0xA);
}

void func_80800280_chconga(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_808002A0_chconga(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800374_chconga(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case 0x30:
            return func_80800478_chconga(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_808006E8_chconga, arg0->scale);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _suexpression_entrypoint_7(arg0, 1, 0x52);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 45.0f, 15.0f);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800374_chconga(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x10B1:
            CONGA_DATA(arg0)->textId = func_808004BC_chconga(arg0, 0x10F2);
            _subaddieitem_entrypoint_2(actor_getAdditionalMem(arg0, 0));
            func_80102424(arg0, 3);
            break;

        case 0x10B3:
            CONGA_DATA(arg0)->textId = func_808004BC_chconga(arg0, 0x10F3);
            _subaddieitem_entrypoint_2(actor_getAdditionalMem(arg0, 0));
            func_80102424(arg0, 3);
            break;

        case 0x10F2:
        case 0x10F3:
        case 0x1101:
            func_80102424(arg0, 4);
            func_80105A9C(arg0, 400.0f);
            event_sendToActorsOfType(0x13C, 10, 0);
            break;

        default:
            func_80102424(arg0, 1);
            break;
    }
}

s32 func_80800478_chconga(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x10B0:
        case 0x10B1:
            return inventory_getValue(ITEM_4D_BIG_TOP_TICKET);
    }
    return 0;
}

s32 func_808004BC_chconga(Actor* arg0, s32 arg1)
{
    s32 textId;

    if (ability_getValue(ABILITY_1B_AIRBORNE_EGG_AIM) && ability_getValue(ABILITY_2D_EGGS_GRENADE)) {
        textId = arg1;
    } else if (ability_getValue(ABILITY_1B_AIRBORNE_EGG_AIM)) {
        textId = 0x1112;
    } else if (ability_getValue(ABILITY_2D_EGGS_GRENADE)) {
        textId = 0x10FF;
    } else {
        textId = 0x1113;
    }
    return textId;
}

void func_80800538_chconga(Actor* arg0)
{
    if (flag_getValue(FLAG_04A_WW_BIG_TOP_TICKETS_GIVEN) && character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK)) {
        D_808006FE_chconga = func_808004BC_chconga(arg0, 0x1101);
    } else {
        if (inventory_getValue(ITEM_4D_BIG_TOP_TICKET) >= 4) {
            D_808006F8_chconga.unk4 = 0x10B1;
        } else {
            D_808006F8_chconga.unk4 = 0x10B0;
        }
        if (inventory_getValue(ITEM_4D_BIG_TOP_TICKET) >= 4) {
            D_808006FE_chconga = 0x10B3;
        } else {
            D_808006FE_chconga = 0x10B2;
        }
    }
    if (_subaddiedialog_entrypoint_7(arg0, arg0->position, &D_808006F8_chconga) == 0x1101) {
        event_sendToActorsOfType(0x46E, 7, 0);
    }
}

void func_80800618_chconga(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800714_chconga, D_80800724_chconga);
}
