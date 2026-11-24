#include "ch/factory/toxicpools.h"

typedef struct {
    /* 0x00 */ s16 wibble;
    /* 0x02 */ s16 state;
    /* 0x04 */ f32 timer;
} ToxicPoolsSwitchMem;

typedef struct {
    /* 0x00 */ s16 id;
    /* 0x04 */ f32 position[3];
    /* 0x10 */ f32 respawn[3];
} ToxicPoolsEntry;

typedef struct {
    /* 0x00 */ s16 current;
    /* 0x02 */ s16 count;
    /* 0x04 */ ToxicPoolsEntry entries[8];
} ToxicPoolsMem;

void func_80800270_chfactorytoxicpools(Actor* this);
void func_808004A4_chfactorytoxicpools(Actor* this);
void func_80800898_chfactorytoxicpools(Actor* this);

// TU-NOTE: the .data tables below are defined in this file because IDO's assembler
// schedules the functions they point to differently otherwise. Values come from the ROM.
extern u8 D_8011A270[];

void func_808000D0_chfactorytoxicpools(Actor* this);
void func_80800024_chfactorytoxicpools(Actor* this);
s32 func_80800190_chfactorytoxicpools(Actor* this, s32 msg, s32 arg2);
void func_80800338_chfactorytoxicpools(Actor* this);
void func_808002B8_chfactorytoxicpools(Actor* this);
s32 func_808003DC_chfactorytoxicpools(Actor* this, s32 msg, s32 arg2);
void func_80800670_chfactorytoxicpools(Actor* this);
void func_8080057C_chfactorytoxicpools(Actor* this);

ActorData D_80800940_chfactorytoxicpools = {835, 964, 0x7C1, 1, D_8011A270, func_808000D0_chfactorytoxicpools, func_80102EC0,
    func_80101870, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 8, func_80800024_chfactorytoxicpools,
    func_80107C2C, {{-32760, 11282}}, func_80800190_chfactorytoxicpools, 0, 0};
ActorData D_80800988_chfactorytoxicpools = {835, 965, 0x749, 1, (void *)0x8011A298, func_80800338_chfactorytoxicpools, func_80102EC0,
    func_80101870, 0, 0, 0.0f, 0, 0, {{0, 2060}}, NULL, _chswitch_entrypoint_0, 0,
    8, func_808002B8_chfactorytoxicpools, func_80107C2C, {{-32760, 9232}}, func_808003DC_chfactorytoxicpools,
    0, 0};
ActorData D_808009D0_chfactorytoxicpools = {52, 1074, 0, 1, NULL, func_80800670_chfactorytoxicpools, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0xE4, 0, func_8080057C_chfactorytoxicpools,
    func_80107C2C, {{-32768, 9730}}, NULL, 0, 0};
s32 D_80800A18_chfactorytoxicpools[8] = {0x13056A, 0x18000A, 0xC0000C, 1843, 0xC0010C, 0x150033, 0x74C0080, 0x140000};
s32 D_80800A38_chfactorytoxicpools[15] = {0x1D095C, 0x2C0000, 0x1E0000, 60, 27, 0xA0014, 0x220019, 0x33000C, 0x190015, 0x3300CC,
    0xB0014, 0x780014, 0xFFFB002B, 0x1CC0233, 0};
s32 D_80800A74_chfactorytoxicpools[15] = {0x1D09DD, 0x1B002B, 0x46002D, 0x1D0030, 0xB0012, 0x2D001E, 32, 0xC6FF97A5, 0x160200,
    0x150033, 0xB3002B, 0x2020268, 0x2200CC, 0x13301CC, 0x2330000};
s32 D_80800AB0_chfactorytoxicpools[6] = {0x1304DC, 0xD0100, 0x14C0015, 128, 0x660002, 0};
f32 D_80800AC8_chfactorytoxicpools[3] = {0.0f, -1.3e+02f, 0.0f};

ActorData* chfactorytoxicpools_entrypoint_0()
{
    return &D_80800940_chfactorytoxicpools;
}
ActorData* chfactorytoxicpools_entrypoint_1()
{
    return &D_80800988_chfactorytoxicpools;
}
ActorData* chfactorytoxicpools_entrypoint_2()
{
    return &D_808009D0_chfactorytoxicpools;
}
void func_80800024_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;
    s32 drained;

    mem = actor_getAdditionalMem(this, 1);
    drained = flag_getValue(FLAG_18E_UNK);
    if (_chswitch_entrypoint_7(this, FLAG_18E_UNK)) {
        func_80103110(this, 0);
    }
    mem->timer = 8.0f;
    mem->wibble = drained ? 900 : 0;
    mem->state = drained ? 2 : 0;
    if (drained) {
        actor_disableCollision(this);
    }
}

void func_808000D0_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;
    s32 done;

    mem = actor_getAdditionalMem(this, 1);
    switch (mem->state) {
        case 0:
            _chswitch_entrypoint_6(this);
            break;

        case 1:
            done = timer_reachedZero(&mem->timer);
            mem->wibble = func_800F12D4(mem->timer, 0.0f, 8.0f, 900.0f, 0.0f);
            if (done) {
                mem->state = 2;
                func_80103110(this, 0);
            }
            break;
    }
    func_80800270_chfactorytoxicpools(this);
}

s32 func_80800190_chfactorytoxicpools(Actor* this, s32 msg, s32 arg2)
{
    ToxicPoolsSwitchMem* mem;

    switch (msg) {
        case 7:
            mem = actor_getAdditionalMem(this, 1);
            func_80103110(this, 1);
            actor_disableCollision(this);
            mem->state = 1;
            _capod_entrypoint_13(this->unk0, NULL, 0, 0x10);
            func_800C4AF0(this->position, D_80800A18_chfactorytoxicpools);
            break;

        case 0x95:
            _idworldmake_entrypoint_1(func_800BEA88(1), 0x659, 1, 1);
            func_80800270_chfactorytoxicpools(this);

        default:
            return _chswitch_entrypoint_10(this, msg, arg2);
    }
    return TRUE;
}

