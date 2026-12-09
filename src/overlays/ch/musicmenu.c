#include "ch/musicmenu.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 page;
} MusicMenuData;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ s8 unk3;
} MusicMenuEntry;

typedef struct {
    /* 0x00 */ MusicMenuEntry* entries;
    /* 0x04 */ u8 count;
    /* 0x05 */ u8 unk5;
} MusicMenuConfig;

#define MUSICMENU_DATA(a) ((MusicMenuData*)(a)->actorData)

typedef struct {
    u8 pad0[0x64];
    u32 padH : 8;
    u32 f : 8;
    u32 padL : 16;
} ByteBf65;

void func_80800610_chmusicmenu(Actor* arg0);
void func_80800930_chmusicmenu(Actor* arg0, s32 arg1);
s32 func_808010C4_chmusicmenu(Actor *actor, s32 msg, s32 data);
void func_80800DA4_chmusicmenu(Actor* arg0);
void func_80800F98_chmusicmenu(Actor* arg0, GraphicsBuffers* arg1);
void func_80800F50_chmusicmenu(Actor* arg0);
void func_80800CBC_chmusicmenu(Actor* arg0);
s32 func_80801040_chmusicmenu(Actor* arg0, s32 msg, s32 arg2);

s16 D_808012A0_chmusicmenu[48] = {50, 51, 85, 57, 56, 62, 66, 72, 64, 73, 71, 76, 69, 75, 79, 80, 83, 59, 82, 78,
    63, 99, 65, 86, 87, 97, 118, 117, 126, 130, 122, 88, 89, 90, 91, 92, 93, 98,
    127, 94, 95, 31, 32, 101, 102, 100, 84, 154};
