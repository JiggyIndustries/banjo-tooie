#include "ch/chuffycont.h"

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
} ChuffyContEntry;

extern u8 D_8012762C;

void func_80800000_chchuffycont(Actor* arg0, s32 state);
void func_8080046C_chchuffycont(Actor* arg0, NewOptionMenu* arg1);
void func_80800494_chchuffycont(Actor* arg0, NewOptionMenu* arg1);
void func_80800540_chchuffycont(Actor* arg0, s32 index);
void func_80800620_chchuffycont(Actor* arg0, s32 arg1);
int func_808006A4_chchuffycont(s32 index);
s32 func_8080070C_chchuffycont(Actor* arg0);
void func_80800A7C_chchuffycont(Actor* arg0);

void func_808002C4_chchuffycont(Actor* arg0);
void func_80800768_chchuffycont(Actor* arg0, GraphicsBuffers* arg1);
void func_80800440_chchuffycont(Actor* arg0);
s32 func_808001F8_chchuffycont(Actor* arg0, s32 msg, s32 arg2);

ChuffyContEntry D_80800B20_chchuffycont[7] = {{215, FLAG_4ED_TRAIN_PARKED_IN_GGM, FLAG2_669_TRAIN_DESTINATION_GGM, -1, ZOOMBOX_SPRITE_3F_BULLION_BILL}, {236, FLAG_4EE_TRAIN_PARKED_IN_WW, FLAG2_66A_TRAIN_DESTINATION_WW, FLAG_096_WW_TRAIN_STATION_UNLOCKED, ZOOMBOX_SPRITE_52_CONGA}, {341, FLAG_4F3_TRAIN_PARKED_IN_IOH, FLAG2_6CC_TRAIN_DESTINATION_IOH, FLAG_403_IOH_TRAIN_STATION_UNLOCKED, ZOOMBOX_SPRITE_7D_MINGELLA},
    {276, FLAG_4F0_TRAIN_PARKED_IN_TDL, FLAG2_6AA_TRAIN_DESTINATION_TDL, FLAG_164_TDL_TRAIN_STATION_UNLOCKED, ZOOMBOX_SPRITE_57_TERRY}, {258, FLAG_4EF_TRAIN_PARKED_IN_GI, FLAG2_6A9_TRAIN_DESTINATION_GI, FLAG_163_GI_TRAIN_STATION_UNLOCKED, ZOOMBOX_SPRITE_A3_MR_TANNOY}, {297, FLAG_4F2_TRAIN_PARKED_IN_HFP_LAVA, FLAG2_6BC_TRAIN_DESTINATION_HFP_LAVA, FLAG_1D0_HFP_LAVA_TRAIN_STATION_UNLOCKED,
    ZOOMBOX_SPRITE_AA_SABREMAN}, {298, FLAG_4F1_TRAIN_PARKED_IN_HFP_ICY, FLAG2_6BB_TRAIN_DESTINATION_HFP_ICY, FLAG_1CF_HFP_ICY_TRAIN_STATION_UNLOCKED, ZOOMBOX_SPRITE_47_BOGGY}};
s16 D_80800B68_chchuffycont[8] = {19, SFX_4E9_CHUFFY_LOOP, 22, 20000, 1, 500, 5000, 0};
f32 D_80800B78_chchuffycont[3] = {0.0f, 0.0f, -1.5e+03f};
ActorData D_80800B84_chchuffycont = {MARKER_206_CHUFFY_CONTROL_PAD, PROP_2A6_CHUFFY_CONTROL_PAD, ASSET_903_MODEL_CHUFFY_TRAIN_CONTROL_PAD, 1, NULL, func_808002C4_chchuffycont, func_80105834, func_80800768_chchuffycont,
    0, 0, 0.0f, 0, 0, {{10, 6148}}, NULL, NULL, 0, 0, func_80800440_chchuffycont,
    actor_new, {{-32768, 1026}}, func_808001F8_chchuffycont, NULL};

void func_80800000_chchuffycont(Actor* arg0, s32 state)
{
    s32 count;
    NewOptionMenu* option;

    if (arg0->unk70_10 == 5) {
        _gcnewoption_entrypoint_6(arg0, 1);
        func_80090708(0);
        func_8010A828(arg0, 2);
    }
    func_80102424(arg0, state);
    switch (arg0->unk70_10) {
        case 2:
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_F96_DIALOG_OLD_KING_COAL_GGM_TRAIN_REFUSE, 0xE, arg0->position, ZOOMBOX_SPRITE_42_OLD_KING_COAL);
            break;

        case 3:
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_D80_DIALOG_OLD_KING_COAL_NO_STATIONS_OPEN, 0xE, arg0->position, ZOOMBOX_SPRITE_42_OLD_KING_COAL);
            break;

        case 6:
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_12C5_DIALOG_OLD_KING_COAL_HFP_REFUSE_ICY_SIDE, 0xE, arg0->position, ZOOMBOX_SPRITE_42_OLD_KING_COAL);
            break;

        case 5:
            count = func_8080070C_chchuffycont(arg0);
            _gcnewoption_entrypoint_4(arg0, 1, &_gcnewoption_entrypoint_35, 0, ASSET_184B_DIALOG_CHUFFY_DESTINATION_MENU);
            option = actor_getAdditionalMem(arg0, 1);
            func_80090708(2);
            _gcnewoption_entrypoint_8(option, (count > 5) ? 5 : count);
            _gcnewoption_entrypoint_9(option, count);
            _gcnewoption_entrypoint_10(option, 0);
            func_8080046C_chchuffycont(arg0, option);
            _gcnewoption_entrypoint_14(option, 0, 1, 3, 4.0f);
            _gcnewoption_entrypoint_40(option, 0x41, 0x22, 0x20, 0.8f, 1.0f);
            _gcnewoption_entrypoint_42(option, 0.1f);
            _gcnewoption_entrypoint_11(option);
            func_8010A828(arg0, 0xA);
            break;
    }
}

