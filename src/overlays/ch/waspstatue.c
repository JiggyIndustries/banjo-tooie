#include "ch/waspstatue.h"

void func_80800134_chwaspstatue(Actor* this, s32 state);

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_8080003C_chwaspstatue(Actor* this);
void func_80800000_chwaspstatue(Actor* this);
s32 func_80800350_chwaspstatue(Actor* this, s32 msg, s32 arg2);
void func_80800544_chwaspstatue(Actor* this);

ActorData D_80800740_chwaspstatue = {MARKER_352_CCL_ZUBBA_STATUE, PROP_40F_CCL_ZUBBA_STATUE, ASSET_8D0_MODEL_CCL_ZUBBA_STATUE, 1, NULL, func_8080003C_chwaspstatue, func_80105834, actor_drawWithPreDrawEvent,
    0x3E8, 0x36B0, 0.0f, 0, 0, {{0, 1024}}, NULL, func_80108ED0, 0, 0, func_80800000_chwaspstatue,
    actor_new, {{-32768, 9216}}, func_80800350_chwaspstatue, NULL};
ActorData D_80800788_chwaspstatue = {MARKER_355_CCL_ZUBBAS_NEST_DOOR, PROP_411_CCL_ZUBBAS_NEST_DOOR, ASSET_8D1_MODEL_CCL_ZUBBAS_NEST_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800544_chwaspstatue,
    actor_new, {{-32768, 9218}}, _chdoor_eventHandler, NULL};

void func_80800000_chwaspstatue(Actor* this)
{
    func_80800134_chwaspstatue(this, flag_getValue(FLAG_35A_CCL_ZUBBAS_NEST_OPEN) ? 6 : 1);
}

void func_8080003C_chwaspstatue(Actor* this)
{
    switch (this->unk70_10) {
        case 1:
            break;

        case 2:
            if (timer_reachedValueInc(&this->unk58, 2.0f) && flag_getValue(FLAG2_6D8_CCL_ZUBBA_STATUE_FIRST_HIT_CUTSCENE)) {
                func_80800134_chwaspstatue(this, 3);
            }
            func_800D2498(0xFF, this->unk6C_0, 0);
            break;

        case 3:
            func_800D2498(0xFF, this->unk6C_0, 0);
            break;

        case 4:
            if (timer_reachedZero_dupe(&this->unk58)) {
                func_80800134_chwaspstatue(this, 1);
            }
            break;

        case 5:
            func_80800134_chwaspstatue(this, 6);
            break;

        case 6:
            break;
    }
    func_8010C93C(this, this->position, 0.75f);
}

void func_80800134_chwaspstatue(Actor* this, s32 state)
{
    switch (state) {
        case 1:
            _subaddieDll_entrypoint_4(this, 0);
            break;

        case 2:
            _subaddieDll_entrypoint_4(this, 1);
            func_800CE8D8(0, 10.0f, 10);
            func_800CE928(0, _chwaspstatue_entrypoint_0, this->unk0);
            this->unk6C_0 = 0x14;
            this->unk58 = 0.0f;
            if (!flag_getValue(FLAG2_6D8_CCL_ZUBBA_STATUE_FIRST_HIT_CUTSCENE)) {
                _capod_entrypoint_13(this->unk0, this->unk0, 0x15, 0x810);
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_1416_DIALOG_ZUBBA_STATUE_FIRST_HIT, 0xF, this->position, ZOOMBOX_SPRITE_6D_ZUBBA_STATUE);
            } else {
                func_800CE88C(0, 1);
            }
            break;

        case 3:
            if (!flag_getValue(FLAG2_6D8_CCL_ZUBBA_STATUE_FIRST_HIT_CUTSCENE)) {
                func_800CE88C(0, 1);
            }
            this->unk58 = 2.0f;
            break;

        case 4:
            if (!flag_getValue(FLAG2_6D9_DIALOG_CCL_ZUBBA_STATUE_TIME_UP)) {
                flag_setValueTrue(FLAG2_6D9_DIALOG_CCL_ZUBBA_STATUE_TIME_UP);
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_1419_DIALOG_ZUBBA_STATUE_TIME_UP, 0xF, this->position, ZOOMBOX_SPRITE_6D_ZUBBA_STATUE);
                _capod_entrypoint_13(this->unk0, this->unk0, 0x1B, 0x810);
            }
            comusic_playTrack(0x19);
            this->unk58 = 2.0f;
            break;

        case 5:
            comusic_playTrack(0x10);
            func_800D2498(0xFF, 0, 0);
            _subaddiedialog_entrypoint_11(this->unk0, ASSET_1418_DIALOG_ZUBBA_STATUE_NEST_OPEN, 0xF, this->position, ZOOMBOX_SPRITE_6D_ZUBBA_STATUE);
            event_sendToActorsOfType(PROP_411_CCL_ZUBBAS_NEST_DOOR, EVENT_07_ACTIVATE, 0);
            flag_setValueTrue(FLAG_35A_CCL_ZUBBAS_NEST_OPEN);
            this->unk58 = 2.0f;
            func_800CE88C(0, 0);
            break;

        case 6:
            _subaddieDll_entrypoint_4(this, 0);
            this->unk58 = 2.0f;
            break;
    }
    func_80101FDC(this, state);
}

