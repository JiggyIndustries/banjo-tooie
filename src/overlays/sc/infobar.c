#include "sc/infobar.h"

extern void _sccustom_entrypoint_0(GraphicsBuffers *, Infobar *, s32, s32);
extern s32 _sccustom_entrypoint_3(Infobar *);
extern void _sccustom_entrypoint_2(GraphicsBuffers *, Infobar *, s32, s32);
extern void _sccustom_banjo_entrypoint_0(GraphicsBuffers *, Infobar *, s32, s32);
extern void _sccustom_banjo_entrypoint_1(GraphicsBuffers *, Infobar *, s32, s32);
extern void _sccustom_entrypoint_6(GraphicsBuffers *, Infobar *, s32, s32);
extern void _sccustom_big_entrypoint_0(GraphicsBuffers *, Infobar *, s32, s32);
extern void _sccustom_big_entrypoint_1(GraphicsBuffers *, Infobar *, s32, s32);
extern void _chhoneyb_entrypoint_2(GraphicsBuffers *, Infobar *, s32, s32);
extern void _sccustom_entrypoint_1(GraphicsBuffers *, Infobar *, s32, s32);
extern s32 _sccustom_entrypoint_5(Infobar *);
extern s32 _sccustom_banjo_entrypoint_2(Infobar *);
extern s32 _sccustom_banjo_entrypoint_3(Infobar *);
extern s32 _sccustom_entrypoint_7(Infobar *);
extern s32 _sccustom_big_entrypoint_2(Infobar *);
extern s32 _sccustom_big_entrypoint_3(Infobar *);
extern s32 _sccustom_entrypoint_4(Infobar *);

