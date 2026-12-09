#include "ch/silo.h"

#define SILO_DATA(a) ((SiloData*)(a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} SiloData;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
} SiloEntry;

s32 func_808004C0_chsilo(Actor* arg0, s32 state);

void func_80800B80_chsilo(Actor* arg0);
void func_808011C8_chsilo(Actor* arg0, GraphicsBuffers* arg1);
void func_808009E8_chsilo(Actor* arg0);
s32 func_80801080_chsilo(Actor* arg0, s32 msg, s32 arg2);

s16 D_808012C0_chsilo[8] = {19, SFX_51C_UNKNOWN, 10, 204, 22, 28000, 0, 0};
s16 D_808012D0_chsilo[8] = {19, SFX_5B9_MACHINE_MOVE_LOOP, 14, 243, 268, 25, 0, 0};
s16 D_808012E0_chsilo[6] = {19, SFX_4C7_HEAVYDOOR_SLAM, 22, 20000, 0, 0};
SiloEntry D_808012EC_chsilo[7] = {
    {ROM_HIDDEN(0x61A0CC0, MAP_142_JV_JINJO_VILLAGE), 4, ZOOMBOX_SPRITE_AE_KING_JINGALING},
    {ROM_HIDDEN(0x5400B74, MAP_14F_IOH_WOODED_HOLLOW), 6, ZOOMBOX_SPRITE_97_JIGGYWIGGY},
    {ROM_HIDDEN(0x5400290, MAP_152_IOH_PLATEAU), 5, ZOOMBOX_SPRITE_9B_HONEY_B},
    {ROM_HIDDEN(0x6E40A68, MAP_154_IOH_PINE_GROVE), 5, ZOOMBOX_SPRITE_40_WUMBA},
    {ROM_HIDDEN(0x5400C68, MAP_155_IOH_CLIFF_TOP), 7, ZOOMBOX_SPRITE_10_MUMBO},
    {ROM_HIDDEN(0x5400CC8, MAP_15A_IOH_WASTELAND), 4, ZOOMBOX_SPRITE_65_SCROTTY},
    {ROM_HIDDEN(0x5400004, MAP_15C_IOH_QUAGMIRE), 4, ZOOMBOX_SPRITE_22_GRUNTY},
};
ActorAnimation D_80801324_chsilo[12] = {
    {0.0f, 0, 0},
    {0.0f, ASSET_4AA_ANIM_SILO_OPEN, 68},
    {1.7f, ASSET_4AA_ANIM_SILO_OPEN, 10},
    {1.7f, ASSET_4AA_ANIM_SILO_OPEN, 132},
    {1.7f, ASSET_4AA_ANIM_SILO_OPEN, 132},
    {1.7f, ASSET_4AA_ANIM_SILO_OPEN, 132},
    {1.6f, ASSET_4AA_ANIM_SILO_OPEN, 18},
    {1.7f, ASSET_4AA_ANIM_SILO_OPEN, 132},
    {1.7f, ASSET_4AA_ANIM_SILO_OPEN, 10},
    {1.7f, ASSET_4AA_ANIM_SILO_OPEN, 10},
    {1.6f, ASSET_4AA_ANIM_SILO_OPEN, 18},
    {1.7f, ASSET_4AA_ANIM_SILO_OPEN, 132},
};
ActorData D_80801384_chsilo = {MARKER_0B9_SILO, PROP_19D_SILO, ASSET_917_MODEL_WARP_SILO, 1, D_80801324_chsilo, func_80800B80_chsilo, func_80105834, func_808011C8_chsilo,
    0x5DC, 0, 0.0f, 0, 0, {{10, 2148}}, func_808009E8_chsilo, func_80108ED0, 0, 0,
    NULL, actor_new, {{-32768, 8194}}, func_80801080_chsilo, NULL};