MusicMenuEntry D_80801300_chmusicmenu[5] = {
    {0x32, 0, 0x1}, {0x32, 0xFF, 0x1}, {0x32, 0, 0x2}, {0x33, 0, -1}, {0x55, 0, -1},
};
MusicMenuEntry D_80801314_chmusicmenu[6] = {
    {0x39, 0, 0x3}, {0x39, 1, 0x3}, {0x39, 0, 0x8}, {0x39, 0, 0x5}, {0x39, 0, 0x6}, {0x38, 0, -1},
};
MusicMenuEntry D_8080132C_chmusicmenu[7] = {
    {0x3E, 0, 0xB}, {0x3E, 1, 0xB}, {0x3E, 0, 0xC}, {0x3E, 0, 0x11}, {0x3E, 0, 0xD}, {0x42, 0, -1},
    {0x48, 0, -1},
};
MusicMenuEntry D_80801348_chmusicmenu[7] = {
    {0x40, 0, 0x13}, {0x40, 0, 0x14}, {0x40, 0, 0x15}, {0x40, 0, 0x16}, {0x49, 0, -1}, {0x47, 0, -1},
    {0x4C, 0, -1},
};
MusicMenuEntry D_80801364_chmusicmenu[11] = {
    {0x45, 0, 0x1D}, {0x45, 1, 0x1D}, {0x45, 0, 0x1F}, {0x4B, 1, 0x22}, {0x4B, 0, 0x20}, {0x4B, 1, 0x23},
    {0x4B, 0, 0x25}, {0x4F, 0, -1}, {0x50, 0, -1}, {0x53, 0, -1}, {0x3B, 0, -1},
};
MusicMenuEntry D_80801390_chmusicmenu[4] = {
    {0x52, 0, 0x26}, {0x52, 1, 0x26}, {0x52, 0, 0x27}, {0x4E, 0, -1},
};
MusicMenuEntry D_808013A0_chmusicmenu[4] = {
    {0x3F, 0, 0x29}, {0x3F, 0, 0x2A}, {0x3F, 0, 0x2B}, {0x63, 0, -1},
};
MusicMenuEntry D_808013B0_chmusicmenu[6] = {
    {0x41, 0, 0x2C}, {0x41, 1, 0x2C}, {0x41, 0, 0x2D}, {0x41, 0, 0x2F}, {0x41, 0, 0x30}, {0x56, 0, -1},
};
MusicMenuEntry D_808013C8_chmusicmenu[8] = {
    {0x57, 0, 0x32}, {0x57, 1, 0x32}, {0x57, 0, 0x33}, {0x57, 0, 0x34}, {0x57, 0, 0x35}, {0x57, 0, 0x36},
    {0x76, 0, -1}, {0x61, 0, -1},
};
MusicMenuEntry D_808013E8_chmusicmenu[5] = {
    {0x75, 0, 0x39}, {0x75, 0, 0x3A}, {0x7E, 0, -1}, {0x82, 0, -1}, {0x7A, 0, -1},
};
MusicMenuEntry D_808013FC_chmusicmenu[23] = {
    {0x58, 0, 0x3B}, {0x58, 1, 0x3B}, {0x58, 0, 0x3C}, {0x58, 0, 0x3D}, {0x58, 0, 0x3E}, {0x58, 0, 0x3F},
    {0x58, 0, 0x41}, {0x58, 0, 0x43}, {0x58, 0, 0x40}, {0x58, 0, 0x42}, {0x58, 0, 0x44}, {0x59, 0, 0x37},
    {0x59, 0, 0x38}, {0x5A, 0, -1}, {0x5B, 0, -1}, {0x5C, 0, -1}, {0x5D, 0, -1}, {0x62, 0, -1},
    {0x9A, 0, -1}, {0x7F, 0, -1}, {0x5F, 0, -1}, {0x5E, 0, -1}, {0x83, 0, -1},
};
MusicMenuEntry D_80801458_chmusicmenu[9] = {
    {0x7D, 0, -1}, {0x67, 0, -1}, {0x24, 0, -1}, {0x1F, 0, -1}, {0x20, 0, -1}, {0x65, 0, -1},
    {0x66, 0, -1}, {0x64, 0, -1}, {0x54, 0, -1},
};
ActorAnimation D_8080147C_chmusicmenu[15] = {
    {0.0f, 0, 0},
    {3.5f, ASSET_1B6_ANIM_CHIEF_BLOATAZIN_IDLE, 1},
    {3.2f, ASSET_2F_ANIM_JINJO_HELP, 1},
    {1.0f, ASSET_85_ANIM_CANARY_MARY_TURN, 1},
    {0.75f, ASSET_8F_ANIM_UNKNOWN, 1},
    {1.0f, ASSET_157_ANIM_MERRY_MAGGIE_MOVE, 1},
    {1.35f, ASSET_15A_ANIM_CAPTAIN_BLUBBER_UNKNOWN_SHARED, 1},
    {4.15f, ASSET_16C_ANIM_CHRIS_P_BACON_UNKNOWN, 257},
    {2.0f, ASSET_16D_ANIM_CHRIS_P_BACON_HIT_SHARED, 1},
    {4.0f, ASSET_17B_ANIM_UFO_ALIEN_UNKNOWN_SHARED, 257},
    {4.7f, ASSET_189_ANIM_TIPTUP_UNKNOWN_SHARED, 1},
    {5.0f, ASSET_1E7_ANIM_DIGGER_GROUND_IDLE, 1},
    {3.25f, ASSET_2D3_ANIM_OOGLE_BOOGLE_2_DANCE, 1},
    {1.5f, ASSET_2FA_ANIM_SABREMAN_HIT, 1},
    {5.5f, ASSET_32C_ANIM_ALIEN_KID_IDLE, 1},
};
MusicMenuConfig D_808014F4_chmusicmenu[12] = {{D_80801300_chmusicmenu, 5, ZOOMBOX_SPRITE_0F_BOTTLES}, {D_80801314_chmusicmenu, 6, ZOOMBOX_SPRITE_31_CHIEF_BLOATAZIN}, {D_8080132C_chmusicmenu,
    7, ZOOMBOX_SPRITE_3F_BULLION_BILL}, {D_80801348_chmusicmenu, 7, ZOOMBOX_SPRITE_50_BIG_AL}, {D_80801364_chmusicmenu, 0xB, ZOOMBOX_SPRITE_6E_BLACKEYE},
    {D_80801390_chmusicmenu, 4, ZOOMBOX_SPRITE_A6_ROCKNUT}, {D_808013A0_chmusicmenu, 4, ZOOMBOX_SPRITE_AD_LOGGO}, {D_808013B0_chmusicmenu,
    6, ZOOMBOX_SPRITE_A8_BIGGAFOOT}, {D_808013C8_chmusicmenu, 8, ZOOMBOX_SPRITE_69_SUPERSTASH}, {D_808013E8_chmusicmenu, 5, ZOOMBOX_SPRITE_22_GRUNTY},
    {D_808013FC_chmusicmenu, 0x17, ZOOMBOX_SPRITE_7E_BLOBBELDA}, {D_80801458_chmusicmenu, 9, ZOOMBOX_SPRITE_6F_JAMJARS}};

