#include "ch/honeyb.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u32 unk18;
    /* 0x1C */ f32 unk1C;
} HoneybData;

#define HONEYB_DATA(a) ((HoneybData *) (a)->actorData)

typedef struct {
    /* 0x00 */ SubGame subgame;
    /* 0x18 */ BaddieItem item;
} HoneybMem;

void func_8080062C_chhoneyb(Actor*);
void func_80800680_chhoneyb(Actor*);
void func_80800744_chhoneyb(Actor* arg0, s32 arg1, s32 arg2);
s32 func_80800B2C_chhoneyb(Actor*);
s32 func_80800B58_chhoneyb(void);
s32 func_80800B78_chhoneyb(void);
s32 func_80800B98_chhoneyb(s32);
s32 func_80800BD8_chhoneyb(void);
s32 func_80800C0C_chhoneyb(void);

void func_808002AC_chhoneyb(Actor* arg0);
void func_80800240_chhoneyb(Actor* arg0);
void func_80800194_chhoneyb(Actor* arg0);
s32 func_80800968_chhoneyb(Actor* arg0, s32 arg1, s32 arg2);
void func_80800C58_chhoneyb(Actor* arg0);
void func_80800C34_chhoneyb(Actor* arg0);
s32 func_80800C78_chhoneyb(Actor* arg0, s32 arg1, s32 arg2);

ActorAnimation D_80800FF0_chhoneyb[6] = {
    {0.0f, 0, 0},
    {6.67f, ASSET_4AD_ANIM_HONEY_B_IDLE, 0},
    {6.67f, ASSET_4AD_ANIM_HONEY_B_IDLE, 0},
    {6.67f, ASSET_4AD_ANIM_HONEY_B_IDLE, 0},
    {6.67f, ASSET_4AD_ANIM_HONEY_B_IDLE, 0},
    {6.67f, ASSET_4AD_ANIM_HONEY_B_IDLE, 0},
};
ActorData D_80801020_chhoneyb = {MARKER_158_GENERIC, PROP_4B0_HONEY_B, ASSET_918_MODEL_HONEY_B, 1, D_80800FF0_chhoneyb, func_808002AC_chhoneyb, func_80102EC0,
    actor_draw, 0, 0, 1.4f, 0, 0, {{0, 288}}, func_80800240_chhoneyb, NULL, 0,
    0x2C, func_80800194_chhoneyb, actor_new, {{-32768, 9218}}, func_80800968_chhoneyb,
    NULL};
ActorData D_80801068_chhoneyb = {MARKER_158_GENERIC, PROP_4B8_HONEY_B_HONEYCOMB, ASSET_705_MODEL_HONEYCOMB_2, 1, NULL, func_80800C58_chhoneyb, func_80102EC0, actor_drawWithPreDrawEvent,
    0, 0, 1.6f, 0, 0, {{128, 0}}, NULL, NULL, 0, 0, func_80800C34_chhoneyb, actor_new,
    {{-32768, 9346}}, func_80800C78_chhoneyb, NULL};
f32 D_808010B0_chhoneyb[4] = {450.0f, 250.0f, 200.0f, 200.0f};
f32 D_808010C0_chhoneyb[4] = {4.5e+02f, 2.5e+02f, 2e+02f, 2e+02f};
s16 D_808010D0_chhoneyb[16] = {19, SFX_49B_HONEYCOMB_TALKING, 22, 5000, 14, 230, 281, 384, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chhoneyb_entrypoint_0(void) 
{
    return &D_80801020_chhoneyb;
}

ActorData* chhoneyb_entrypoint_1(void) 
{
    return &D_80801068_chhoneyb;
}

void func_80800018_chhoneyb(Actor* arg0, s32 arg1, s32 arg2)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, ZOOMBOX_SPRITE_9B_HONEY_B);
    func_80102424(arg0, 2);
}