InfobarIcon D_808008B0_scinfobar[99] = {{0, 0, 0, 0, 0, 0, NULL}, {ASSET_B50_SPRITE_HUD_MULTIPLAYER_PLAYER_1, 0, 0, 0, 0, 0, NULL}, {ASSET_BE9_SPRITE_HUD_NOTE, 0, 0, 0, 0, 0, NULL},
    {ASSET_B81_SPRITE_HUD_NORMAL_EGG, 0, 0, 0, 0, 0, NULL}, {ASSET_B83_SPRITE_HUD_FIRE_EGG, 0, 0, 0, 0, 0, NULL}, {ASSET_B82_SPRITE_HUD_ICE_EGG, 0, 0, 0, 0,
    0, NULL}, {ASSET_B84_SPRITE_HUD_GRENADE_EGG, 0, 0, 0, 0, 0, NULL}, {ASSET_B85_SPRITE_HUD_CLOCKWORK_EGG, 0, 0, 0, 0, 0, NULL}, {ASSET_BE6_SPRITE_HUD_JIGGY, 0,
    0, 0, 0, 0, NULL}, {ASSET_B4A_SPRITE_HUD_RED_FEATHER, 0, 0, 0, 0, 0x100, NULL}, {ASSET_B4B_SPRITE_HUD_GOLD_FEATHER, 0, 0, 0, 0, 0x100,
    NULL}, {ASSET_BD0_SPRITE_YELLOW_JINJO_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_BEA_SPRITE_HUD_EMPTY_HONEYCOMB, 0, 0, 0, 0, 0, NULL}, {ASSET_C06_SPRITE_HUD_GLOWBO, 0, 0,
    0, 0, 0, NULL}, {ASSET_B4F_SPRITE_HUD_GRUNTY_TIMER, 0, 0, 0, 0, 0x200, NULL}, {ASSET_BAE_SPRITE_PLACEHOLDER_TALK, 0, 0, 0, 0, 0, NULL},
    {ASSET_B89_SPRITE_BANJO_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_BD9_SPRITE_MUMBO_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_B99_SPRITE_ZUBBA_TALK, 0, 0, 0, 0,
    0, NULL}, {ASSET_BD3_SPRITE_BLUE_JINJO_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_BD7_SPRITE_RED_JINJO_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_BD6_SPRITE_PURPLE_JINJO_TALK, 0,
    0, 0, 0, 0, NULL}, {ASSET_BD4_SPRITE_GREEN_JINJO_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_BD5_SPRITE_ORANGE_JINJO_TALK, 0, 0, 0, 0, 0, NULL},
    {ASSET_BD8_SPRITE_WHITE_JINJO_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_BD2_SPRITE_BLACK_JINJO_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_BD1_SPRITE_BROWN_JINJO_TALK, 0, 0, 0, 0,
    0, NULL}, {ASSET_B98_SPRITE_HUD_PLAY_TIME_CLOCK, 0, 0, 0, 0, 0x100, NULL}, {ASSET_B86_SPRITE_HUD_BETA_SKULL, 0, 0, 0, 0, 0, NULL}, {ASSET_BA2_SPRITE_GRUNTY_TALK,
    0, 0, 0, 0, 0, NULL}, {ASSET_BAB_SPRITE_JAMJARS_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_C0D_SPRITE_HUD_BLUE_STONY, 0, 0, 0, 0, 0, NULL},
    {ASSET_C0C_SPRITE_HUD_RED_STONY, 0, 0, 0, 0, 0, NULL}, {ASSET_BBF_SPRITE_HUD_YELLOW_STONY, 0, 0, 0, 0, 0, NULL}, {ASSET_C0E_SPRITE_HUD_PURPLE_STONY, 0, 0, 0, 0,
    0, NULL}, {ASSET_BE1_SPRITE_DODGEM_BLUE, 0, 0, 0, 0, 0, NULL}, {ASSET_BC8_SPRITE_DODGEM_RED, 0, 0, 0, 0, 0, NULL}, {ASSET_BC7_SPRITE_DODGEM_ORANGE_TALK, 0,
    0, 0, 0, 0, NULL}, {ASSET_BC9_SPRITE_DODGEM_PURPLE, 0, 0, 0, 0, 0, NULL}, {ASSET_BDF_SPRITE_CHILLY_WILLY_TALK, 0, 0, 0, 0, 0, NULL},
    {ASSET_BDE_SPRITE_CHILLI_BILLI_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_9C3_SPRITE_GOLDEN_EGG, 0, 0, 0, 0, 0, NULL}, {ASSET_B6D_SPRITE_HUD_BIG_TOP_TICKET, 0, 0, 0, 0,
    0, NULL}, {ASSET_B6C_SPRITE_HUD_DOUBLOON, 0, 0, 0, 0, 0, NULL}, {ASSET_B6B_SPRITE_HUD_BEANSTALK_SEED, 0, 0, 0, 0, 0, NULL}, {ASSET_C04_SPRITE_STONY_TRANSFORMATION, 0,
    0, 0, 0, 0, NULL}, {ASSET_C02_SPRITE_DETONATOR_TRANSFORMATION, 0, 0, 0, 0, 0, NULL}, {ASSET_C03_SPRITE_SUBMARINE_TRANSFORMATION, 0, 0, 0, 0, 0, NULL},
    {ASSET_C09_SPRITE_BIG_T_REX_TRANSFORMATION, 0, 0, 0, 0, 0, NULL}, {ASSET_C05_SPRITE_BEE_TRANSFORMATION, 0, 0, 0, 0, 0, NULL}, {ASSET_BFF_SPRITE_SNOWBALL_TRANSFORMATION, 0, 0, 0, 0,
    0, NULL}, {ASSET_BA4_SPRITE_WUMBA_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_BAE_SPRITE_PLACEHOLDER_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_B9E_SPRITE_GOLDEN_GOLIATH_TRANSFORMATION, 0,
    0, 0, 0, 0, NULL}, {ASSET_C00_SPRITE_WASHING_MACHINE_TRANSFORMATION, 0, 0, 0, 0, 0, NULL}, {ASSET_C14_SPRITE_HUD_CLOCKWORK_KAZOOIE, 0, 0, 0, 0, 0, NULL},
    {ASSET_B6E_SPRITE_HUD_CHEESEBURGER, 0, 0, 0, 0, 0, NULL}, {ASSET_B4E_SPRITE_HUD_MYSTERY_CARD, 0, 0, 281, 0, 0, NULL}, {ASSET_B4C_SPRITE_HUD_TT_CARD, 0, 0, 281,
    0, 0, NULL}, {ASSET_BE7_SPRITE_HUD_CHEATO_PAGE, 0, 0, 0, 0, 0, NULL}, {ASSET_BC6_SPRITE_HUD_FRIES, 0, 0, 0, 0, 0, NULL}, {ASSET_C07_SPRITE_HUD_PRICELESS_RELIC,
    0, 0, 0, 0, 0, NULL}, {ASSET_C08_SPRITE_HUD_TARGITZAN_STATUE, 0, 0, 0, 0, 0, NULL}, {ASSET_C0B_SPRITE_HUD_BOGGY_FISH, 0, 0, 0, 0, 0, NULL},
    {ASSET_BED_SPRITE_SAUCER_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_BCD_SPRITE_OLD_KING_COAL_TALK, 0, 0, 128, 1, 0, NULL}, {ASSET_BDA_SPRITE_TERRY_TALK, 0, 0, 128,
    1, 0, NULL}, {ASSET_BA8_SPRITE_MR_PATCH_TALK, 0, 0, 128, 1, 0, NULL}, {ASSET_BA7_SPRITE_TARGITZAN_TALK, 0, 0, 128, 1, 0, NULL}, {ASSET_BE5_SPRITE_MINGY_JONGO_TALK,
    0, 0, 0, 0, 0, NULL}, {ASSET_BAA_SPRITE_WELDAR_TALK, 0, 0, 128, 1, 0, NULL}, {ASSET_BA9_SPRITE_LORD_WOO_FAK_FAK_TALK, 0, 0, 128, 1, 0,
    NULL}, {ASSET_C1A_SPRITE_HUD_TWINKLY_BLUE, 0, 0, 0, 0, 0, NULL}, {ASSET_C1C_SPRITE_HUD_TWINKLY_GREEN, 0, 0, 0, 0, 0, NULL}, {ASSET_C1B_SPRITE_HUD_TWINKLY_RED, 0, 0,
    0, 0, 0, NULL}, {ASSET_C16_SPRITE_HUD_TINTOP, 0, 0, 0, 0, 0, NULL}, {ASSET_C15_SPRITE_HUD_TNT, 0, 0, 0, 0, 0, NULL}, {ASSET_C13_SPRITE_HUD_CLINKER,
    0, 0, 0, 0, 0, NULL}, {ASSET_C19_SPRITE_HUD_SNS_EGG_BLUE, 0, 0, 0, 0, 0, NULL}, {ASSET_C18_SPRITE_HUD_ICE_KEY, 0, 0, 0, 0, 0, NULL},
    {ASSET_C17_SPRITE_HUD_HAG_1_BATTERY, 0, 0, 0, 0, 0, NULL}, {ASSET_C06_SPRITE_HUD_GLOWBO, 0, 0, 0, 0, 0, NULL}, {ASSET_BA3_SPRITE_BLOBBELDA_TALK, 0, 0, 0, 0,
    0, NULL}, {ASSET_BA1_SPRITE_MINGELLA_TALK, -10, 0, 0, 0, 0, NULL}, {ASSET_BE8_SPRITE_HONEY_B_TALK, 0, 0, 0, 0, 0, NULL}, {ASSET_C11_SPRITE_JIGGYWIGGY_TALK,
    0, 0, 0, 0, 0, NULL}, {ASSET_BA2_SPRITE_GRUNTY_TALK, 0, 0, 0, 1, 0, NULL}, {ASSET_B89_SPRITE_BANJO_TALK, 0, 0, 0, 1, 0, NULL},
    {ASSET_B8B_SPRITE_KAZOOIE_TALK, 0, 0, 0, 1, 0, NULL}, {ASSET_BD9_SPRITE_MUMBO_TALK, 0, 0, 0, 1, 0, NULL}, {ASSET_C00_SPRITE_WASHING_MACHINE_TRANSFORMATION, 0, 0, 0, 1,
    0, NULL}, {ASSET_B50_SPRITE_HUD_MULTIPLAYER_PLAYER_1, 0, 0, 115, 0, 0, NULL}, {ASSET_B51_SPRITE_HUD_MULTIPLAYER_PLAYER_2, 0, 0, 115, 0, 0, NULL}, {ASSET_B52_SPRITE_HUD_MULTIPLAYER_PLAYER_3,
    0, 0, 115, 0, 0, NULL}, {ASSET_B53_SPRITE_HUD_MULTIPLAYER_PLAYER_4, 0, 0, 115, 0, 0, NULL}, {ASSET_B8B_SPRITE_KAZOOIE_TALK, 0, 0, 0, 0, 0,
    NULL}, {ASSET_B54_SPRITE_HUD_KAZOOIE_PLAYER_2, 0, 0, 0, 0, 0, NULL}, {ASSET_B55_SPRITE_HUD_KAZOOIE_PLAYER_3, 0, 0, 0, 0, 0, NULL}, {ASSET_B56_SPRITE_HUD_KAZOOIE_PLAYER_4, 0, 0,
    0, 0, 0, NULL}};