void func_80800000_chmusicmenu(Actor* arg0)
{
    if (flag_getValue(FLAG_0C0_JRL_MERRY_MAGGIE_RESCUED)) {
        if (MUSICMENU_DATA(arg0)->unk10) {
            arg0->unk58 = 10.0f;
            _capod_entrypoint_22();
            _capod_entrypoint_21(arg0->unk0, arg0->unk0, 0x11, 4);
            MUSICMENU_DATA(arg0)->unk10 = 0;
            event_sendToAllActors(EVENT_6E_MUSIC_MENU_DANCE, 0);
        } else {
            arg0->unk58 = 15.0f;
            _capod_entrypoint_22();
            _capod_entrypoint_21(arg0->unk0, arg0->unk0, 0x12, 4);
            MUSICMENU_DATA(arg0)->unk10 = 1;
            event_sendToAllActors(EVENT_6E_MUSIC_MENU_DANCE, 1);
        }
    }
}

s32 func_808000B4_chmusicmenu(s32 arg0)
{
    if (arg0 < 9) {
        return arg0 + 0x1851;
    }
    return arg0 + 0x1860;
}

void func_808000D0_chmusicmenu(Actor* arg0, NewOptionMenu* arg1)
{
    s32 i;

    switch (arg0->unk70_10) {
        case 1:
            _gcnewoption_entrypoint_32(arg1, ZOOMBOX_SPRITE_6F_JAMJARS);
            for (i = 0; i != 12; i++) {
                if (D_808014F4_chmusicmenu[i].unk5 == ZOOMBOX_SPRITE_50_BIG_AL && rand_percentChance(0.5f)) {
                    _gcnewoption_entrypoint_31(arg1, i, ZOOMBOX_SPRITE_51_SALTY_JOE);
                } else {
                    _gcnewoption_entrypoint_31(arg1, i, D_808014F4_chmusicmenu[i].unk5);
                }
            }
            break;
        case 2:
            _gcnewoption_entrypoint_32(arg1, ZOOMBOX_SPRITE_6F_JAMJARS);
            _gcnewoption_entrypoint_33(arg1);
            for (i = 0; i < D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].count; i++) {
                _gcnewoption_entrypoint_31(arg1, i, D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].unk5);
            }
            break;
    }
}

void func_8080021C_chmusicmenu(Actor* arg0, NewOptionMenu* arg1)
{
    s32 i;

    switch (arg0->unk70_10) {
        case 1:
            for (i = 0; i != 12; i++) {
                _gcnewoption_entrypoint_12(arg1, i, i + 10);
            }
            if (MUSICMENU_DATA(arg0)->unk4 != -1) {
                _gcnewoption_entrypoint_27(arg1, MUSICMENU_DATA(arg0)->unk4, 1);
                _gcnewoption_entrypoint_41(arg1, MUSICMENU_DATA(arg0)->unk4);
            }
            break;
        case 2:
            {
                s16 white[3] = {255, 255, 255};
                s16 blue[3] = {0, 0, 100};

                for (i = 0; i < D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].count; i++) {
                    _gcnewoption_entrypoint_12(arg1, i, i + 10);
                    if (func_800FCF50(D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].entries[i].unk0)) {
                        _gcnewoption_entrypoint_13(arg1, i, white);
                    } else {
                        _gcnewoption_entrypoint_13(arg1, i, blue);
                    }
                }
                if (MUSICMENU_DATA(arg0)->page == MUSICMENU_DATA(arg0)->unk4 && MUSICMENU_DATA(arg0)->unk0 != -1) {
                    _gcnewoption_entrypoint_27(arg1, MUSICMENU_DATA(arg0)->unk0, 1);
                    _gcnewoption_entrypoint_41(arg1, MUSICMENU_DATA(arg0)->unk0);
                }
            }
            break;
    }
}