s32 func_80800000_chsilo(s32 index)
{
#if ANTI_TAMPER
    s32 value;
    u32 word;
    u32 lo;
    u32 hi;

    value = D_808012EC_chsilo[index].unk0;
    lo = (value & 0xFFFF) + 0xB0000000;
    hi = (value & 0xFFFF0000) >> 0x10;
    if (lo & 2) {
        lo = (lo >> 2) << 2;
        rom_read_word(lo, &word);
        value = (word & 0xFFFF0000) >> 0x10;
    } else {
        rom_read_word(lo, &word);
        value = word & 0xFFFF;
    }
    if (hi != 0) {
        hi += 0xB0000000;
        if (hi & 2) {
            hi = (hi >> 2) << 2;
            rom_read_word(hi, &word);
            value += (word & 0xFFFF0000) >> 0x10;
        } else {
            rom_read_word(hi, &word);
            value += word & 0xFFFF;
        }
    }
    return value + 0xA0;
#else
    return D_808012EC_chsilo[index].unk0;
#endif
}

void func_80800104_chsilo(Actor* arg0, s32 textId, s32 arg2)
{
    if (!arg0->unk74_30) {
        arg2 |= 6;
        _subaddiedialog_entrypoint_11(arg0->unk0, textId, arg2, arg0->position, ZOOMBOX_SPRITE_6F_JAMJARS);
        arg0->unk74_30 = TRUE;
    }
}

s32 func_8080015C_chsilo(Actor* arg0, s32 index)
{
    if (index == arg0->unk6C_0) {
        return FALSE;
    }
    if (!flag_getValue(index - 1 + FLAG_32D_JV_SILO_ACTIVE)) {
        return FALSE;
    }
    return TRUE;
}

s32 func_808001A8_chsilo(Actor* arg0)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 1; i < 8; i++) {
        if (func_8080015C_chsilo(arg0, i)) {
            count++;
        }
    }
    return count;
}

void func_80800210_chsilo(Actor* arg0, NewOptionMenu* arg1)
{
    _gcnewoption_entrypoint_32(arg1, ZOOMBOX_SPRITE_6F_JAMJARS);
}

void func_80800238_chsilo(Actor* arg0, NewOptionMenu* arg1)
{
    s32 i;
    s32 n;

    n = 0;
    for (i = 1; i < 8; i++) {
        if (func_8080015C_chsilo(arg0, i)) {
            _gcnewoption_entrypoint_12(arg1, n, i + 9);
            _gcnewoption_entrypoint_31(arg1, n, D_808012EC_chsilo[i - 1].unk6);
            n++;
        }
    }
}

void func_808002E8_chsilo(Actor* arg0, s32 arg1)
{
    s32 i;
    s32 n;

    n = 0;
    for (i = 1; i < 8; i++) {
        if (func_8080015C_chsilo(arg0, i)) {
            if (n == arg1) {
                arg0->unk58 = i;
                return;
            }
            n++;
        }
    }
}

void func_80800378_chsilo(Actor* arg0)
{
    func_800903D0(SILO_DATA(arg0)->unk0);
}

void func_80800398_chsilo(Actor* arg0, s32 arg1)
{
    if (arg1) {
        if (!arg0->unk74_29) {
            func_800F4CEC(character_getActiveIndex(), 0x33);
            arg0->unk74_29 = TRUE;
        }
    } else {
        if (arg0->unk74_29) {
            func_800F4CC0(character_getActiveIndex());
            arg0->unk74_29 = FALSE;
        }
    }
}

s32 func_80800420_chsilo(Actor* arg0, s32 arg1)
{
    if (arg1) {
        if (!arg0->unk64_19) {
            if (func_800F7B9C(character_getActiveIndex(), 0x8B) != 2) {
                return FALSE;
            }
            arg0->unk64_19 = TRUE;
        }
    } else {
        if (arg0->unk64_19) {
            func_800F7B9C(character_getActiveIndex(), 0x90);
            arg0->unk64_19 = FALSE;
        }
    }
    return TRUE;
}