s32 func_808001F8_chchuffycont(Actor* arg0, s32 msg, s32 arg2)
{
    NewOptionMenu* option;

    switch (msg) {
        case EVENT_91_ACTOR_STOOD_ON:
            arg0->unk64_19 = TRUE;
            break;

        case EVENT_20_OPTION_MENU_CALLBACK:
            option = event_getPointer();
            switch (((s16*)&arg2)[1]) {
                case 3:
                    func_80800620_chchuffycont(arg0, ((s16*)&arg2)[0]);
                    func_80800000_chchuffycont(arg0, 1);
                    break;

                case 0:
                    func_80800494_chchuffycont(arg0, option);
                    break;

                case 2:
                    func_80800000_chchuffycont(arg0, 1);
                    break;
            }
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800000_chchuffycont(arg0, 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808002C4_chchuffycont(Actor* arg0)
{
    func_80800A7C_chchuffycont(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (!flag_getValue(FLAG2_66D_DIALOG_GGM_OLD_KING_COAL_TRAIN_CONTROL_PAD) && !flag_getValue(FLAG_086_GGM_OLD_KING_COAL_DEFEATED) && func_8010CAC0(arg0->position, 0xFA)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_FAC_DIALOG_OLD_KING_COAL_GGM_TRAIN_CONTROL_PAD, 0xE, NULL, ZOOMBOX_SPRITE_42_OLD_KING_COAL);
                flag_setValueTrue(FLAG2_66D_DIALOG_GGM_OLD_KING_COAL_TRAIN_CONTROL_PAD);
            }
            if (arg0->unk64_19 && _subaddiedialog_entrypoint_4(arg0->position, 100, 0)) {
                if (!flag_getValue(FLAG_086_GGM_OLD_KING_COAL_DEFEATED)) {
                    arg0->unk74_30 = FALSE;
                    func_80800000_chchuffycont(arg0, 2);
                } else {
                    if (func_8080070C_chchuffycont(arg0) <= 0) {
                        arg0->unk74_30 = FALSE;
                        func_80800000_chchuffycont(arg0, 3);
                        break;
                    }
                    func_80800000_chchuffycont(arg0, 5);
                }
            }
            break;

        case 5:
            _gcnewoption_entrypoint_0(actor_getAdditionalMem(arg0, 1));
            break;
    }
    if (arg0->unk64_19) {
        arg0->unk64_19 = FALSE;
    }
}

void func_80800440_chchuffycont(Actor* arg0)
{
    arg0->scale = 0.5f;
    func_8010A828(arg0, 2);
}

void func_8080046C_chchuffycont(Actor* arg0, NewOptionMenu* arg1)
{
    _gcnewoption_entrypoint_32(arg1, ZOOMBOX_SPRITE_42_OLD_KING_COAL);
}

void func_80800494_chchuffycont(Actor* arg0, NewOptionMenu* arg1)
{
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; i < 7; i++) {
        if (func_808006A4_chchuffycont(i)) {
            _gcnewoption_entrypoint_12(arg1, n, i + 0xA);
            _gcnewoption_entrypoint_31(arg1, n, D_80800B20_chchuffycont[i].unk8);
            n++;
        }
    }
}

void func_80800540_chchuffycont(Actor* arg0, s32 index)
{
    s32 i;

    if (D_80800B20_chchuffycont[index].map == MAP_12A_HFP_ICE_TRAIN_STATION && !flag_getValue(FLAG_171_HFP_CHUFFYS_ENGINE_COOLED)) {
        func_80800000_chchuffycont(arg0, 6);
        return;
    }
    flag_setValueTrue(D_80800B20_chchuffycont[index].unk4);
    for (i = 0; i < 7; i++) {
        if (flag_getValue(D_80800B20_chchuffycont[i].unk2)) {
            break;
        }
    }
    if (D_80800B20_chchuffycont[i].map == MAP_EC_WW_TRAIN_STATION) {
        flag_setValueTrue(FLAG2_6E7_TRAIN_DEPARTING_WW);
    }
    _glcutDll_entrypoint_0();
    _glcutDll_entrypoint_7(D_80800B20_chchuffycont[i].map);
    _glcutDll_entrypoint_10(MAP_D0_GGM_CHUFFYS_CAB);
    _glcutDll_entrypoint_22(0x6F);
    _glcutDll_entrypoint_16();
}

void func_80800620_chchuffycont(Actor* arg0, s32 arg1)
{
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; i < 7; i++) {
        if (func_808006A4_chchuffycont(i)) {
            if (n == arg1) {
                func_80800540_chchuffycont(arg0, i);
                return;
            }
            n++;
        }
    }
}