static f32 D_8080155C_chmusicmenu_rest[6] = {-500.0f, 0.0f, -2000.0f, -320.0f, 250.0f, -1650.0f};
ActorData D_8080157C_chmusicmenu = {MARKER_158_GENERIC, PROP_1A5_JRL_JUKEBOX, ASSET_99C_MODEL_JRL_JUKEBOX, 6, NULL, func_80800DA4_chmusicmenu, func_80105834, func_80800F98_chmusicmenu,
    0, 0, 0.0f, 0, 0, {{0, 3073}}, func_80800F50_chmusicmenu, NULL, 0, 0, func_80800CBC_chmusicmenu,
    actor_new, {{-32768, 9218}}, func_80801040_chmusicmenu, NULL};
ActorData D_808015C4_chmusicmenu = {MARKER_158_GENERIC, PROP_531_JRL_JUKEBOX_UNKNOWN, ASSET_9A3_MODEL_JRL_JUKEBOX_UNKNOWN, 1, NULL, NULL, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0,
    {{0, 6152}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 11266}}, NULL,
    NULL};
ActorData D_8080160C_chmusicmenu = {MARKER_158_GENERIC, PROP_534_JOLLY_ROGER_DANCING, ASSET_6D6_MODEL_JOLLY_ROGER, 1, D_8080147C_chmusicmenu, NULL, func_80105834, actor_draw,
    0, 0, 1.2f, 0, 0, {{0, 256}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32256,
    11522}}, func_808010C4_chmusicmenu, NULL};

void func_80800400_chmusicmenu(Actor* arg0)
{
    MusicMenuEntry* entries;
    s32 sp38;
    s16 sp36;
    s32 id;

    if (MUSICMENU_DATA(arg0)->unk0 < 0) {
        return;
    }
    if (arg0->unk74_30 && arg0->unk74_29) {
        return;
    }
    entries = D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].entries;
    if (entries[MUSICMENU_DATA(arg0)->unk0].unk3 == -1) {
        return;
    }
    sp38 = -1;
    sp36 = -1;
    id = entries[MUSICMENU_DATA(arg0)->unk0].unk0;
    func_800FEF94(4, entries[MUSICMENU_DATA(arg0)->unk0].unk3, entries[MUSICMENU_DATA(arg0)->unk0].unk2, &sp38, &sp36);
    if (!arg0->unk74_30) {
        arg0->unk74_30 = func_800FCDE0(id, sp38, MUSICMENU_DATA(arg0)->unkC);
    }
    if (!arg0->unk74_29) {
        arg0->unk74_29 = func_800FCED0(id, 60000000 / sp36, MUSICMENU_DATA(arg0)->unkC);
    }
}

void func_80800560_chmusicmenu(Actor* arg0, s32 arg1, f32 arg2)
{
    MusicMenuEntry* entries;

    entries = D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].entries;
    if (arg2 == 0.0f) {
        func_800FC660(entries[MUSICMENU_DATA(arg0)->unk0].unk0);
    } else {
        func_800FCAE0(entries[MUSICMENU_DATA(arg0)->unk0].unk0, -1, 0x14D);
    }
    arg0->unk74_30 = 0;
    arg0->unk74_29 = 0;
    MUSICMENU_DATA(arg0)->unkC = arg2;
    func_80800400_chmusicmenu(arg0);
}

void func_80800610_chmusicmenu(Actor* arg0)
{
    s16 id;
    s16 *id_ptr;
    MusicMenuEntry* entries;

    if (!arg0->unk64_20) {
        func_800FEC60(5);
        arg0->unk64_20 = 1;
        flag_setValueTrue(JRL_JOLLYS_SPECIFIC_FLAG_0_JUKEBOX_PLAYING);
    }
    id_ptr = &id; // Matching: id must live on the stack.
    entries = D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].entries;
    id = entries[MUSICMENU_DATA(arg0)->unk0].unk0;
    if (arg0->unk74_7 != 0) {
        func_800FCAE0(arg0->unk74_7, 0, 0x14D);
        func_800FCA90(arg0->unk74_7);
    }
    if (arg0->unk74_7 == id) {
        func_80800560_chmusicmenu(arg0, id, 1.5f);
    } else {
        arg0->unk64_19 = 1;
        MUSICMENU_DATA(arg0)->unk14 = 2.0f;
    }
    arg0->unk74_7 = id;
}

