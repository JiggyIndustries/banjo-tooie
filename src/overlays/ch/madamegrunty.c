#include "ch/madamegrunty.h"

typedef struct {
    /* 0x00 */ s16 item;
    /* 0x02 */ s16 ability;
    /* 0x04 */ s16 amount;
    /* 0x08 */ f32 weight;
} MadameGruntyPrize;

typedef struct {
    /* 0x00 */ SfxId sfx;
    /* 0x04 */ f32 time;
    /* 0x08 */ f32 pitch;
} MadameGruntySound;

void func_80800200_chmadamegrunty(Actor* this);
void func_808002BC_chmadamegrunty(Actor* this);
void func_808003B0_chmadamegrunty(Actor* this);
void func_80800460_chmadamegrunty(Actor* this);
s32 func_80800564_chmadamegrunty(Actor* this);
void func_80800670_chmadamegrunty(Actor* this);
void func_80800784_chmadamegrunty(Actor* this, s32 textId, s32 arg2);
void func_8080082C_chmadamegrunty(Actor* this, s32 state);
s32 func_80800898_chmadamegrunty(f32 time, f32 prev, f32 mark);
s32 func_808008D4_chmadamegrunty(Actor* this);
void func_808009AC_chmadamegrunty(Actor* this, SfxId sfx, f32 pitch);

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_8080005C_chmadamegrunty(Actor* this);
void func_80800018_chmadamegrunty(Actor* this);
s32 func_80800198_chmadamegrunty(Actor* this, s32 msg, s32 arg2);
void func_80800A30_chmadamegrunty(Actor* this);

MadameGruntyPrize D_80800AF0_chmadamegrunty[8] = {{-1, -1, 0, 0.01f}, {ITEM_40_NORMAL_EGGS, ABILITY_31_EGGS_NORMAL, 20, 0.11f}, {ITEM_41_FIRE_EGGS, ABILITY_2C_EGGS_FIRE, 5, 0.11f}, {ITEM_43_GRENADE_EGGS, ABILITY_2D_EGGS_GRENADE, 5, 0.11f},
    {ITEM_46_RED_FEATHER, ABILITY_09_BK_FLYING, 10, 0.11f}, {ITEM_47_GOLD_FEATHER, ABILITY_12_BK_WONDERWING, 5, 0.11f}, {-1, -1, 1, 0.11f}, {-1, -1, -1, 0.33f}};
ActorData D_80800B50_chmadamegrunty = {MARKER_1AC_MADAME_GRUNTY_CONTROLLER, PROP_14F_MADAME_GRUNTY_CONTROLLER, 0, 1, NULL, func_8080005C_chmadamegrunty, func_80105834, func_8010A730,
    0x7D0, 0, 0.0f, 0, 0, {{0, 1}}, NULL, NULL, 0, 0, func_80800018_chmadamegrunty,
    actor_new, {{-32768, 9730}}, func_80800198_chmadamegrunty, NULL};
ActorData D_80800B98_chmadamegrunty = {MARKER_0AC_DOOR, PROP_3D4_WW_MADAME_GRUNTY_DOOR, ASSET_701_MODEL_WW_MADAME_GRUNTY_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800A30_chmadamegrunty, actor_new,
    {{-32768, 11266}}, _chdoor_eventHandler, NULL};
MadameGruntySound D_80800BE0_chmadamegrunty[9] = {{SFX_415_HITTING_AN_ENEMY_1, 0.1f, 0.9f}, {SFX_417_HITTING_AN_ENEMY_3, 0.15f, 0.9f}, {SFX_427_BANJO_AYE_1, 0.2f, 1.0f}, {SFX_40D_BEAK_BUSTER_GROUND, 0.35f, 1.0f},
    {SFX_424_BANJO_WOAH, 0.45f, 1.0f}, {SFX_415_HITTING_AN_ENEMY_1, 0.6f, 1.0f}, {SFX_417_HITTING_AN_ENEMY_3, 0.65f, 1.0f}, {SFX_423_BANJO_AGHOAA, 0.7f, 1.0f},
    {SFX_492_GRUNTY_LAUGH_4, 0.85f, 1.0f}};