void func_80800058_chhoneyb(Actor* arg0)
{
    s32 var_s0;

    HONEYB_DATA(arg0)->unk10 = 0;
    HONEYB_DATA(arg0)->unk14 = 0;
    var_s0 = func_80800B78_chhoneyb() + 1;

    while (_gcextra_entrypoint_1() >= var_s0)
    {
        if ((func_80800B58_chhoneyb() - (s32)HONEYB_DATA(arg0)->unk14) >= func_80800B98_chhoneyb(var_s0))
        {
            HONEYB_DATA(arg0)->unk10 = (HONEYB_DATA(arg0)->unk10 + 1);
            HONEYB_DATA(arg0)->unk14 = (func_80800B98_chhoneyb(var_s0) + arg0->actorData[5]);
        }
        var_s0 += 1;
    }

    _subaddieitem_entrypoint_1(&((HoneybMem*)actor_getAdditionalMem(arg0, 1))->item, HONEYB_DATA(arg0)->unk14);
}

void func_8080011C_chhoneyb(Actor* arg0)
{
    s32 temp_v0;

    func_80090708(2);
    func_80102424(arg0, 3);
    HONEYB_DATA(arg0)->unk1C = 1.0f;
    arg0->unk58 = 0.25f;
    temp_v0 = activePlayer_getMaxHealth();
    HONEYB_DATA(arg0)->unk18 = temp_v0;
    HONEYB_DATA(arg0)->unkC = HONEYB_DATA(arg0)->unk10 + temp_v0;
    arg0->unk74_30 = 0;
    comusic_playTrack(0xA);
}

void func_80800194_chhoneyb(Actor* arg0)
{
    MarkerRecord sp28;

    if (_subaddiemarker_entrypoint_0(arg0, PROP_1C1_SUBGAME_POINT_UNKNOWN, &sp28, 1) != 0)
    {
        ml_vec3f_copy(HONEYB_DATA(arg0)->unk0, sp28.position);
    }
    _subaddieitem_entrypoint_0(&((HoneybMem*)actor_getAdditionalMem(arg0, 1))->item, PROP_4B7_PICKUP_EMPTY_HONEYCOMB, 0x258, 3);
    func_80800058_chhoneyb(arg0);
    _susubgame_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 1), 0);
    _susubgame_entrypoint_12(actor_getAdditionalMem(arg0, 1), D_808010B0_chhoneyb);
    func_800A16BC(1);
}

void func_80800240_chhoneyb(Actor* arg0)
{
    if (_suexpression_entrypoint_20(arg0) != NULL)
    {
        _suexpression_entrypoint_8(arg0, 0);
    }
    if (_susubgame_entrypoint_2(arg0, actor_getAdditionalMem(arg0, 1)) != 0)
    {
        _susubgame_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 1));
    }
}