void func_80800714_chmusicmenu(Actor* arg0)
{
    if (arg0->unk64_20) {
        func_800FECB8(5);
        arg0->unk64_20 = 0;
        func_800FE8AC();
        func_800FCAE0(arg0->unk74_7, 0, 0x14D);
        func_800FCA90(arg0->unk74_7);
        arg0->unk74_7 = 0;
        flag_setValueFalse(JRL_JOLLYS_SPECIFIC_FLAG_0_JUKEBOX_PLAYING);
    }
}

void func_8080079C_chmusicmenu(Actor* arg0, NewOptionMenu* arg1, s32 arg2, s32 arg3)
{
    switch (arg3) {
        case 4:
            if (func_800FCF50(D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].entries[arg2].unk0)) {
                if (!arg0->unk64_19 && arg2 != MUSICMENU_DATA(arg0)->unk0) {
                    _gcnewoption_entrypoint_27(arg1, arg2, 1);
                    if (MUSICMENU_DATA(arg0)->unk0 != -1) {
                        _gcnewoption_entrypoint_27(arg1, MUSICMENU_DATA(arg0)->unk0, 0);
                    }
                    MUSICMENU_DATA(arg0)->unk8 = arg2;
                    MUSICMENU_DATA(arg0)->unk0 = arg2;
                    MUSICMENU_DATA(arg0)->unk4 = MUSICMENU_DATA(arg0)->page;
                    func_80800610_chmusicmenu(arg0);
                }
            } else {
                func_800FC660(0xF);
            }
            break;
        case 3:
            MUSICMENU_DATA(arg0)->page = arg2;
            func_80800930_chmusicmenu(arg0, 2);
            break;
        case 0:
            func_8080021C_chmusicmenu(arg0, arg1);
            break;
        case 5:
            if (!arg0->unk64_19) {
                _gcnewoption_entrypoint_37(actor_getAdditionalMem(arg0, 1), 1);
            }
            break;
        case 2:
            switch (arg0->unk70_10) {
                case 1:
                    func_80800930_chmusicmenu(arg0, 3);
                    break;
                case 2:
                    func_80800930_chmusicmenu(arg0, 1);
                    break;
            }
            break;
    }
}