s32 func_808004C0_chsilo(Actor* arg0, s32 state)
{
    s32 player;
    s32 count;
    NewOptionMenu* option;

    switch (arg0->unk70_10) {
        case 1:
            _subaddieDll_entrypoint_4(arg0, 1);
            break;

        case 2:
            flag_setValueTrue(arg0->unk6C_0 - 1 + FLAG_32D_JV_SILO_ACTIVE);
            arg0->unk64_20 = TRUE;
            SILO_DATA(arg0)->unkC = 5.0f;
            break;

        case 6:
            SILO_DATA(arg0)->unkC = 0.5f;
            break;

        case 5:
            _gcnewoption_entrypoint_6(arg0, 0);
            func_80090708(0);
            func_8010A828(arg0, 2);
            break;

        case 8:
            func_80800420_chsilo(arg0, FALSE);
            break;

        case 11:
            _plcamera_entrypoint_3(character_getActiveIndex(), 1);
            break;
    }
    func_80102424(arg0, state);
    switch (arg0->unk70_10) {
        case 1:
            _subaddieDll_entrypoint_4(arg0, 0);
            break;

        case 2:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012C0_chsilo);
            break;

        case 6:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012C0_chsilo);
            break;

        case 4:
            player = character_getActiveIndex();
            func_800F82D4(player, 1);
            _plcamera_entrypoint_3(player, 0);
            func_80800398_chsilo(arg0, TRUE);
            activePlayer_getCoords(SILO_DATA(arg0)->unk10);
            break;

        case 5:
            count = func_808001A8_chsilo(arg0);
            _gcnewoption_entrypoint_4(arg0, 0, &_gcnewoption_entrypoint_35, 0, ASSET_184F_DIALOG_IOH_SILO_DESTINATION_MENU);
            option = actor_getAdditionalMem(arg0, 0);
            _gcnewoption_entrypoint_8(option, (count > 5) ? 5 : count);
            _gcnewoption_entrypoint_9(option, count);
            _gcnewoption_entrypoint_10(option, 0);
            func_80800210_chsilo(arg0, option);
            _gcnewoption_entrypoint_14(option, 0, 1, 3, 4.0f);
            _gcnewoption_entrypoint_40(option, 0x41, 0x22, 0x20, 0.8f, 1.0f);
            _gcnewoption_entrypoint_42(option, 0.1f);
            _gcnewoption_entrypoint_11(option);
            func_8010A828(arg0, 0xA);
            break;

        case 10:
            func_80090708(2);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012C0_chsilo);
            break;

        case 8:
            func_800C964C(0x10);
            func_80800420_chsilo(arg0, TRUE);
            func_80800398_chsilo(arg0, TRUE);
            ml_vec3f_copy(SILO_DATA(arg0)->unk10, arg0->position);
            SILO_DATA(arg0)->unk10[1] -= 150.0f;
            func_800907C0(SILO_DATA(arg0)->unk10);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012C0_chsilo);
            break;

        case 11:
            func_80800398_chsilo(arg0, TRUE);
            func_80800420_chsilo(arg0, TRUE);
            ml_vec3f_copy(SILO_DATA(arg0)->unk10, arg0->position);
            SILO_DATA(arg0)->unk10[1] -= 150.0f;
            func_800907C0(SILO_DATA(arg0)->unk10);
            break;

        case 9:
            func_80800398_chsilo(arg0, FALSE);
            SILO_DATA(arg0)->unk10[1] = arg0->position[1] - 25.0f;
            func_800907C0(SILO_DATA(arg0)->unk10);
            func_80800378_chsilo(arg0);
            break;
    }
    return TRUE;
}

