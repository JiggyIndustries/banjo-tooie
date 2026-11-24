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

extern s16 D_808006FE_chconga;

void func_80800118_chconga(Actor* arg0);
void func_80800280_chconga(Actor* arg0);
void func_8080000C_chconga(Actor* arg0);
s32 func_808002A0_chconga(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800670_chconga[12] = {0x0,        0x0,      0x40D66666, 0xFE0000,  0x40D66666, 0xFE0000,
                              0x40D66666, 0xFE0000, 0x3F4CCCCD, 0x3ED0000, 0x40D66666, 0xFE0000};
ActorData D_808006A0_chconga = {437, 819, 0x693, 1, D_80800670_chconga, func_80800118_chconga, func_80800118_chconga,
    func_80101870, 0, 0, 3.0f, 0, 0, {{4, 288}}, func_80800280_chconga, NULL, 0x14,
    0, func_8080000C_chconga, func_80107C2C, {{-32768, 1042}}, func_808002A0_chconga,
    0, 0};
f32 D_808006E8_chconga[4] = {343.0f, 343.0f, 343.0f, 171.5f};
s32 D_808006F8_chconga[1] = {0xA10190};
s16 D_808006FC_chconga = 0;
static u32 D_808006FC_chconga_rest[5] = {0x1, 0x120E0000, 0x520000, 0xC063C, 0x2000000};
u32 D_80800714_chconga[4] = {0x130417, 0xD0166, 0x1800016, 0x2EE00000};
u32 D_80800724_chconga[7] = {0x3ED70A3D, 0x3EF5C28F, 0x3F0A3D71, 0x3F2E147B, 0x3F400000, 0x3F4F5C29, 0xBF800000};

ActorData* chconga_entrypoint_0()
{
    return &D_808006A0_chconga;
}
void func_8080000C_chconga(Actor* arg0)
{
    s32 retry;
    s32 isBK;
    s32 sp1C;

    retry = flag_getValue(FLAG_17F_RETRY_BOSS_MR_PATCH);
    isBK = character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK);
    sp1C = func_800D395C();
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
    } else if (flag_getValue(FLAG_09C_UNK)) {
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
            inventory_showValue(0x4D);
            func_80800538_chconga(arg0);
            func_80800618_chconga(arg0);
            break;

        case 2:
            inventory_showValue(0x4D);
            func_80800618_chconga(arg0);
            break;

        case 3:
            inventory_showValue(0x4D);
            func_80103DFC(arg0, sp2C);
            if (_subaddieitem_entrypoint_3(arg0, sp2C, actor_getAdditionalMem(arg0, 0))) {
                flag_setValueTrue(FLAG_04A_UNK);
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
            return inventory_getValue(0x4D);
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
    if (flag_getValue(FLAG_04A_UNK) && character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK)) {
        D_808006FE_chconga = func_808004BC_chconga(arg0, 0x1101);
    } else {
        if (inventory_getValue(0x4D) >= 4) {
            D_808006FC_chconga = 0x10B1;
        } else {
            D_808006FC_chconga = 0x10B0;
        }
        if (inventory_getValue(0x4D) >= 4) {
            D_808006FE_chconga = 0x10B3;
        } else {
            D_808006FE_chconga = 0x10B2;
        }
    }
    if (_subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_808006F8_chconga) == 0x1101) {
        event_sendToActorsOfType(0x46E, 7, 0);
    }
}

void func_80800618_chconga(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800714_chconga, D_80800724_chconga);
}