InfobarType D_80800D54_scinfobar[9] = {{_sccustom_entrypoint_0, _sccustom_entrypoint_3, 0.65f}, {_sccustom_entrypoint_2, _sccustom_entrypoint_5,
    0.65f}, {_sccustom_banjo_entrypoint_0, _sccustom_banjo_entrypoint_2, 0.65f}, {_sccustom_banjo_entrypoint_1,
    _sccustom_banjo_entrypoint_3, 0.65f}, {_sccustom_entrypoint_6, _sccustom_entrypoint_7, 0.9f}, {_sccustom_big_entrypoint_0,
    _sccustom_big_entrypoint_2, 0.9f}, {_sccustom_big_entrypoint_1, _sccustom_big_entrypoint_3, 0.9f}, {_chhoneyb_entrypoint_2,
    _sccustom_banjo_entrypoint_2, 0.65f}, {_sccustom_entrypoint_1, _sccustom_entrypoint_4, 0.65f}};

void func_80800000_scinfobar(Infobar* infobar, s32 icon)
{
    f32 scale;

    if (D_808008B0_scinfobar[icon].unk6 != 0) {
        scale = D_808008B0_scinfobar[icon].unk6 * 0.00390625f;
        infobar->unk32 = func_800E8B74(D_808008B0_scinfobar[icon].asset);
        if (D_808008B0_scinfobar[icon].unk8 != NULL) {
            func_800E8D5C(infobar->unk32, D_808008B0_scinfobar[icon].unk8, 0);
        }
        func_800E8D28(infobar->unk32, scale);
    } else {
        infobar->unk32 = 0;
    }
}