s16 D_80800C4C_chmadamegrunty[10] = {2, 24, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chmadamegrunty_entrypoint_0(void)
{
    return &D_80800B50_chmadamegrunty;
}
ActorData* chmadamegrunty_entrypoint_1(void)
{
    return &D_80800B98_chmadamegrunty;
}
void func_80800018_chmadamegrunty(Actor* this)
{
    if (flag_getValue(FLAG3_A02_WW_MADAME_GRUNTY_TENT_CLOSED)) {
        func_80101FDC(this, 7);
        this->unk58 = 20.0f;
    }
}

void func_8080005C_chmadamegrunty(Actor* this)
{
    switch (this->unk70_10) {
        case 1:
            func_80800200_chmadamegrunty(this);
            break;

        case 2:
        case 3:
        case 4:
            break;

        case 5:
            if (!func_808008D4_chmadamegrunty(this)) {
                character_affectCurrentHealth(character_getActiveIndex(), -1);
                func_808003B0_chmadamegrunty(this);
            }
            break;

        case 6:
            if (timer_reachedZero(&this->unk58)) {
                func_8080082C_chmadamegrunty(this, this->unk64_20 ? 7 : 1);
                this->unk64_20 = FALSE;
            }
            break;

        case 7:
            if (timer_reachedZero_dupe(&this->unk58)) {
                if (_subaddiedialog_entrypoint_16() && _subaddiedialog_entrypoint_11(this->unk0, ASSET_10CB_DIALOG_MADAME_GRUNTY_TENT_OPEN, 0, NULL, ZOOMBOX_SPRITE_43_MADAME_GRUNTY)) {
                    func_8080082C_chmadamegrunty(this, 1);
                    event_sendToActorsOfType(PROP_3D4_WW_MADAME_GRUNTY_DOOR, EVENT_07_ACTIVATE, 0);
                    _subaddieDll_entrypoint_4(this, 0);
                }
            }
            break;
    }
}

s32 func_80800198_chmadamegrunty(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800784_chmadamegrunty(this, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_32_PLAYER_GOTO_DONE:
            func_80800460_chmadamegrunty(this);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800200_chmadamegrunty(Actor* this)
{
    s32 index = character_getActiveIndex();

    if (func_800F6438(index) && func_800F6478(index)) {
        if (func_8010C500(this) && !character_includedInTransformMask(index, ALLOW_CLOCKWORK)) {
            func_800F497C(index);
            func_800F49D4(index, actor_sendGotoDone, this->unk0);
            func_800F4AC0(index, this->position, 170.0f);
            func_8080082C_chmadamegrunty(this, 2);
            _capod_entrypoint_13(this->unk0, NULL, 0xAE, 0x20);
        }
    }
}

void func_808002BC_chmadamegrunty(Actor* this)
{
    f32 position[3];

    ml_vec3f_getVecFromYaw(position, this->rotation[1], 400.0f);
    ml_vec3f_add(position, this->position);
    func_800F82D4(character_getActiveIndex(), 0);
    func_800F497C(character_getActiveIndex());
    func_800F49D4(character_getActiveIndex(), actor_sendGotoDone, this->unk0);
    func_800F4AC0(character_getActiveIndex(), position, 170.0f);
    func_8080082C_chmadamegrunty(this, 4);
    this->unk64_20 = rand_percentChance(0.25f);
    if (this->unk64_20) {
        event_sendToActorsOfType(PROP_3D4_WW_MADAME_GRUNTY_DOOR, EVENT_08_DEACTIVATE, 0);
    }
    _capod_entrypoint_14();
}

void func_808003B0_chmadamegrunty(Actor* this)
{
    func_800F82D4(character_getActiveIndex(), 0);
    func_800F7C0C(character_getActiveIndex(), 0x44, this->rotation[1]);
    func_8080082C_chmadamegrunty(this, 6);
    this->unk58 = 1.5f;
    this->unk64_20 = rand_percentChance(0.25f);
    if (this->unk64_20) {
        event_sendToActorsOfType(PROP_3D4_WW_MADAME_GRUNTY_DOOR, EVENT_08_DEACTIVATE, 0);
    }
    _capod_entrypoint_14();
}

void func_80800460_chmadamegrunty(Actor* this)
{
    switch (this->unk70_10) {
        case 2:
            if (!character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK)) {
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_10A0_DIALOG_MADAME_GRUNTY_REFUSE, 0xF, NULL, ZOOMBOX_SPRITE_43_MADAME_GRUNTY);
                func_8080082C_chmadamegrunty(this, 3);
            } else {
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_109F_DIALOG_MADAME_GRUNTY_MEET, 0xF, NULL, ZOOMBOX_SPRITE_43_MADAME_GRUNTY);
                func_8080082C_chmadamegrunty(this, 3);
            }
            func_800F82D4(character_getActiveIndex(), 2);
            break;

        case 4:
            func_8080082C_chmadamegrunty(this, this->unk64_20 ? 7 : 1);
            this->unk64_20 = FALSE;
            break;
    }
}