void func_808002AC_chhoneyb(Actor* arg0)
{
    f32 sp34[3];

    func_80800680_chhoneyb(arg0);
    _sudeflect_entrypoint_1(arg0->position, 400.0f, 0.0f, 80.0f, 0xE);
    func_80800B2C_chhoneyb(arg0);
    func_8008FBE0(arg0->unk70_10 == 1);
    switch (arg0->unk70_10)
    {
    case 1:
        if (_glcutDll_entrypoint_20() == 0)
        {
            inventory_showValue(ITEM_49_EMPTY_HONEYCOMB);
            if (HONEYB_DATA(arg0)->unk10 == 0)
            {
                if (func_80800B78_chhoneyb() < _gcextra_entrypoint_1())
                {
                    func_800D2498(0x107, func_80800C0C_chhoneyb(), 0);
                }
            }
        }
        if (_subaddiedialog_entrypoint_5(arg0->position, 0x258, 0x3C, 0) != 0)
        {
            if (func_80800B78_chhoneyb() >= _gcextra_entrypoint_1())
            {
                _susubgame_entrypoint_5(arg0, actor_getAdditionalMem(arg0, 1), 3, 0, 0);
                func_80800018_chhoneyb(arg0, ASSET_1521_DIALOG_HONEY_B_NO_MORE_ENERGY, 0xF);
                return;
            }
            if (flag_getValue(IOH_HONEY_B_HIVE_SPECIFIC_FLAG_0_INTRO_TEXT_SHOWN) != 0)
            {
                func_80800744_chhoneyb(arg0, 0x1519, 0);
                return;
            }
            _susubgame_entrypoint_5(arg0, actor_getAdditionalMem(arg0, 1), 3, 0, 0);
            func_80800018_chhoneyb(arg0, ASSET_1519_DIALOG_HONEY_B_REPEAT, 0xF);
            return;
        }
        return;
    case 4:
        if (arg0->unk74_29)
        {
            _susubgame_entrypoint_5(arg0, actor_getAdditionalMem(arg0, 1), 3, 0, 0);
            func_80800018_chhoneyb(arg0, ASSET_1518_DIALOG_HONEY_B_FIRST_MEET, 0xF);
            return;
        }
        break;
    case 5:
        func_80103DFC(arg0, sp34);
        if (_subaddieitem_entrypoint_3(arg0, sp34, &((HoneybMem*)actor_getAdditionalMem(arg0, 1))->item) != 0)
        {
            func_80800018_chhoneyb(arg0, ASSET_1553_DIALOG_HONEY_B_ENERGY_GIVEN, 0xF);
            return;
        }
        break;
    case 3:
        func_800FA9F4(0, arg0->actorData[7]);
        func_800D2498(0x119, HONEYB_DATA(arg0)->unk18, HONEYB_DATA(arg0)->unkC);
        if (func_800D27F4(0x119) != 0)
        {
            if (HONEYB_DATA(arg0)->unk1C < 1.0f)
            {
                HONEYB_DATA(arg0)->unk1C += (time_getDelta() * 2/*.0f*/);
                if (HONEYB_DATA(arg0)->unk1C > 1.0f)
                {
                    HONEYB_DATA(arg0)->unk1C = 1.0f;
                    gcsfx_playWithPitch(SFX_66C_DOUBLE_HEALTH_UPGRADE, ml_map_f((s32)HONEYB_DATA(arg0)->unk18, 1/*.0f*/, 10.0f, 0.8f, 1.5f), 0x7D00);
                }
            }
            if (timer_reachedZero(&arg0->unk58) != 0)
            {
                if ((s32)HONEYB_DATA(arg0)->unk18 >= (s32)HONEYB_DATA(arg0)->unkC)
                {
                    func_8080062C_chhoneyb(arg0);
                    func_80090708(0);
                    func_80102424(arg0, 1);
                    return;
                }
                HONEYB_DATA(arg0)->unk18++;
                HONEYB_DATA(arg0)->unk1C = 0.0f;
                arg0->unk58 = 0.75f;
            }
        }
        break;
    }
}

void func_8080062C_chhoneyb(Actor* arg0)
{
    _gcextra_entrypoint_2(HONEYB_DATA(arg0)->unk10);
    func_800A1658(activePlayer_getTransformation());
    func_80800058_chhoneyb(arg0);

    event_sendToActorsOfType(PROP_4B8_HONEY_B_HONEYCOMB, EVENT_23_UNKNOWN, func_80800B78_chhoneyb());
}

void func_80800680_chhoneyb(Actor* arg0)
{
    ExpressionState *sp1C;
    s32 sp18;
    f32 temp_f0;
    ExpressionState *temp_v0;

    temp_v0 = _suexpression_entrypoint_20(*(Actor **) &arg0);
    sp1C = temp_v0;
    sp18 = 0;
    if (temp_v0 != NULL)
    {
        if ((func_801022E4(arg0) == 0x4AD) && ((temp_f0 = func_80101F24(arg0), (temp_f0 < 0.12f)) || (temp_f0 > 0.97f) || (func_80102320(arg0, 0.55f, 0.7f) != 0)))
        {
            sp18 = 1;
        }
        if (sp18 != 0)
        {
            _suexpression_entrypoint_18(sp1C, 1);
        }
        _suexpression_entrypoint_10(sp1C, arg0->unk0, 0);
    }
}