void func_80800270_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;

    mem = actor_getAdditionalMem(this, 1);
    _idwibble_entrypoint_5(_idworld_entrypoint_4(func_800BEA88(1), 1), mem->wibble);
}

void func_808002B8_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;
    s32 drained;

    mem = actor_getAdditionalMem(this, 1);
    drained = flag_getValue(FLAG_166_UNK);
    _chswitch_entrypoint_14(this, FLAG_166_UNK);
    mem->timer = 1.0f;
    mem->state = drained ? 2 : 0;
    if (drained) {
        actor_disableCollision(this);
    }
    func_80105010(this);
}

void func_80800338_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsSwitchMem* mem;

    mem = actor_getAdditionalMem(this, 1);
    switch (mem->state) {
        case 0:
            _chswitch_entrypoint_13(this);
            break;

        case 1:
            if (timer_reachedZero(&mem->timer)) {
                func_80103110(this, 0);
                mem->state = 2;
                func_800F82D4(character_getActiveIndex(), 0);
                _capod_entrypoint_13(this->unk0, NULL, 0x12, 0x2030);
            }
            break;
    }
}

s32 func_808003DC_chfactorytoxicpools(Actor* this, s32 msg, s32 arg2)
{
    ToxicPoolsSwitchMem* mem;

    switch (msg) {
        case 0x95:
            func_808004A4_chfactorytoxicpools(this);
            break;

        case 7:
            mem = actor_getAdditionalMem(this, 1);
            func_80103110(this, 1);
            actor_disableCollision(this);
            mem->state = 1;
            func_800F8300(character_getActiveIndex(), 2, this->position);
            break;

        case 0xB:
            _capod_entrypoint_14();
            _glcutDll_entrypoint_6(MAP_1A7_JRL_JOLLY_ROGERS_LAGOON, 0x2A);
            return 4;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808004A4_chfactorytoxicpools(Actor* this)
{
    s32 id;

    id = func_800BEA88(1);
    if (id) {
        _idworldmake_entrypoint_1(id, 0x7D, 2, 1);
        _glid_entrypoint_0(id, 2, _chfactorytoxicpools_entrypoint_3, this->unk0);
    }
}

void chfactorytoxicpools_entrypoint_3(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    Vtx* end;
    s16 offset;

    offset = flag_getValue(FLAG_166_UNK) ? -300 : 0;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.ob[1] = src->v.ob[1] + offset;
    }
}

void func_8080057C_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsMem* mem;
    Prop* props[8];
    s32 i;
    f32 pos[3];

    mem = actor_getAdditionalMem(this, 0);
    mem->count = _gccubesearch_entrypoint_9(0x154, props, 8);
    for (i = 0; i < mem->count; i++) {
        ml_vec3s_to_vec3f(pos, props[i]->position);
        mem->entries[i].id = func_800CBC3C(pos);
        ml_vec3f_clear(mem->entries[i].respawn);
        ml_vec3f_copy(mem->entries[i].position, pos);
    }
    mem->current = -1;
    this->unk58 = 1.2f;
}

void func_80800670_chfactorytoxicpools(Actor* this)
{
    ToxicPoolsMem* mem;
    s32 character;
    s32 i;
    s32 state;
    f32 pos[3];
    f32 height;
    s32 result;
    s32 onGround;

    mem = actor_getAdditionalMem(this, 0);
    switch (this->unk70_10) {
        case 1:
            character = character_getActiveIndex();
            if (func_800F6A38(character)) {
                state = func_800F5C94(character);
                result = func_800F5D18(character);
                if (state != 0xC && state != 0xE && result && timer_reachedZero(&this->unk58)) {
                    func_800F7D90(character, 0x52, mem->entries[mem->current].respawn, 1);
                    func_80101FDC(this, 2);
                    func_80800898_chfactorytoxicpools(this);
                    this->unk58 = 2.5f;
                }
            } else {
                character_getCoords(character, pos);
                for (i = 0; i < mem->count; i++) {
                    height = character_getGroundHeight(character);
                    onGround = height != -18000.0f;
                    if (onGround) {
                        pos[1] = height;
                    } else {
                        pos[1] = mem->entries[i].respawn[1];
                    }
                    if (func_800CC338(pos, mem->entries[i].id, 0) != -1) {
                        if (!onGround) {
                            ml_vec3f_copy(mem->entries[i].respawn, mem->entries[i].position);
                        } else {
                            ml_vec3f_copy(mem->entries[i].respawn, pos);
                        }
                        mem->current = i;
                    }
                }
                this->unk58 = 1.2f;
            }
            break;

        case 2:
            if (timer_reachedZero(&this->unk58) && character_getCurrentHealth(character_getActiveIndex()) > 0) {
                func_80101FDC(this, 1);
                this->unk58 = 1.2f;
            }
            break;
    }
}

void func_80800898_chfactorytoxicpools(Actor* this)
{
    f32 pos[3];
    f32 coords[3];

    character_getCoords(character_getActiveIndex(), coords);
    func_800BBCB8(coords, NULL, 1.0f, 8, D_80800A38_chfactorytoxicpools);
    ml_vec3f_sum(pos, coords, D_80800AC8_chfactorytoxicpools);
    func_800BBCB8(coords, pos, 1.0f, 4, D_80800A74_chfactorytoxicpools);
    _subaddieaudioquick_entrypoint_2(this, coords, D_80800AB0_chfactorytoxicpools);
}
