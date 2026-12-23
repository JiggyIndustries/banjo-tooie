#include "su/autobaddies.h"

void func_80800104_suautobaddies(void);
void func_80800194_suautobaddies(void);
void func_80800258_suautobaddies(void);
void func_80800298_suautobaddies(void);
void func_8080036C_suautobaddies(void);
void func_808003DC_suautobaddies(void);

void suautobaddies_entrypoint_0(void)
{
    func_80800104_suautobaddies();
    func_80800194_suautobaddies();
    func_80800258_suautobaddies();
    func_80800298_suautobaddies();
    func_8080036C_suautobaddies();
    func_808003DC_suautobaddies();
    suautobaddies_entrypoint_3();
    if (_gcsectionDll_entrypoint_3(_gcsectionDll_entrypoint_2(map_getCurrent()), 0x2000))
    {
        _chbaddiesetup_entrypoint_4((void (*)()) _chbaddiesetup_entrypoint_8, 0x374, 0, 0, 0);
    }
    if (demo_getState() == DEMO_1_JIGGYWIGGY)
    {
        _chbaddiesetup_entrypoint_0(&_chjiggygamenew_entrypoint_1);
    }
}

void suautobaddies_entrypoint_1(void)
{
    Actor* actor;
    s32 index;
    s32 data;

    data = _glcutDll_entrypoint_18();
    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index))
    {
        event_sendToActor(actor, EVENT_49_MAP_LOADED, data);
    }
}

void func_80800104_suautobaddies(void)
{
    if (!_glcutDll_entrypoint_1() && !flag_getValue(FLAG2_647_UNKNOWN) && !demo_isActive() && !_gcintrotext_entrypoint_1() && !_glcutDll_entrypoint_19(0x6F) && !_glcutDll_entrypoint_20() && !_gclevel_entrypoint_4(0x40))
    {
        _chintrotext_entrypoint_2(0);
    }
}

void func_80800194_suautobaddies(void)
{
    s32 map;

    map = map_getCurrent();
    if (!func_800DB9B0() && !_glcutDll_entrypoint_1() && !flag_getValue(FLAG2_647_UNKNOWN) && !demo_isActive() && _gcsectionDll_entrypoint_4(map) != LEVEL_D_CUTSCENE)
    {
        if (game_isBottlesRevenge() || map == MAP_AF_SM_SPIRAL_MOUNTAIN)
        {
            flag_setValueTrue(FLAG2_6A7_EVIL_SPIRIT_ACTIVE);
            _chbaddiesetup_entrypoint_4((void (*)()) _chbaddiesetup_entrypoint_8, PROP_153_EVIL_SPIRIT, 0, 0, 0);
        }
        else
        {
            flag_setValueFalse(FLAG2_6A7_EVIL_SPIRIT_ACTIVE);
        }
    }
}

void func_80800258_suautobaddies(void)
{
    if (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE) && func_800DB9B0())
    {
        _suquiz_entrypoint_27();
    }
}

void func_80800298_suautobaddies(void)
{
    f32 position[3];
    s32 map;

    if (flag_getValue(FLAG2_650_CREDITS_STARTING))
    {
        map = map_getCurrent();
        if (map != MAP_19C_CS_CREDITS && map != MAP_19D_CS_CHARACTER_PARADE)
        {
            ml_vec3f_clear(position);
            actor_spawnWithYaw_f32(PROP_174_CREDITS, position, 0);
        }
    }
}

void suautobaddies_entrypoint_2(void)
{
    if (inventory_getValue(ITEM_4B_BURGER))
    {
        inventory_setValueWithHud(ITEM_4B_BURGER, 0, 1);
        if (inventory_getValue(ITEM_4C_FRIES))
        {
            timedFunc_set_0(1.5f, &_suautobaddies_entrypoint_2);
        }
    }
    else if (inventory_getValue(ITEM_4C_FRIES))
    {
        inventory_setValueWithHud(ITEM_4C_FRIES, 0, 1);
    }
}

void func_8080036C_suautobaddies(void)
{
    s32 map;

    map = map_getCurrent();
    if (!func_800DB9B0())
    {
        if (map == MAP_154_IOH_PINE_GROVE || map == MAP_CA_GGM_FUEL_DEPOT || flag_getValue(FLAG2_6E7_TRAIN_DEPARTING_WW))
        {
            flag_setValueFalse(FLAG2_6E7_TRAIN_DEPARTING_WW);
            timedFunc_set_0(1.5f, &_suautobaddies_entrypoint_2);
        }
    }
}

void func_808003DC_suautobaddies(void)
{
    if (_chlensflare_entrypoint_0())
    {
        _chbaddiesetup_entrypoint_4((void (*)()) _chbaddiesetup_entrypoint_8, 0x3FE, 0, 0, 0);
    }
}

void suautobaddies_entrypoint_3(void)
{
    if (!game_isReplayMinigame() && !func_800DB9B0() && !_gcfrontend_entrypoint_3(0x85) && collectable_getCollectedTotal(TYPE_1_JIGGY) == 0x5A)
    {
        _chbaddiesetup_entrypoint_4((void (*)()) _chbaddiesetup_entrypoint_8, 0x524, 0, 0, 0);
    }
}
