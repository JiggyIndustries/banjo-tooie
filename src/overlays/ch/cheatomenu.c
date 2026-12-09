#include "ch/cheatomenu.h"

void func_80800194_chcheatomenu(Actor* arg0, NewOptionMenu* arg1, s32 arg2, s32 arg3);
void func_80800364_chcheatomenu(Actor* arg0, NewOptionMenu* arg1);
void func_80800428_chcheatomenu(Actor* arg0, NewOptionMenu* arg1);
void func_8080052C_chcheatomenu(Actor* arg0, NewOptionMenu* arg1, s32 arg2, s32 arg3);
void func_8080058C_chcheatomenu(Actor* arg0);
void func_80800668_chcheatomenu(Actor* arg0);
void func_80800720_chcheatomenu(Actor* arg0);
void func_808007B8_chcheatomenu(Actor* arg0);
s32 func_80800800_chcheatomenu(void);

void func_80800014_chcheatomenu(Actor* arg0);
void func_80800150_chcheatomenu(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chcheatomenu(Actor *arg0);
s32 func_808000D4_chcheatomenu(Actor* arg0, s32 msg, s32 arg2);

f32 D_80800880_chcheatomenu[4] = {2.5e+02f, 1.6e+02f, 6e+01f, 6e+01f};
f32 D_80800890_chcheatomenu[3] = {1.65e+03f, 0.0f, 0.0f};
ActorData D_8080089C_chcheatomenu = {MARKER_221_CHEATO_MENU, PROP_18A_CHEATO_MENU, 0xFFFF, 1, NULL, func_80800014_chcheatomenu, func_80105834, func_80800150_chcheatomenu,
    0, 0, 0.0f, 0, 0, {{64, 0}}, NULL, NULL, 0, 0, func_8080000C_chcheatomenu, actor_new,
    {{-32768, 1026}}, func_808000D4_chcheatomenu, NULL};

ActorData* chcheatomenu_entrypoint_0(void)
{
    return &D_8080089C_chcheatomenu;
}

void func_8080000C_chcheatomenu(Actor *arg0)
{
}

void func_80800014_chcheatomenu(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            func_8080058C_chcheatomenu(arg0);
            break;

        case 3:
            func_80800668_chcheatomenu(arg0);
            func_80800720_chcheatomenu(arg0);
            break;

        case 4:
            _gcnewoption_entrypoint_0(actor_getAdditionalMem(arg0, 0));
            break;

        case 5:
            _gcnewoption_entrypoint_6(arg0, 0);
            func_808007B8_chcheatomenu(arg0);
            func_80090708(0);
            func_80101FDC(arg0, 1);
            break;
    }
}

