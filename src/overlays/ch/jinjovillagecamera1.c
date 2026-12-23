#include "ch/jinjovillagecamera1.h"

void func_808003C0_chjinjovillagecamera1(Actor* arg0);
void func_80800310_chjinjovillagecamera1(Actor* arg0);
s32 func_80800078_chjinjovillagecamera1(Actor* arg0, s32 msg, s32 arg2);

u8 D_80800470_chjinjovillagecamera1[12] = {0x10, 0x18, 0, 0x16, 0xD, 6, 3, 0xA, 0x13, 0, 0, 0};
u8 D_8080047C_chjinjovillagecamera1[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 D_80800488_chjinjovillagecamera1[12] = {4, 5, 1, 9, 6, 8, 3, 7, 2, 0, 0, 0};
ActorData D_80800494_chjinjovillagecamera1 = {MARKER_158_GENERIC, PROP_48E_JINJO_VILLAGE_CAMERA_1, 0, 1, NULL, func_808003C0_chjinjovillagecamera1, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{8, 1028}}, NULL, NULL, 0, 0, func_80800310_chjinjovillagecamera1,
    actor_new, {{-32768, 8194}}, func_80800078_chjinjovillagecamera1, NULL};

void func_80800000_chjinjovillagecamera1(Actor* arg0, s32 textId, s32 arg2)
{
    switch (textId) {
        case ASSET_1522_DIALOG_JINJO_JV_RESCUED:
            _glcutDll_entrypoint_17();
            break;

        case ASSET_1523_DIALOG_JINJO_JV_FIRST_FAMILY_COMPLETE:
        case ASSET_1524_DIALOG_JINJO_JV_RESCUED_FAMILY_COMPLETE:
        case ASSET_1565_DIALOG_JINJO_JV_FIRST_FAMILY_COMPLETE_WHITE:
            func_80101FDC(arg0, 2);
            arg0->unk58 = 1.5f;
            break;
    }
}

s32 func_80800078_chjinjovillagecamera1(Actor* arg0, s32 msg, s32 arg2)
{
    s32 color;
    s32 jinjo;
    s32 index;
    s32 pad;
    s32 textId;
    s32 collected;

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            color = flag_getMultipleValue(FLAG2_6D0_RESCUED_JINJO_COLOR, 4);
            if (map_getCurrent() == MAP_142_JV_JINJO_VILLAGE) {
                jinjo = _chjinjo_entrypoint_3(color);
                _glcutDll_entrypoint_24(jinjo, _glcutDll_entrypoint_9(), 0x84);
                return 3;
            }
            if (arg2 == D_8080047C_chjinjovillagecamera1[color]) {
                flag_setValueTrue(FLAG_39E_JV_JINJO_HOUSE_RESCUED_CUTSCENE);
            }
            return 3;

        case EVENT_49_MAP_LOADED:
            index = flag_getMultipleValue(FLAG2_6D0_RESCUED_JINJO_COLOR, 4);
            if (!_glcutDll_entrypoint_19(0x84)) {
                return FALSE;
            }
            if (map_getCurrent() == MAP_142_JV_JINJO_VILLAGE) {
                _capod_entrypoint_13(arg0->unk0, NULL, D_80800470_chjinjovillagecamera1[index], 0x810);
                return TRUE;
            }
            _capod_entrypoint_13(arg0->unk0, NULL, D_8080047C_chjinjovillagecamera1[index], 0x2830);
            if (!flag_getAndSetValue(FLAG_43C_DIALOG_JINJO_RESCUED, 1)) {
                collected = collectable_getNumJinjoCollectedColor(index);
                if (collected == collectable_getNumJinjoOfColor(index)) {
                    flag_setValueTrue(FLAG_43D_DIALOG_COMPLETE_JINJO_FAMILY);
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1524_DIALOG_JINJO_JV_RESCUED_FAMILY_COMPLETE, 4, NULL, _chjinjo_entrypoint_0(index));
                    return TRUE;
                }
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1522_DIALOG_JINJO_JV_RESCUED, 4, NULL, _chjinjo_entrypoint_0(index));
                return TRUE;
            }
            if (!flag_getAndSetValue(FLAG_43D_DIALOG_COMPLETE_JINJO_FAMILY, 1)) {
                textId = (index == 0) ? ASSET_1565_DIALOG_JINJO_JV_FIRST_FAMILY_COMPLETE_WHITE : ASSET_1523_DIALOG_JINJO_JV_FIRST_FAMILY_COMPLETE;
                _subaddiedialog_entrypoint_11(arg0->unk0, textId, 4, NULL, _chjinjo_entrypoint_0(index));
                return TRUE;
            }
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800000_chjinjovillagecamera1(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            return TRUE;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808002BC_chjinjovillagecamera1(Actor* arg0)
{
    s32 color;

    color = _chjinjo_entrypoint_2(-1);
    if (color != -1) {
        func_800BF744(9, 0);
        func_800BF744(D_80800488_chjinjovillagecamera1[color], 1);
    }
}

void func_80800310_chjinjovillagecamera1(Actor* arg0)
{
    s32 color;
    s32 collected;
    s32 total;
    s32 complete;

    func_808002BC_chjinjovillagecamera1(arg0);
    if (map_getCurrent() != MAP_142_JV_JINJO_VILLAGE) {
        color = _chjinjo_entrypoint_2(-1);
        collected = collectable_getNumJinjoCollectedColor(color);
        total = collectable_getNumJinjoOfColor(color);
        complete = (collected == total);
        if (_glcutDll_entrypoint_19(0x84)) {
            if (!complete || total == 1) {
                event_sendToActorsOfType(PROP_48F_JINJO_IN_HOME, EVENT_7E_JINJO_FAMILY_INCOMPLETE, 0);
            }
        } else if (complete) {
            func_800FDC28(0x12);
        }
    }
}

void func_808003C0_chjinjovillagecamera1(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                _chjinjo_entrypoint_1(_chjinjo_entrypoint_2(-1), 0);
                func_80101FDC(arg0, 3);
                arg0->unk58 = 2.5f;
            }
            break;

        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                _glcutDll_entrypoint_17();
            }
            break;
    }
}

ActorData* chjinjovillagecamera1_entrypoint_0(void)
{
    return &D_80800494_chjinjovillagecamera1;
}