void func_808000B0_scinfobar(Infobar* infobar)
{
    infobar->nextUnk20 = infobar->nextUnk24 = infobar->nextType = 0;
}

void func_808000C4_scinfobar(Infobar* infobar)
{
    infobar->icon = infobar->nextIcon;
    infobar->nextIcon = -1;
    infobar->nextState = 0;
    if (infobar->unk32 != 0) {
        func_800E8C08(infobar->unk32);
    }
    func_80800000_scinfobar(infobar, infobar->icon);
    scinfobar_entrypoint_8(infobar, infobar->nextUnk20);
    scinfobar_entrypoint_9(infobar, infobar->nextUnk24);
    scinfobar_entrypoint_3(infobar, infobar->nextType);
    func_808000B0_scinfobar(infobar);
}

void func_80800144_scinfobar(Infobar* infobar, s32 state)
{
    s32 type;

    if (state == infobar->state) {
        return;
    }
    if (infobar->nextState != 0 && infobar->nextState == infobar->state) {
        func_808000C4_scinfobar(infobar);
    }
    infobar->state = state;
    switch (state) {
        case 103:
            break;
        case 101:
            type = infobar->nextState ? infobar->nextType : infobar->type;
            if (D_80800D54_scinfobar[type].getWidth != NULL) {
                scinfobar_entrypoint_10(infobar, D_80800D54_scinfobar[type].getWidth(infobar));
            }
            break;
        case 102:
            infobar->progress = 1.0f;
            break;
        case 100:
            infobar->progress = 0.0f;
            break;
    }
}