s32 func_80800564_chmadamegrunty(Actor* this)
{
    MadameGruntyPrize* prize;
    f32 total;
    f32 sum;
    f32 pick;
    s32 i;

    total = 0.0f;
    sum = 0.0f;
    for (prize = D_80800AF0_chmadamegrunty; prize < D_80800AF0_chmadamegrunty + 8; prize++) {
        if (prize->ability == -1 || ability_getValue(prize->ability)) {
            total += prize->weight;
        }
    }
    pick = rand_fBounded(0.0f, total);
    for (i = 0; i < 8; i++) {
        if (D_80800AF0_chmadamegrunty[i].ability == -1 || ability_getValue(D_80800AF0_chmadamegrunty[i].ability)) {
            sum += D_80800AF0_chmadamegrunty[i].weight;
            if (pick <= sum) {
                this->unk50s = i;
                return i + 0x10A1;
            }
        }
    }
    return 0;
}

void func_80800670_chmadamegrunty(Actor* this)
{
    f32 position[3];
    s32 prize;

    prize = this->unk50s;
    ml_vec3f_copy(position, this->position);
    ml_translateAngleDist(position, this->rotation[1], 400.0f);
    switch (prize) {
        case 0:
            cheat_setTypeable(6);
            func_800FC660(0xE);
            _subaddiedialog_entrypoint_11(this->unk0, ASSET_10A9_DIALOG_MADAME_GRUNTY_SECRET_CHEAT, 0xE, NULL, ZOOMBOX_SPRITE_43_MADAME_GRUNTY);
            break;

        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            inventory_addValue(D_80800AF0_chmadamegrunty[prize].item, D_80800AF0_chmadamegrunty[prize].amount);
            func_808002BC_chmadamegrunty(this);
            break;

        case 6:
            character_affectCurrentHealth(character_getActiveIndex(), 1);
            func_808002BC_chmadamegrunty(this);
            break;

        case 7:
            func_80101FDC(this, 5);
            this->unk58 = 4.0f;
            break;
    }
}

void func_80800784_chmadamegrunty(Actor* this, s32 textId, s32 arg2)
{
    switch (textId) {
        case ASSET_109F_DIALOG_MADAME_GRUNTY_MEET:
            _subaddiedialog_entrypoint_11(this->unk0, func_80800564_chmadamegrunty(this), 0xE, NULL, ZOOMBOX_SPRITE_43_MADAME_GRUNTY);
            break;

        case ASSET_10A9_DIALOG_MADAME_GRUNTY_SECRET_CHEAT:
            func_808002BC_chmadamegrunty(this);
            break;

        case ASSET_10A0_DIALOG_MADAME_GRUNTY_REFUSE:
            func_808002BC_chmadamegrunty(this);
            break;

        case ASSET_10CA_DIALOG_MADAME_GRUNTY_TENT_CLOSED:
        case ASSET_10CB_DIALOG_MADAME_GRUNTY_TENT_OPEN:
            break;

        default:
            func_80800670_chmadamegrunty(this);
            break;
    }
}

void func_8080082C_chmadamegrunty(Actor* this, s32 state)
{
    func_80101FDC(this, state);
    if (state == 7) {
        _subaddieDll_entrypoint_4(this, 1);
        this->unk58 = 60.0f;
        _subaddiedialog_entrypoint_11(this->unk0, ASSET_10CA_DIALOG_MADAME_GRUNTY_TENT_CLOSED, 4, NULL, ZOOMBOX_SPRITE_43_MADAME_GRUNTY);
    }
}

s32 func_80800898_chmadamegrunty(f32 time, f32 prev, f32 mark)
{
    if (time <= mark && mark < prev) {
        return TRUE;
    }
    return FALSE;
}

s32 func_808008D4_chmadamegrunty(Actor* this)
{
    f32 prev;
    s32 done;
    s32 i;

    prev = this->unk58;
    done = timer_reachedZero(&this->unk58);
    for (i = 0; i < 9; i++) {
        if (func_80800898_chmadamegrunty(this->unk58, prev, ml_map_f(D_80800BE0_chmadamegrunty[i].time, 0.0f, 1.0f, 4.0f, 0.0f))) {
            func_808009AC_chmadamegrunty(this, D_80800BE0_chmadamegrunty[i].sfx, D_80800BE0_chmadamegrunty[i].pitch);
        }
    }
    return !done;
}

void func_808009AC_chmadamegrunty(Actor* this, SfxId sfx, f32 pitch)
{
    u8 id;

    id = _subaddieaudioquick_entrypoint_1(this, this->position);
    sfxsource_runCommandList(id, this->position, D_80800C4C_chmadamegrunty);
    sfxsource_setSfxId(id, sfx);
    sfxsource_setPitch(id, rand_fBounded(-0.05f, 0.05f) + pitch);
    func_800C3BDC(id);
}

void func_80800A30_chmadamegrunty(Actor* this)
{
    if (_chdoormake_entrypoint_3(this, 0.0f, 90.0f, this->scale * 200.0f, 0x2812, FLAG3_A02_WW_MADAME_GRUNTY_TENT_CLOSED)) {
        _chdoormake_entrypoint_5(this, 1.0f);
        _chdoormake_entrypoint_7(this, 1.0f);
    }
}
