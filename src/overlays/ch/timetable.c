#include "ch/timetable.h"

void func_80800058_chtimetable(Actor* this);
s32 func_80800308_chtimetable(void);
void func_80800404_chtimetable(Actor* this);
s32 func_808005B8_chtimetable(Actor* this, s32 msg, s32 arg2);

TimetableEntry D_80800730_chtimetable[7] = {
    {0xD7, FLAG_4ED_TRAIN_PARKED_IN_GGM, 0xCF5, FLAG2_669_TRAIN_DESTINATION_GGM, -1},
    {0xEC, FLAG_4EE_TRAIN_PARKED_IN_WW, 0xCF6, FLAG2_66A_TRAIN_DESTINATION_WW, FLAG_096_WW_TRAIN_STATION_UNLOCKED},
    {0x155, FLAG_4F3_TRAIN_PARKED_IN_IOH, 0xCFB, FLAG2_6CC_TRAIN_DESTINATION_IOH, FLAG_403_IOH_TRAIN_STATION_UNLOCKED},
    {0x114, FLAG_4F0_TRAIN_PARKED_IN_TDL, 0xCF8, FLAG2_6AA_TRAIN_DESTINATION_TDL, FLAG_164_TDL_TRAIN_STATION_UNLOCKED},
    {0x102, FLAG_4EF_TRAIN_PARKED_IN_GI, 0xCF7, FLAG2_6A9_TRAIN_DESTINATION_GI, FLAG_163_GI_TRAIN_STATION_UNLOCKED},
    {0x129, FLAG_4F2_TRAIN_PARKED_IN_HFP_LAVA, 0xCF9, FLAG2_6BC_TRAIN_DESTINATION_HFP_LAVA, FLAG_1D0_HFP_LAVA_TRAIN_STATION_UNLOCKED},
    {0x12A, FLAG_4F1_TRAIN_PARKED_IN_HFP_ICY, 0xCFA, FLAG2_6BB_TRAIN_DESTINATION_HFP_ICY, FLAG_1CF_HFP_ICY_TRAIN_STATION_UNLOCKED},
};
f32 D_808007BC_chtimetable[4] = {260.0f, 175.0f, 175.0f, 75.0f};
ActorData D_808007CC_chtimetable = {MARKER_158_GENERIC, PROP_382_TIMETABLE, ASSET_931_MODEL_CHUFFY_SIGN, 1, NULL, func_80800404_chtimetable, NULL, actor_draw,
    0, 0, 1.5f, 0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_80800058_chtimetable,
    actor_new, {{-32768, 9298}}, func_808005B8_chtimetable, NULL};

#define TIMETABLE_DATA(a) ((TimetableData*)(a)->actorData)

void func_80800000_chtimetable(Actor* this, s32 index, f32 position[3])
{
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(index + 0x51F, this->position), position);
    position[2] = -1100.0f;
    position[1] = -50.0f;
}

void func_80800058_chtimetable(Actor* this)
{
    func_80102FDC(this, this->scale * 0.75f);
    func_80800000_chtimetable(this, 0, TIMETABLE_DATA(this)->unk10);
    func_80800000_chtimetable(this, 1, TIMETABLE_DATA(this)->unk0);
}