Infobar* scinfobar_entrypoint_0(s32 icon, s32 arg1, s32 type)
{
    Infobar* infobar;

    infobar = heap_alloc(sizeof(Infobar));
    infobar->state = 100;
    infobar->nextState = 0;
    infobar->icon = icon;
    infobar->nextIcon = -1;
    infobar->unk1 = arg1;
    infobar->unk3 = 0;
    infobar->unkA = 0;
    infobar->progress = 0.0f;
    scinfobar_entrypoint_3(infobar, type);
    scinfobar_entrypoint_10(infobar, 0xD8);
    infobar->unk24 = 0;
    infobar->unk28 = 0;
    infobar->unk20 = 0;
    func_808000B0_scinfobar(infobar);
    func_80800000_scinfobar(infobar, icon);
    return infobar;
}

void scinfobar_entrypoint_1(Infobar* infobar)
{
    if (infobar->unk32 != 0) {
        func_800E8C08(infobar->unk32);
    }
    heap_free(infobar);
}

void scinfobar_entrypoint_2(Infobar* infobar)
{
    f32 dt;

    dt = time_getDelta();
    switch (infobar->state) {
        case 100:
            break;
        case 101:
            infobar->progress += dt * infobar->speed;
            if (infobar->progress > 1.0f) {
                func_80800144_scinfobar(infobar, 102);
            }
            break;
        case 102:
            break;
        case 103:
            infobar->progress -= dt * infobar->speed;
            if (infobar->progress < 0.0f) {
                func_80800144_scinfobar(infobar, 100);
            }
            break;
    }
    infobar->unkA = 0;
}

void scinfobar_entrypoint_3(Infobar* infobar, s32 type)
{
    if (infobar->nextState != 0) {
        infobar->nextType = type;
    } else {
        infobar->type = type;
        infobar->scale = D_80800D54_scinfobar[type].scale;
    }
}

void scinfobar_entrypoint_4(Infobar* infobar, s32 arg1)
{
    infobar->unk28 = arg1;
}

void scinfobar_entrypoint_5(Infobar* infobar, s32 arg1)
{
    infobar->unkA = arg1;
}

void scinfobar_entrypoint_6(Infobar* infobar, s32 show)
{
    if (show) {
        if (infobar->state != 102) {
            func_80800144_scinfobar(infobar, 101);
        }
    } else {
        if (infobar->state != 100) {
            func_80800144_scinfobar(infobar, 103);
        }
    }
}

s32 scinfobar_entrypoint_7(Infobar* infobar, s32 icon)
{
    if (infobar->nextState != 0) {
        return FALSE;
    }
    if (icon == infobar->icon || icon == infobar->nextIcon) {
        return TRUE;
    }
    infobar->nextIcon = icon;
    if (infobar->state == 102 || infobar->state == 101) {
        infobar->nextState = 103;
    } else {
        infobar->nextState = 101;
    }
    return TRUE;
}

void scinfobar_entrypoint_8(Infobar* infobar, s32 arg1)
{
    if (infobar->nextState != 0) {
        infobar->nextUnk20 = arg1;
    } else {
        infobar->unk20 = arg1;
    }
}