void func_8080087C_chsilo(Actor* arg0)
{
    Prop* prop;

    prop = _gccubesearch_entrypoint_1(PROP_309_SILO_EXIT_POINT, arg0->position);
    arg0->unk6C_0 = arg0->unk74_7 - 0x32;
    arg0->scale = 1.0f;
    if (prop == NULL) {
        ml_vec3f_copy(SILO_DATA(arg0)->unk0, arg0->position);
        ml_translateAngleDist(SILO_DATA(arg0)->unk0, arg0->rotation[1] - 90.0f, 200.0f);
    } else {
        _gspropctrl_entrypoint_11(prop, SILO_DATA(arg0)->unk0);
    }
    func_8010A828(arg0, 2);
    if (flag_getValue(arg0->unk6C_0 - 1 + FLAG_32D_JV_SILO_ACTIVE)) {
        arg0->unk64_20 = TRUE;
        if (flag_getAndSetValue(FLAG2_6BF_SILO_TRAVEL_ARRIVING, 0) && func_8010CB0C(arg0->position, arg0->scale * 55.0f, arg0->scale * 500.0f, arg0->scale * -50.0f)) {
            func_808004C0_chsilo(arg0, 8);
        } else {
            func_808004C0_chsilo(arg0, 1);
        }
    } else {
        func_808004C0_chsilo(arg0, 1);
    }
}

void func_808009E8_chsilo(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 0)) {
        _gcnewoption_entrypoint_6(arg0, 0);
    }
    switch (arg0->unk70_10) {
        case 10:
            func_80800398_chsilo(arg0, FALSE);
            break;
    }
}

void func_80800A40_chsilo(Actor* arg0)
{
    s32 isBk;

    isBk = activePlayer_includedInTransformMask(ALLOW_BK);
    if (func_8010CAC0(arg0->position, 500) && isBk && SILO_DATA(arg0)->unkC <= 0.0f) {
        switch (arg0->unk70_10) {
            case 2:
            case 3:
            case 7:
                break;

            default:
                if (!flag_getAndSetValue(FLAG_334_DIALOG_SILO, 1)) {
                    func_80800104_chsilo(arg0, ASSET_DA6_DIALOG_JAMJARS_IOH_SILO_MEET, 8);
                }
                if (arg0->unk6C_0) {
                    func_808004C0_chsilo(arg0, 2);
                }
                break;
        }
    } else if (SILO_DATA(arg0)->unkC <= 0.0f || !isBk) {
        switch (arg0->unk70_10) {
            case 1:
            case 6:
                break;

            default:
                func_808004C0_chsilo(arg0, 6);
                break;
        }
    } else {
        SILO_DATA(arg0)->unkC -= time_getDelta();
    }
}

