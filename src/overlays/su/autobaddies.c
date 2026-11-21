// Probably the map-load "auto baddies": spawns the always-present system actors (intro text, quiz,
// lens flare, Jiggywiggy etc.) when their conditions hold; entrypoint_1 broadcasts message 0x49.
#include "common.h"

extern u8 _chjiggygamenew_entrypoint_1[];
extern void _chbaddiesetup_entrypoint_4(void *, int, int, int, int);
extern void _suautobaddies_entrypoint_2(void);
extern void func_800C9DAC(f32, void (*)(void));
extern int _chlensflare_entrypoint_0(void);
extern void *_chbaddiesetup_entrypoint_8;
extern int func_800D395C(void);
extern int func_800DB9B0(void);
extern int _gcfrontend_entrypoint_3(int);
extern int func_800D035C(int);
int func_80800104_suautobaddies();
void func_80800194_suautobaddies();
s32 func_80800258_suautobaddies();
void func_80800298_suautobaddies();
void func_8080036C_suautobaddies();
void func_808003DC_suautobaddies();
int suautobaddies_entrypoint_3();

// Map-load hook: spawns the always-present system actors when their conditions hold.
int suautobaddies_entrypoint_0()
{
    func_80800104_suautobaddies();
    func_80800194_suautobaddies();
    func_80800258_suautobaddies();
    func_80800298_suautobaddies();
    func_8080036C_suautobaddies();
    func_808003DC_suautobaddies();
    suautobaddies_entrypoint_3();
    if (_gcsectionDll_entrypoint_3(_gcsectionDll_entrypoint_2(map_getCurrent()), 0x2000) != 0) {
        _chbaddiesetup_entrypoint_4((u8 *) &_chbaddiesetup_entrypoint_8, 0x374, 0, 0, 0);
    }
    if (func_800A9CD0() == 1) {
        _chbaddiesetup_entrypoint_0(&_chjiggygamenew_entrypoint_1);
    }
}

// Broadcasts message 0x49 (cutscene id) to all actors.
int suautobaddies_entrypoint_1()
{
    s32 iter[2];
    s32 cutscene_id;
    s32 actor;

    cutscene_id = _glcutDll_entrypoint_18();
    for (actor = actorList_getLast(iter); actor != 0; actor = actorList_getNext(iter)) {
        event_sendToActor(actor, 0x49, cutscene_id);
    }
}

// Spawns the intro text actor unless a cutscene, record/replay mode or a flag blocks it.
int func_80800104_suautobaddies()
{
    if (!_glcutDll_entrypoint_1()) {
        if (!flag_getValue(0x647)) {
            if (!func_800A9C98()) {
                if (!_gcintrotext_entrypoint_1()) {
                    if (!_glcutDll_entrypoint_19(0x6F)) {
                        if (!_glcutDll_entrypoint_20()) {
                            if (!_gclevel_entrypoint_4(0x40)) {
                                _chintrotext_entrypoint_2(0);
                            }
                        }
                    }
                }
            }
        }
    }
}

void func_80800194_suautobaddies(void)
{
    s32 map_id;

    map_id = map_getCurrent();
    if ((func_800DB9B0() == 0) && (_glcutDll_entrypoint_1() == 0) && (flag_getValue(0x647) == 0) &&
        (func_800A9C98() == 0) && (_gcsectionDll_entrypoint_4(map_id) != 0xD)) {
        // Game mode 1 or Spiral Mountain (0xAF)
        if ((func_800D3934() != 0) || (map_id == 0xAF)) {
            flag_setValueTrue(0x6A7);
            _chbaddiesetup_entrypoint_4((s32 *) &_chbaddiesetup_entrypoint_8, 0x153, 0, 0, 0);
            return;
        }
        flag_setValueFalse(0x6A7);
    }
}

s32 func_80800258_suautobaddies(void)
{
    if (flag_getValue(0x6B6) && func_800DB9B0()) {
        _suquiz_entrypoint_27();
    }
}

void func_80800298_suautobaddies(void)
{
    f32 origin[3];
    s32 map_id;

    // Spawns actor 0x174 at the origin, except in the credits and character parade.
    if (flag_getValue(0x650) != 0) {
        map_id = map_getCurrent();
        if ((map_id != 0x19C) && (map_id != 0x19D)) {
            ml_vec3f_clear(origin);
            func_80108474(0x174, origin, 0);
        }
    }
}

// Timed callback: hands over items 0x4B/0x4C, one per call.
void suautobaddies_entrypoint_2(void)
{
    if (inventory_getValue(0x4B)) {
        func_800D1864(0x4B, 0, 1);
        if (inventory_getValue(0x4C))
            func_800C9DAC(1.5f, _suautobaddies_entrypoint_2);
    } else {
        if (inventory_getValue(0x4C))
            func_800D1864(0x4C, 0, 1);
    }
}

void func_8080036C_suautobaddies(void)
{
    s32 map_id;
    map_id = map_getCurrent();
    // Pine Grove (0x154), MT Kickball 3 (0xCA) or flag 0x6E7: delayed item 0x4B/0x4C hand-over
    if (!func_800DB9B0() && (map_id == 0x154 || map_id == 0xCA || flag_getValue(0x6E7))) {
        flag_setValueFalse(0x6E7);
        func_800C9DAC(1.5f, _suautobaddies_entrypoint_2);
    }
}

void func_808003DC_suautobaddies()
{
    if (_chlensflare_entrypoint_0()) {
        _chbaddiesetup_entrypoint_4(&_chbaddiesetup_entrypoint_8, 0x3FE, 0, 0, 0);
    }
}

// Spawns actor 0x524 when 90 jiggies are collected.
int suautobaddies_entrypoint_3()
{
    if (!func_800D395C()) {
        if (!func_800DB9B0() && !_gcfrontend_entrypoint_3(0x85) && func_800D035C(1) == 0x5A) {
            _chbaddiesetup_entrypoint_4(&_chbaddiesetup_entrypoint_8, 0x524, 0, 0, 0);
        }
    }
}