s32 func_80800350_chwaspstatue(Actor* this, s32 msg, s32 arg2)
{
    s32 state;

    switch (msg) {
        case EVENT_3F_ACTOR_HIT:
            if (!flag_getValue(FLAG2_6DA_DIALOG_CCL_ZUBBA_STATUE_ONLY_BEES_ENTER)) {
                flag_setValueTrue(FLAG2_6DA_DIALOG_CCL_ZUBBA_STATUE_ONLY_BEES_ENTER);
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_1417_DIALOG_ZUBBA_STATUE_ONLY_BEES_ENTER, 0xF, this->position, ZOOMBOX_SPRITE_6D_ZUBBA_STATUE);
            }
            return TRUE;

        case EVENT_40_ACTOR_KILLED:
            state = this->unk70_10;
            if (state == 1) {
                func_80800134_chwaspstatue(this, 2);
                func_800FC660(0xE);
                return TRUE;
            }
            if (state == 3) {
                this->unk6C_0--;
                if (this->unk6C_0 == 0) {
                    func_80800134_chwaspstatue(this, 5);
                }
                func_800FC660(0xE);
            }
            return TRUE;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x15) {
                func_80800134_chwaspstatue(this, 3);
                flag_setValueTrue(FLAG2_6D8_CCL_ZUBBA_STATUE_FIRST_HIT_CUTSCENE);
            }
            return 3;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(this);
            func_800DF6BC(ml_map_f(this->unk58, 0.0f, 2.0f, 0, 255.0f), 0xFF);
            return TRUE;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            if (((s16*)&arg2)[0] == ASSET_1416_DIALOG_ZUBBA_STATUE_FIRST_HIT) {
                if (((s16*)&arg2)[1] != 0) {
                    return 0x14;
                }
                return 0xA;
            }
            return FALSE;
    }
    return FALSE;
}

void chwaspstatue_entrypoint_0(s32 arg0, Unk80132ED0* marker)
{
    func_80800134_chwaspstatue(actorList_getFromMarker(marker), 4);
}

ActorData* chwaspstatue_entrypoint_1(void)
{
    return &D_80800740_chwaspstatue;
}
void func_80800544_chwaspstatue(Actor* this)
{
    s32 open;

    open = character_includedInTransformMask(character_getActiveIndex(), ALLOW_BEE) && flag_getValue(FLAG_35A_CCL_ZUBBAS_NEST_OPEN);
    flag_setValue(FLAG3_9FD_CCL_ZUBBAS_NEST_DOOR_OPEN, open);
    _chdoormake_entrypoint_3(this, this->rotation[1], this->rotation[0] + 90.0f, this->scale * 346.0f, 0x83, FLAG3_9FD_CCL_ZUBBAS_NEST_DOOR_OPEN);
    _chdoormake_entrypoint_5(this, 2.0f);
    _chdoormake_entrypoint_6(this, 0.5f);
    _chdoormake_entrypoint_8(this, 5);
    _chdoormake_entrypoint_9(this, 0, 0x1D, 0x810);
    _chdoormake_entrypoint_10(this, 0, 0x3DF);
}

ActorData* chwaspstatue_entrypoint_2(void)
{
    return &D_80800788_chwaspstatue;
}