void func_80800744_chhoneyb(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 sp2C;
    s32 sp28;
    s32 temp_v0;

    sp2C = 0;
    sp28 = 0xF;
    switch (arg1)
    {
    case ASSET_1518_DIALOG_HONEY_B_FIRST_MEET:
        flag_setValueTrue(FLAG_4E9_DIALOG_HONEY_B);
    case ASSET_1519_DIALOG_HONEY_B_REPEAT:
        flag_setValueTrue(IOH_HONEY_B_HIVE_SPECIFIC_FLAG_0_INTRO_TEXT_SHOWN);
        temp_v0 = HONEYB_DATA(arg0)->unk10;
        if (temp_v0 == 0)
        {
            if (func_80800BD8_chhoneyb() == 1)
            {
                sp2C = ASSET_151F_DIALOG_HONEY_B_NOT_ENOUGH_HONEYCOMBS_1_MORE;
            }
            else
            {
                sp2C = ASSET_1520_DIALOG_HONEY_B_NOT_ENOUGH_HONEYCOMBS;
            }
        }
        else if (temp_v0 == 1) {
            sp2C = ASSET_151A_DIALOG_HONEY_B_ENOUGH_FOR_1_UNIT;
        }
        else {
            sp2C = ASSET_151B_DIALOG_HONEY_B_ENOUGH_FOR_UNITS;
        }
        _susubgame_entrypoint_5(arg0, actor_getAdditionalMem(arg0, 1), 3, 1, 0);
        break;
    case ASSET_151A_DIALOG_HONEY_B_ENOUGH_FOR_1_UNIT:
    case ASSET_151B_DIALOG_HONEY_B_ENOUGH_FOR_UNITS:
        sp2C = ASSET_151C_DIALOG_HONEY_B_TRADE_OFFER;
        break;
    case ASSET_151C_DIALOG_HONEY_B_TRADE_OFFER:
        if (arg2 == 1) {
            sp2C = ASSET_151D_DIALOG_HONEY_B_TRADE_ACCEPTED;
        }
        else {
            sp2C = ASSET_151E_DIALOG_HONEY_B_TRADE_DECLINED;
        }
        sp28 = 0x4E;
        break;
    case ASSET_151D_DIALOG_HONEY_B_TRADE_ACCEPTED:
        _subaddieitem_entrypoint_2(&((HoneybMem*)actor_getAdditionalMem(arg0, 1))->item);
        _susubgame_entrypoint_5(arg0, actor_getAdditionalMem(arg0, 1), 2, 1, 0);
        func_80102424(arg0, 5);
        break;
    case ASSET_1553_DIALOG_HONEY_B_ENERGY_GIVEN:
        _susubgame_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 1));
        func_8080011C_chhoneyb(arg0);
        break;
    default:
        _susubgame_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 1));
        func_80102424(arg0, 1);
        break;
    }
    if (sp2C != 0)
    {
        func_80800018_chhoneyb(arg0, sp2C, sp28);
    }
}


s32 func_80800920_chhoneyb(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == ASSET_1520_DIALOG_HONEY_B_NOT_ENOUGH_HONEYCOMBS) 
    {
        return func_80800BD8_chhoneyb();
    }

    if (arg1 == ASSET_151B_DIALOG_HONEY_B_ENOUGH_FOR_UNITS) 
    {
        return HONEYB_DATA(arg0)->unk10;
    }

    return -1;
}

s32 func_80800968_chhoneyb(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_80800744_chhoneyb(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case EVENT_30_ACTOR_DIALOG_GET_VALUE:
        return func_80800920_chhoneyb(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
    case EVENT_32_PLAYER_GOTO_DONE:
        func_800904C8(0x8D);
        arg0->unk74_29 = 1;
        break;
    case EVENT_52_DIALOG_CAMERA_FRAMING:
        _gcdialogcamera_entrypoint_3(D_808010C0_chhoneyb, arg0->scale);
        break;
    case EVENT_0B_CAMERA_PATH_ENDED:
        return 3;
    case EVENT_95_ACTOR_SPAWNED:
        _suexpression_entrypoint_12(_suexpression_entrypoint_7(arg0, 0, 0x9B), 60.0f, 20.0f);
        if ((flag_getValue(FLAG_4E9_DIALOG_HONEY_B) == 0) && (_glcutDll_entrypoint_20() == 0))
        {
            func_8008F8B0();
            func_8008F904(&actor_sendGotoDone, arg0->unk0);
            func_8008F8D8(1);
            func_8008F990(HONEYB_DATA(arg0)->unk0, 300.0f);
            _susubgame_entrypoint_6(arg0, actor_getAdditionalMem(arg0, 1), 1, 0x60, 0);
            func_80102424(arg0, 4);
        }
        break;
    case EVENT_57_DIALOG_CAMERA_REQUEST:
        return _susubgame_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 1), arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
    default:
        return 0;
    }
    return 1;
}