void func_80800B80_chsilo(Actor* arg0)
{
    f32 dt;

    dt = time_getDelta();
    if (!arg0->unk6C_0) {
        return;
    }
    switch (arg0->unk70_10) {
        case 1:
            func_8008FB58(arg0->position, arg0->scale * 30.0f, arg0->scale * 60.0f);
            func_80800A40_chsilo(arg0);
            break;

        case 2:
            func_8008FB58(arg0->position, arg0->scale * 30.0f, arg0->scale * 60.0f);
            if (func_80101DDC(arg0)) {
                func_808004C0_chsilo(arg0, 3);
            }
            break;

        case 3:
            if (func_8010CB0C(arg0->position, arg0->scale * 55.0f, arg0->scale * 45.0f, arg0->scale * -50.0f) && func_8008FA2C(1, 0)) {
                if (func_808001A8_chsilo(arg0) > 0) {
                    if (func_80800420_chsilo(arg0, TRUE)) {
                        func_808004C0_chsilo(arg0, 4);
                    }
                } else {
                    func_80800104_chsilo(arg0, ASSET_DA8_DIALOG_JAMJARS_IOH_SILO_NEED_ANOTHER_OPEN, 0);
                    func_80800378_chsilo(arg0);
                    func_808004C0_chsilo(arg0, 7);
                }
            } else {
                func_80800A40_chsilo(arg0);
            }
            break;

        case 4:
            SILO_DATA(arg0)->unk10[0] += (arg0->position[0] - SILO_DATA(arg0)->unk10[0]) * 0.2f;
            SILO_DATA(arg0)->unk10[2] += (arg0->position[2] - SILO_DATA(arg0)->unk10[2]) * 0.2f;
            if (SILO_DATA(arg0)->unk10[1] < arg0->position[1] - 150.0f) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012E0_chsilo);
                func_808004C0_chsilo(arg0, 5);
            } else {
                SILO_DATA(arg0)->unk10[1] -= 300.0f * dt;
                func_800907C0(SILO_DATA(arg0)->unk10);
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808012D0_chsilo);
            }
            break;

        case 5:
            _gcnewoption_entrypoint_0(actor_getAdditionalMem(arg0, 0));
            break;

        case 11:
            if (arg0->position[1] < SILO_DATA(arg0)->unk10[1]) {
                func_80800398_chsilo(arg0, FALSE);
                func_80800420_chsilo(arg0, FALSE);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012E0_chsilo);
                func_80800378_chsilo(arg0);
                func_808004C0_chsilo(arg0, 7);
            } else {
                SILO_DATA(arg0)->unk10[1] += 300.0f * dt;
                func_800907C0(SILO_DATA(arg0)->unk10);
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808012D0_chsilo);
            }
            break;

        case 10:
            if (func_80101DDC(arg0)) {
                flag_setValueTrue(FLAG2_6BF_SILO_TRAVEL_ARRIVING);
                game_setMapTransitionWithStyle(1, 0x11);
                _gcgoto_entrypoint_1(func_80800000_chsilo((s32)arg0->unk58 - 1), D_808012EC_chsilo[(s32)arg0->unk58 - 1].unk4);
            }
            break;

        case 6:
            func_8008FB58(arg0->position, arg0->scale * 30.0f, arg0->scale * 60.0f);
            func_80800A40_chsilo(arg0);
            if (func_80101DDC(arg0)) {
                func_808004C0_chsilo(arg0, 1);
            }
            break;

        case 8:
            if (func_80101E14(arg0, 0.4f)) {
                func_808004C0_chsilo(arg0, 9);
            }
            break;

        case 9:
            if (!func_8010CAC0(arg0->position, arg0->scale * 150.0f)) {
                func_808004C0_chsilo(arg0, 3);
            }
            break;

        case 7:
            if (!func_8010CB0C(arg0->position, arg0->scale * 55.0f, arg0->scale * 500.0f, arg0->scale * -50.0f)) {
                func_808004C0_chsilo(arg0, 3);
            }
            break;
    }
    if (activePlayer_includedInTransformMask(ALLOW_CLOCKWORK) && func_8010CAC0(arg0->position, arg0->scale * 60.0f)) {
        func_800904C8(0x1F);
    }
}

s32 func_80801080_chsilo(Actor* arg0, s32 msg, s32 arg2)
{
    NewOptionMenu* option;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            if (arg0->unk6C_0) {
                func_808004C0_chsilo(arg0, 2);
            }
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            if (arg0->unk64_20) {
                modelRender_setAppendageVisibility(3, 2);
            } else {
                modelRender_setAppendageVisibility(3, 1);
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_8080087C_chsilo(arg0);
            break;

        case EVENT_20_OPTION_MENU_CALLBACK:
            option = event_getPointer();
            switch (((s16*)&arg2)[1]) {
                case 3:
                    func_808002E8_chsilo(arg0, ((s16*)&arg2)[0]);
                    func_808004C0_chsilo(arg0, 10);
                    break;

                case 0:
                    func_80800238_chsilo(arg0, option);
                    break;

                case 2:
                    func_808004C0_chsilo(arg0, 11);
                    break;
            }
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            arg0->unk74_30 = FALSE;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808011C8_chsilo(Actor* arg0, GraphicsBuffers* arg1)
{
    NewOptionMenu* option;

    if (func_800EB854() == 3) {
        option = actor_getAdditionalMem(arg0, 0);
        if (option != NULL) {
            _gcnewoption_entrypoint_1(option, arg1);
        }
    } else {
        actor_drawWithPreDrawEvent(arg0, arg1);
    }
}

ActorData* chsilo_entrypoint_0(void)
{
    return &D_80801384_chsilo;
}