s32 func_808000B0_chtimetable(s32 map)
{
    s32 i;

    // BUG: 11 passes over 7 stations. Past the table the N64 reads data that matches no map.
#ifdef AVOID_UB
    for (i = 0; i < ARRLEN(D_80800730_chtimetable); i++) {
#else
    for (i = 0; i < 11; i++) {
#endif
        if (map == D_80800730_chtimetable[i].map) {
            return i;
        }
    }
    return -1;
}

s32 func_8080016C_chtimetable(Actor* this, s32 dest, s32 map)
{
    s32 i;

    if (!flag_getValue(FLAG_086_GGM_OLD_KING_COAL_DEFEATED)) {
        return FALSE;
    }
    if (map == MAP_12A_HFP_ICE_TRAIN_STATION && !flag_getValue(FLAG_171_HFP_CHUFFYS_ENGINE_COOLED)) {
        return FALSE;
    }
    i = func_808000B0_chtimetable(map);
    if (D_80800730_chtimetable[i].requiredFlag != -1 && !flag_getValue(D_80800730_chtimetable[i].requiredFlag)) {
        return FALSE;
    }
    if (flag_getValue(D_80800730_chtimetable[i].flag)) {
        return FALSE;
    }
    return TRUE;
}

void func_8080025C_chtimetable(Actor* this, s32 dest, s32 map)
{
    flag_setValueTrue(D_80800730_chtimetable[func_808000B0_chtimetable(map)].visitFlag);
    flag_setValueTrue(FLAG2_6B7_TRAIN_CALLED_FROM_TIMETABLE);
    _glcutDll_entrypoint_0();
    _glcutDll_entrypoint_7(dest);
    _glcutDll_entrypoint_10(map);
    _glcutDll_entrypoint_22(0x72);
    _glcutDll_entrypoint_16();
}

s32 func_808002D4_chtimetable(s32 map)
{
    return D_80800730_chtimetable[func_808000B0_chtimetable(map)].textId;
}

s32 func_80800308_chtimetable(void)
{
    s32 i;

    // BUG: 11 passes over 7 stations. Past the table the N64 reads data that names no flag.
#ifdef AVOID_UB
    for (i = 0; i < ARRLEN(D_80800730_chtimetable); i++) {
#else
    for (i = 0; i < 11; i++) {
#endif
        if (flag_getValue(D_80800730_chtimetable[i].flag)) {
            return D_80800730_chtimetable[i].map;
        }
    }
    return -1;
}

s32 func_80800364_chtimetable(Actor* this, s32 textId, s32 flags)
{
    s32 map;
    s32 current;

    flags |= 6;
    if (textId == 0) {
        if (flag_getValue(FLAG_095_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED)) {
            map = func_80800308_chtimetable();
            current = map_getCurrent();
            if (map == current) {
                textId = 0xCF4;
            } else {
                textId = func_808002D4_chtimetable(map);
            }
        } else {
            textId = 0xCF3;
        }
    }
    _subaddiedialog_entrypoint_11(this->unk0, textId, flags, this->position, ZOOMBOX_SPRITE_42_OLD_KING_COAL);
    this->unk74_30 = TRUE;
    return TRUE;
}

void func_80800404_chtimetable(Actor* this)
{
    f32 point[3];
    f32 min[3];
    f32 max[3];

    if (!this->unk74_30) {
        func_8010D254(point);
        ml_vec3f_assign_value(min, -500.0f, 0.0f, -700.0f);
        ml_vec3f_assign_value(max, 0.0f, 1500.0f, 700.0f);
        ml_vec3f_add(min, TIMETABLE_DATA(this)->unk10);
        ml_vec3f_add(max, TIMETABLE_DATA(this)->unk10);
        if (ml_vec3f_inside_box_vec3f(min, max, point)) {
            if (!this->unk64_20) {
                func_80800364_chtimetable(this, ASSET_D07_DIALOG_TRAIN_STATION_TRACK_WARNING, 1);
                this->unk64_20 = TRUE;
            }
        } else {
            this->unk64_20 = FALSE;
        }
        ml_vec3f_assign_value(min, 0.0f, 0.0f, -700.0f);
        ml_vec3f_assign_value(max, 500.0f, 1500.0f, 700.0f);
        ml_vec3f_add(min, TIMETABLE_DATA(this)->unk0);
        ml_vec3f_add(max, TIMETABLE_DATA(this)->unk0);
        if (ml_vec3f_inside_box_vec3f(min, max, point)) {
            if (!this->unk64_19) {
                func_80800364_chtimetable(this, ASSET_D07_DIALOG_TRAIN_STATION_TRACK_WARNING, 1);
                this->unk64_19 = TRUE;
            }
        } else {
            this->unk64_19 = FALSE;
        }
    }
    if (this->unk70_10 == 1 && _subaddiedialog_entrypoint_5(this->position, 0xFA, 0x3C, 0)) {
        func_80800364_chtimetable(this, 0, 9);
    }
}

s32 func_808005B8_chtimetable(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            this->unk74_30 = FALSE;
            switch (((s16*)&arg2)[0]) {
                case ASSET_D06_DIALOG_OLD_KING_COAL_PICK_UP_QUESTION:
                    if (((s16*)&arg2)[1] == 1) {
                        func_8080025C_chtimetable(this, func_80800308_chtimetable(), map_getCurrent());
                    }
                    break;

                case ASSET_CF5_DIALOG_OLD_KING_COAL_TIMETABLE_TRAIN_PARKED_IN_GGM:
                case ASSET_CF6_DIALOG_OLD_KING_COAL_TIMETABLE_TRAIN_PARKED_IN_WW:
                case ASSET_CF7_DIALOG_OLD_KING_COAL_TIMETABLE_TRAIN_PARKED_IN_GI:
                case ASSET_CF8_DIALOG_OLD_KING_COAL_TIMETABLE_TRAIN_PARKED_IN_TDL:
                case ASSET_CF9_DIALOG_OLD_KING_COAL_TIMETABLE_TRAIN_PARKED_IN_HFP_LAVA:
                case ASSET_CFA_DIALOG_OLD_KING_COAL_TIMETABLE_TRAIN_PARKED_IN_HFP_ICY:
                case ASSET_CFB_DIALOG_OLD_KING_COAL_TIMETABLE_TRAIN_PARKED_IN_IOH:
                    if (func_8080016C_chtimetable(this, func_80800308_chtimetable(), map_getCurrent())) {
                        func_80800364_chtimetable(this, ASSET_D06_DIALOG_OLD_KING_COAL_PICK_UP_QUESTION, 0x48);
                        break;
                    }
                case ASSET_CF4_DIALOG_OLD_KING_COAL_TIMETABLE_TRAIN_HERE:
                    func_800C0850();
                    break;
            }
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808007BC_chtimetable, this->scale);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chtimetable_entrypoint_0(void)
{
    return &D_808007CC_chtimetable;
}