void scinfobar_entrypoint_9(Infobar* infobar, s32 arg1)
{
    if (infobar->nextState != 0) {
        infobar->nextUnk24 = arg1;
    } else {
        infobar->unk24 = arg1;
    }
}

void scinfobar_entrypoint_10(Infobar* infobar, s32 width)
{
    infobar->width = width;
    infobar->unk10 = width / (24.0f * infobar->scale);
    infobar->speed = 250.0f / width;
}

s32 scinfobar_entrypoint_11(Infobar* infobar)
{
    return infobar->progress * infobar->width;
}

s16 scinfobar_entrypoint_12(Infobar* infobar)
{
    return infobar->width;
}

f32 scinfobar_entrypoint_13(Infobar* infobar)
{
    return infobar->progress;
}

s32 scinfobar_entrypoint_14(Infobar* infobar)
{
    return infobar->unk28;
}

u8 scinfobar_entrypoint_15(Infobar* infobar)
{
    return infobar->unk1;
}

s16 scinfobar_entrypoint_16(Infobar* infobar)
{
    return infobar->icon;
}

u8 scinfobar_entrypoint_17(Infobar* infobar)
{
    return infobar->unkA;
}

f32 scinfobar_entrypoint_18(Infobar* infobar)
{
    return infobar->scale;
}

s32 scinfobar_entrypoint_19(Infobar* infobar)
{
    return infobar->unk20;
}

s32 scinfobar_entrypoint_20(Infobar* infobar)
{
    return infobar->unk24;
}

s32 scinfobar_entrypoint_21(Infobar* infobar)
{
    return infobar->state == 100;
}

s32 scinfobar_entrypoint_22(Infobar* infobar)
{
    return infobar->state == 102;
}

s32 scinfobar_entrypoint_23(Infobar* infobar)
{
    return infobar->state == 101;
}

void func_80800608_scinfobar(GraphicsBuffers* gfx, s32 icon, s32 x, s32 y, s32 alpha, s32 arg5)
{
    InfobarIcon* entry;
    s32 arg2;

    if (icon >= 0 && icon < 100 && icon != 0) {
        entry = &D_808008B0_scinfobar[icon];
        if (entry->scale != 0) {
            _fxdialog_entrypoint_2(entry->scale * 0.00390625f);
        }
        if (arg5 != 0) {
            arg2 = func_800E8C58(arg5);
        } else {
            arg2 = 0;
        }
        _fxdialog_entrypoint_4(gfx, entry->asset, arg2, entry->x, entry->y, alpha, entry->flip);
    }
}

void func_808006EC_scinfobar(GraphicsBuffers* gfx, Infobar* infobar, s32 x, s32 y)
{
    _fxdialog_entrypoint_0();
    _fxdialog_entrypoint_1(x, y);
    _fxdialog_entrypoint_2(infobar->scale);
    _fxdialog_entrypoint_3(gfx, infobar->progress * infobar->width, infobar->unk1, 0xFF);
}

void scinfobar_entrypoint_24(GraphicsBuffers* gfx, Infobar* infobar, s32 x, s32 y)
{
    s32 alpha;
    s32 next;

    func_808006EC_scinfobar(gfx, infobar, x, y);
    if (infobar->state != 100 && D_80800D54_scinfobar[infobar->type].draw != NULL) {
        D_80800D54_scinfobar[infobar->type].draw(gfx, infobar, x, y);
    }
    if (infobar->nextState != 0) {
        next = infobar->nextState;
        if (infobar->nextState == infobar->state) {
            alpha = infobar->progress * 255.0f;
            if (next == 101) {
                alpha = 0xFF - alpha;
            }
            func_80800608_scinfobar(gfx, infobar->icon, x, y, alpha, infobar->unk32);
            func_80800608_scinfobar(gfx, infobar->nextIcon, x, y, 0xFF - alpha, 0);
            return;
        }
    }
    func_80800608_scinfobar(gfx, infobar->icon, x, y, 0xFF, infobar->unk32);
}