void func_80800930_chmusicmenu(Actor* arg0, s32 arg1)
{
    NewOptionMenu* option;
    NewOptionMenu* pageOption;
    f32 pos[3];

    switch (arg0->unk70_10) {
        case 2:
            _gcnewoption_entrypoint_6(arg0, 1);
            break;
        case 1:
            _gcnewoption_entrypoint_6(arg0, 1);
            MUSICMENU_DATA(arg0)->unk0 = -1;
            arg0->unk64_19 = 0;
            if (arg1 == 3) {
                _capod_entrypoint_22();
                event_sendToAllActors(EVENT_6E_MUSIC_MENU_DANCE, 0);
            }
            break;
        case 5:
            func_800F8300(character_getActiveIndex(), 2, arg0->position);
            _capod_entrypoint_21(arg0->unk0, arg0->unk0, 0x11, 4);
            MUSICMENU_DATA(arg0)->unk10 = 0;
            arg0->unk58 = 10.0f;
            break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 1:
            _gcnewoption_entrypoint_4(arg0, 1, &_gcnewoption_entrypoint_35, 0, ASSET_1850_DIALOG_JUKEBOX_WORLD_MENU);
            option = actor_getAdditionalMem(arg0, 1);
            _gcnewoption_entrypoint_40(option, 0x41, 0x22, 0x20, 0.8f, 1.0f);
            _gcnewoption_entrypoint_8(option, 5);
            _gcnewoption_entrypoint_9(option, 12);
            _gcnewoption_entrypoint_10(option, 0);
            func_808000D0_chmusicmenu(arg0, option);
            _gcnewoption_entrypoint_14(option, 0, 1, 3, 4.0f);
            _gcnewoption_entrypoint_11(option);
            break;
        case 2:
            _gcnewoption_entrypoint_4(arg0, 1, &_gcnewoption_entrypoint_35, 0, func_808000B4_chmusicmenu(MUSICMENU_DATA(arg0)->page));
            pageOption = actor_getAdditionalMem(arg0, 1);
            _gcnewoption_entrypoint_40(pageOption, 0x41, 0x22, 0x20, 0.8f, 1.0f);
            _gcnewoption_entrypoint_8(pageOption, (D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].count < 5) ? D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].count : 5);
            _gcnewoption_entrypoint_9(pageOption, D_808014F4_chmusicmenu[MUSICMENU_DATA(arg0)->page].count);
            _gcnewoption_entrypoint_10(pageOption, 2);
            func_808000D0_chmusicmenu(arg0, pageOption);
            _gcnewoption_entrypoint_14(pageOption, 0, 1, 3, 4.0f);
            if (MUSICMENU_DATA(arg0)->page == MUSICMENU_DATA(arg0)->unk4 && MUSICMENU_DATA(arg0)->unk8 != -1) {
                MUSICMENU_DATA(arg0)->unk0 = MUSICMENU_DATA(arg0)->unk8;
            }
            _gcnewoption_entrypoint_11(pageOption);
            break;
        case 4:
            MUSICMENU_DATA(arg0)->unk8 = -1;
            MUSICMENU_DATA(arg0)->unk4 = -1;
            break;
        case 3:
            func_800F82D4(character_getActiveIndex(), 0);
            func_80800714_chmusicmenu(arg0);
            MUSICMENU_DATA(arg0)->unk8 = -1;
            MUSICMENU_DATA(arg0)->unk4 = -1;
            MUSICMENU_DATA(arg0)->page = -1;
            break;
        case 5:
            _gccubesearch_entrypoint_12(pos, PROP_299_POINT_D_UNKNOWN, arg0->position);
            func_8008F8B0();
            func_8008F8D8(1);
            func_8008F904(actor_sendGotoDone, arg0->unk0);
            func_8008F938(1);
            func_8008F990(pos, 400.0f);
            break;
    }
}

void func_80800CBC_chmusicmenu(Actor* arg0)
{
    s32 i;

    MUSICMENU_DATA(arg0)->page = -1;
    arg0->unk74_7 = 0;
    MUSICMENU_DATA(arg0)->unk0 = -1;
    i = 0;
    func_8010A828(arg0, 9);
    if (cheat_isActive(CHEAT_5_JUKEBOX)) {
        func_80800930_chmusicmenu(arg0, 4);
    } else if (flag_getValue(FLAG_344_DIALOG_JRL_JUKEBOX_IS_BROKEN)) {
        func_80800930_chmusicmenu(arg0, 6);
    } else {
        func_80800930_chmusicmenu(arg0, 7);
    }
    while (D_808012A0_chmusicmenu[i] != 0x9A) {
        i++;
    }
    flag_setValue(FLAG_53E_JUKEBOX_SONG_SM_MAIN_UNLOCKED + i, flag_getValue(FLAG_043_CK_HAG_1_DEFEATED));
}

void func_80800DA4_chmusicmenu(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 4:
            if (func_8010C500(arg0)) {
                if (!flag_getValue(FLAG_3E1_JRL_JUKEBOX_FIRST_USED)) {
                    func_80800930_chmusicmenu(arg0, 5);
                    flag_setValueTrue(FLAG_3E1_JRL_JUKEBOX_FIRST_USED);
                } else if (controller_getHeldFrames(0, 1)) {
                    func_80800930_chmusicmenu(arg0, 5);
                }
            }
            break;
        case 2:
            if (arg0->unk64_19 && timer_reachedZero_dupe(&MUSICMENU_DATA(arg0)->unk14)) {
                func_80800560_chmusicmenu(arg0, arg0->unk74_7, 0.0f);
                arg0->unk64_19 = 0;
            }
        case 1:
            if (arg0->unk74_7) {
                if (comusic_isTrackQueued(arg0->unk74_7) && !arg0->unk64_19) {
                    func_80800400_chmusicmenu(arg0);
                }
                if (timer_reachedZero_dupe(&arg0->unk58)) {
                    func_80800000_chmusicmenu(arg0);
                }
            }
            _gcnewoption_entrypoint_0(actor_getAdditionalMem(arg0, 1));
            break;
        case 3:
            func_80800930_chmusicmenu(arg0, 4);
            break;
        case 7:
            if (func_8010C500(arg0)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1048_DIALOG_JOLLY_ROGER_JUKEBOX_BROKEN, 0xF, arg0->position, ZOOMBOX_SPRITE_6F_JAMJARS);
                flag_setValueTrue(FLAG_344_DIALOG_JRL_JUKEBOX_IS_BROKEN);
                func_80800930_chmusicmenu(arg0, 6);
            }
            break;
    }
}