s32 func_808000D4_chcheatomenu(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80101FDC(arg0, 1);
            func_808007B8_chcheatomenu(arg0);
            break;

        case EVENT_20_OPTION_MENU_CALLBACK:
            func_8080052C_chcheatomenu(arg0, event_getPointer(), ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800150_chcheatomenu(Actor* arg0, GraphicsBuffers* arg1)
{
    if (arg0->unk70_10 == 4) {
        _gcnewoption_entrypoint_1(actor_getAdditionalMem(arg0, 0), arg1);
    }
}

void func_80800194_chcheatomenu(Actor* arg0, NewOptionMenu* arg1, s32 arg2, s32 arg3)
{
    s32 cheat;
    s32 i;
    s32 index;

    i = 0;
    for (cheat = 1; cheat < 13; cheat++) {
        if (cheat_isAvailable(cheat) || cheat_isTypeable(cheat)) {
            if (i == arg2) {
                break;
            }
            i++;
        }
    }
    index = cheat - 1;
    if (_gcnewoption_entrypoint_17(arg1, arg2)) {
        s16 color[3] = {0, 255, 0};
        _gcnewoption_entrypoint_13(arg1, arg2, color);
        _gcnewoption_entrypoint_12(arg1, arg2, index * 3 + 4);
        cheat_setActive(index + 1, 1);
    } else if (_gcnewoption_entrypoint_18(arg1, arg2)) {
        s16 color[3] = {255, 0, 0};
        _gcnewoption_entrypoint_13(arg1, arg2, color);
        _gcnewoption_entrypoint_12(arg1, arg2, index * 3 + 5);
        cheat_setActive(index + 1, 0);
    } else if (_gcnewoption_entrypoint_19(arg1, arg2)) {
        s16 color[3] = {255, 255, 255};
        _gcnewoption_entrypoint_13(arg1, arg2, color);
        _gcnewoption_entrypoint_12(arg1, arg2, index * 3 + 6);
    }
    if (arg3) {
        cheat_applyItemMaxCounts(1);
    }
}

void func_80800364_chcheatomenu(Actor* arg0, NewOptionMenu* arg1)
{
    s32 count;
    s32 i;

    count = ml_min_i(5, func_80800800_chcheatomenu());
    _gcnewoption_entrypoint_14(arg1, 0, 1, 3, 4.0f);
    _gcnewoption_entrypoint_40(arg1, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_32(arg1, ZOOMBOX_SPRITE_37_CHEATO);
    for (i = 0; i < count; i++) {
        _gcnewoption_entrypoint_31(arg1, i, ZOOMBOX_SPRITE_37_CHEATO);
    }
}

void func_80800428_chcheatomenu(Actor* arg0, NewOptionMenu* arg1)
{
    s32 i;
    s32 cheat;

    i = 0;
    for (cheat = 1; cheat < 13; cheat++) {
        _gcnewoption_entrypoint_31(arg1, i, cheat_getPortrait(cheat));
        if (cheat_isAvailable(cheat)) {
            if (cheat_isActive(cheat)) {
                _gcnewoption_entrypoint_21(arg1, i);
            } else {
                _gcnewoption_entrypoint_22(arg1, i);
            }
            func_80800194_chcheatomenu(arg0, arg1, i, 0);
            i++;
        } else if (cheat_isTypeable(cheat)) {
            _gcnewoption_entrypoint_23(arg1, i);
            func_80800194_chcheatomenu(arg0, arg1, i, 0);
            i++;
        }
    }
}

void func_8080052C_chcheatomenu(Actor* arg0, NewOptionMenu* arg1, s32 arg2, s32 arg3)
{
    switch (arg3) {
        case 1:
            func_80800194_chcheatomenu(arg0, arg1, arg2, 1);
            break;

        case 0:
            func_80800428_chcheatomenu(arg0, arg1);
            break;

        case 2:
            func_80101FDC(arg0, 5);
            break;
    }
}

void func_8080058C_chcheatomenu(Actor* arg0)
{
    s32 done;

    if (activePlayer_includedInTransformMask(0xFFFEFFFF)) {
        if (!flag_getValue(FLAG_0D3_DIALOG_CHEATO_CODE_CHAMBER_MENU)) {
            done = _subaddiedialog_entrypoint_2(arg0->position, 200, 50, 0);
        } else {
            done = _subaddiedialog_entrypoint_5(arg0->position, 200, 50, 0);
        }
        if (done) {
            flag_setValueTrue(FLAG_0D3_DIALOG_CHEATO_CODE_CHAMBER_MENU);
            if (!func_80800800_chcheatomenu()) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1149_DIALOG_CHEATO_MT_CODE_CHAMBER_MENU_NO_CHEATS, 0xF, arg0->position, ZOOMBOX_SPRITE_37_CHEATO);
                func_80101FDC(arg0, 2);
                func_80800720_chcheatomenu(arg0);
            } else {
                func_80101FDC(arg0, 3);
            }
        }
    }
}

void func_80800668_chcheatomenu(Actor* arg0)
{
    s32 pad[2];
    s32 count;
    NewOptionMenu* option;

    count = func_80800800_chcheatomenu();
    _gcnewoption_entrypoint_4(arg0, 0, &_gcnewoption_entrypoint_15, _gcnewoption_entrypoint_35, ASSET_1848_DIALOG_CODE_CHAMBER_CHEAT_MENU);
    option = actor_getAdditionalMem(arg0, 0);
    _gcnewoption_entrypoint_8(option, ml_min_i(5, count));
    _gcnewoption_entrypoint_9(option, count);
    _gcnewoption_entrypoint_10(option, 1);
    func_80800364_chcheatomenu(arg0, option);
    _gcnewoption_entrypoint_11(option);
    func_80101FDC(arg0, 4);
    func_80090708(2);
}

void func_80800720_chcheatomenu(Actor* arg0)
{
    if (arg0->unk6C_0 == 0) {
        _capod_entrypoint_2(arg0->unk0, 0x19, 0);
        _capod_entrypoint_8(1);
        _capod_entrypoint_9(0, D_80800880_chcheatomenu);
        _capod_entrypoint_10(0, D_80800890_chcheatomenu);
        _capod_entrypoint_11(0, arg0->rotation);
        _gcdialogcamera_entrypoint_8();
        _capod_entrypoint_7(3, 0);
        arg0->unk6C_0 = 1;
    }
}

void func_808007B8_chcheatomenu(Actor* arg0)
{
    if (arg0->unk6C_0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

s32 func_80800800_chcheatomenu(void)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 1; i < 13; i++) {
        if (cheat_isTypeable(i) || cheat_isAvailable(i)) {
            count++;
        }
    }
    return count;
}