int func_808006A4_chchuffycont(s32 index)
{
    return (D_80800B20_chchuffycont[index].unk6 == -1 || flag_getValue(D_80800B20_chchuffycont[index].unk6)) && !flag_getValue(D_80800B20_chchuffycont[index].unk2);
}

s32 func_8080070C_chchuffycont(Actor* arg0)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 7; i++) {
        if (func_808006A4_chchuffycont(i)) {
            count++;
        }
    }
    return count;
}

void func_80800768_chchuffycont(Actor* arg0, GraphicsBuffers* arg1)
{
    NewOptionMenu* option;

    if (func_800EB854() == 3) {
        option = actor_getAdditionalMem(arg0, 1);
        if (option != NULL) {
            _gcnewoption_entrypoint_1(option, arg1);
        }
    } else {
        actor_draw(arg0, arg1);
    }
}

s32 chchuffycont_entrypoint_0(MapId* arg0, s32* arg1)
{
    s32 i;
    s32 j;
    MapId map;

    if (map_getCurrent() == MAP_D0_GGM_CHUFFYS_CAB) {
        for (i = 0; i < 7; i++) {
            if (flag_getValue(D_80800B20_chchuffycont[i].unk2)) {
                break;
            }
        }
        *arg0 = D_80800B20_chchuffycont[i].map;
        *arg1 = 2;
        if (flag_getValue(FLAG2_66B_TRAIN_DEPARTED)) {
            func_800A7A5C();
        } else if (_gcsectionDll_entrypoint_4(*arg0) != _gcsectionDll_entrypoint_4(MAP_D0_GGM_CHUFFYS_CAB)) {
            func_800A8230();
        }
        flag_setValue(FLAG2_66B_TRAIN_DEPARTED, FALSE);
        return TRUE;
    }
    map = map_getCurrent();
    for (j = 0; j < 7; j++) {
        if (map == D_80800B20_chchuffycont[j].map) {
            break;
        }
    }
    if (flag_getValue(D_80800B20_chchuffycont[j].unk2)) {
        *arg0 = MAP_D0_GGM_CHUFFYS_CAB;
        *arg1 = 1;
        if (_gcsectionDll_entrypoint_4(MAP_D0_GGM_CHUFFYS_CAB) != D_8012762C) {
            func_800A8230();
        }
        return TRUE;
    }
    return FALSE;
}

s32 chchuffycont_entrypoint_1(MapId* arg0, s32* arg1)
{
    MapId map;
    s32 result;
    s32 i;
    s32 j;

    map = map_getCurrent();
    result = FALSE;
    if (map == MAP_121_GGM_INSIDE_CHUFFY_WAGON) {
        if (!flag_getValue(FLAG_095_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED)) {
            *arg0 = MAP_D7_GGM_TRAIN_STATION;
            *arg1 = 3;
        } else {
            for (i = 0; i < 7; i++) {
                if (flag_getValue(D_80800B20_chchuffycont[i].unk2)) {
                    break;
                }
            }
            *arg0 = D_80800B20_chchuffycont[i].map;
            *arg1 = 3;
        }
        if (_gcsectionDll_entrypoint_4(*arg0) != _gcsectionDll_entrypoint_4(MAP_121_GGM_INSIDE_CHUFFY_WAGON)) {
            func_800A8230();
        }
        result = TRUE;
    } else {
        for (j = 0; j < 7; j++) {
            if (map == D_80800B20_chchuffycont[j].map) {
                break;
            }
        }
        if (flag_getValue(D_80800B20_chchuffycont[j].unk2) || (map == MAP_D7_GGM_TRAIN_STATION && !flag_getValue(FLAG_095_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED))) {
            *arg0 = MAP_121_GGM_INSIDE_CHUFFY_WAGON;
            *arg1 = 1;
            result = TRUE;
            if (_gcsectionDll_entrypoint_4(MAP_121_GGM_INSIDE_CHUFFY_WAGON) != D_8012762C) {
                func_800A8230();
            }
        }
    }
    return result;
}

void func_80800A7C_chchuffycont(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, D_80800B78_chchuffycont, 1, D_80800B68_chchuffycont);
}

ActorData* chchuffycont_entrypoint_2(void)
{
    return &D_80800B84_chchuffycont;
}

s32 chchuffycont_entrypoint_3(void)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        if (flag_getValue(D_80800B20_chchuffycont[i].unk2)) {
            break;
        }
    }
    return _gcsectionDll_entrypoint_4(D_80800B20_chchuffycont[i].map);
}