void func_80800F50_chmusicmenu(Actor* arg0)
{
    func_80800714_chmusicmenu(arg0);
    if (arg0->unk70_10 == 1 || arg0->unk70_10 == 2) {
        _gcnewoption_entrypoint_6(arg0, 1);
    }
}

void func_80800F98_chmusicmenu(Actor* arg0, GraphicsBuffers* arg1)
{
    NewOptionMenu* option;

    if (!func_800EB854()) {
        if ((s32)arg0->unk70_10 < 6) {
            modelRender_setAppendageVisibility(1, 0);
            modelRender_setAppendageVisibility(2, 1);
        } else {
            modelRender_setAppendageVisibility(1, 1);
            modelRender_setAppendageVisibility(2, 0);
        }
        actor_draw(arg0, arg1);
    } else {
        option = actor_getAdditionalMem(arg0, 1);
        if (option != NULL) {
            _gcnewoption_entrypoint_1(option, arg1);
        }
    }
}

s32 func_80801040_chmusicmenu(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_20_OPTION_MENU_CALLBACK:
            func_8080079C_chmusicmenu(arg0, event_getPointer(), ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            return TRUE;
        case EVENT_32_PLAYER_GOTO_DONE:
            func_80800930_chmusicmenu(arg0, 1);
            return TRUE;
    }
    return FALSE;
}

ActorData* chmusicmenu_entrypoint_0(void)
{
    return &D_8080157C_chmusicmenu;
}
ActorData* chmusicmenu_entrypoint_1(void)
{
    return &D_808015C4_chmusicmenu;
}
// Listener actor: reacts to the jukebox dance message.
// Dancer actor: on message 0x6E picks one of 14 dance animations at random, without repeats.
s32 func_808010C4_chmusicmenu(Actor *actor, s32 msg, s32 data)
{
    s32 candidates[14];
    s32 anim_id;
    s32 i;
    s32 count;
    s32 active;
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            if (!cheat_isActive(5) || !flag_getValue(FLAG_0C0_JRL_MERRY_MAGGIE_RESCUED) || _glcutDll_entrypoint_20())
                actor_mark_delete(actor);
            else
                actor->unk64_16 = 0;
            return 1;
        case EVENT_6E_MUSIC_MENU_DANCE:
            active = data & 1;
            ((ByteBf65 *) actor)->f = (active & 1) | (((ByteBf65 *) actor)->f & ~1);
            if (active) {
                count = 0;
                if (actor->unk74_7 != 0x33) {
                    for (i = 0; i < 14; i++) {
                        if (!flag_getValue(i + JRL_JOLLYS_SPECIFIC_FLAG_1_DANCE_1_DONE))
                            candidates[count++] = i;
                    }
                    if (count == 0) {
                        for (i = 0; i < 14; i++) {
                            flag_setValueFalse(i + JRL_JOLLYS_SPECIFIC_FLAG_1_DANCE_1_DONE);
                        }
                        i = rand_iBounded(0, 14);
                    } else
                        i = candidates[rand_iBounded(0, count)];
                    anim_id = i + 1;
                    flag_setValueTrue(anim_id);
                    func_80102424(actor, anim_id);
                }
            }
            return 1;
        default:
            return 0;
    }
}

ActorData* chmusicmenu_entrypoint_2(void)
{
    return &D_8080160C_chmusicmenu;
}