s32 func_80800B2C_chhoneyb(Actor* arg0)
{
   return _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808010D0_chhoneyb);
}

s32 func_80800B58_chhoneyb(void)
{
    return inventory_getValue(ITEM_49_EMPTY_HONEYCOMB);
}

s32 func_80800B78_chhoneyb(void)
{
    return _gcextra_entrypoint_0();
}

s32 func_80800B98_chhoneyb(s32 arg0) 
{
    if ((arg0 <= 0) || (_gcextra_entrypoint_1() < arg0))
    {
        return -1;
    }
    return (arg0 * 2) - 1;
}

s32 func_80800BD8_chhoneyb(void) 
{
    s32 sp1C;
    sp1C = func_80800B98_chhoneyb(func_80800B78_chhoneyb() + 1);
    return sp1C - func_80800B58_chhoneyb();
}

s32 func_80800C0C_chhoneyb(void)
{
    return func_80800B98_chhoneyb(func_80800B78_chhoneyb() + 1);
}

void func_80800C34_chhoneyb(Actor* arg0) 
{
    func_8010A3E8(arg0, 0.7f);
}

void func_80800C58_chhoneyb(Actor* arg0)
{
    func_8010C964(arg0);
}

s32 func_80800C78_chhoneyb(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        if ((func_80800B78_chhoneyb() >= (s32)(arg0->unk74_7 - 0x32)) || _glcutDll_entrypoint_20())
        {
            actor_mark_delete(arg0);
        }
        break;
    case EVENT_29_MODEL_LOADED:
        func_8010DC50(2);
        break;
    case EVENT_2A_MODEL_UNLOADED:
        func_8010DCB4(2);
        break;
    case EVENT_1F_ACTOR_PRE_DRAW:
        func_8010DD20(arg0, 2, *(ModelBin **)&arg2);
        modelRender_setAppendageVisibility(3, 0);
        break;
    case EVENT_23_UNKNOWN:
        if (*&arg2 >= (s32)(arg0->unk74_7 - 0x32))
        {
            _subaddiefade_entrypoint_3(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

// Custom HUD info-bar renderer, not an ActorInfo getter.
// HUD info-bar renderer: draws the honeycomb health row, the newest segment sliding in.
void chhoneyb_entrypoint_2(GraphicsBuffers *param_0, Infobar *param_1, s32 param_2, s32 param_3)
{
    ImageStruct *local_0;
    s32 n;
    f32 fv;
    f32 frac;
    s32 cnt;
    s32 scale;
    int tmp;
    s32 cap;
    s32 i;
    s32 pos;
    s32 sp70[2];
    s32 prev;
    s32 alpha;

    local_0 = asset_load(ASSET_B4D_SPRITE_HUD_HEALTH);
    n = _scinfobar_entrypoint_11(param_1);
    fv = _scinfobar_entrypoint_18(param_1);
    tmp = _scinfobar_entrypoint_14(param_1);
    frac = *(f32 *) &tmp;
    tmp = _scinfobar_entrypoint_19(param_1);
    cnt = _scinfobar_entrypoint_20(param_1);
    // Matching: the `cnt * 0` is needed for the match.
    cap = (s32) (((f32) (cnt * 0 + 0x28)) * fv);

    if (n < cap) {
        scale = (s32) ((1.0f - (f32) (cap - n) / (f32) cap) * 256.0f);
    } else {
        scale = 0x100;
    }
    alpha = 0xFF;
    i = cnt - 1;
    if (i >= 0) {
        do {
            pos = (s32) ((f32) (i * 0x14 + 0x28) * fv);
            if (i < tmp) {
                if (tmp == i + 1 && frac < 1.0f) {
                    i--;
                    prev = (s32) ((f32) (i * 0x14 + 0x28) * fv);
                    i++;
                    pos = (s32) (prev + frac * (pos - prev));
                }
                if (n < pos) {
                    pos = n;
                }
                func_800E257C((alpha * scale) >> 8);
                func_800E253C(fv);
                sp70[0] = (param_2 + pos) * 4;
                sp70[1] = param_3 * 4;
                draw_2D_Image(param_0, local_0, 0, sp70);
            }
            i--;
        } while (i >= 0);
    }
}
