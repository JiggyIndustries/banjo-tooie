#include "ch/loggo.h"

#define LOGGO_DATA(a) ((LoggoData*)((a)->actorData))

void func_80800398_chloggo(Actor* this);
void func_80800460_chloggo(Actor* this);

extern void _bsbabykaz_entrypoint_11();

void func_808000AC_chloggo(Actor* this);
void func_80800018_chloggo(Actor* this);
s32 func_808001B8_chloggo(Actor* this, s32 msg, s32 arg2);
void func_808004F8_chloggo(Actor* this);
s32 func_80800528_chloggo(Actor* this, s32 msg, s32 arg2);

s32 D_808005E0_chloggo[12] = {1, 0x13410100, 1025, 0x13420200, 512, 0x13810100, 512, 0x13830200, 1024, 0x13820100,
    0xFFFEDFFF, 0x120B0300};
s32 D_80800610_chloggo[4] = {1537, 0x13680200, 0xFFFEDFFF, 0x120B0300};
u32 D_80800620_chloggo[10] = {0x0,       0x0,        0x3F4CCCCD, 0x2380000,  0x3F4CCCCD,
                              0x2380000, 0x3F4CCCCD, 0x2380000,  0x3F4CCCCD, 0x2380000};
ActorData D_80800648_chloggo = {173, 1077, 0x63E, 1, D_80800620_chloggo, func_808000AC_chloggo, func_80105834, func_80101870,
    0, 0, 2.5f, 0, 0, {{16384, 2316}}, NULL, func_80108ED0, 0, 0, func_80800018_chloggo,
    func_80107C2C, {{-32768, 9362}}, func_808001B8_chloggo, 0, 0};
int D_80800690_chloggo[18] = {0x1560436,
                              0x7AF0001,
                              0x0,
                              (u32) func_80102EC0,
                              (u32) func_80105834,
                              (u32) func_80101870,
                              0x0,
                              0x0,
                              0x1810000,
                              0x40000800,
                              0x0,
                              (u32) func_80108ED0,
                              0x0,
                              (u32) func_808004F8_chloggo,
                              (u32) func_80107C2C,
                              (u32) _bsbabykaz_entrypoint_11,
                              (u32) func_80800528_chloggo,
                              0x0};
s32 D_808006D8_chloggo[4] = {0x1690000, 0x12C00AD, 12, 0x23C0200};
s32 D_808006E8_chloggo[4] = {0x13042B, 0xA0080, 0x180002, 0};
u32 D_808006F8_chloggo[6] = {0x130627, 0x10190, 0x3E8000D, 0xF3010C, 0x1655F0, 0};
u32 D_80800710_chloggo[6] = {0x1305C1, 0x10190, 0x3E8000D, 0x1A601C0, 0x162EE0, 0};
u32 D_80800728_chloggo[6] = {0x130555, 0x10190, 0x3E8000D, 0xF3010C, 0x161F40, 0};
u32 D_80800740_chloggo[8] = {0x130556, 0x10190, 0x3E8000D, 0xF3010C, 0x161F40, 0, 0, 0};

ActorData* chloggo_entrypoint_0()
{
    return &D_80800648_chloggo;
}
ActorData* chloggo_entrypoint_1()
{
    return &D_80800690_chloggo;
}
void func_80800018_chloggo(Actor* this)
{
    ml_vec3s_to_vec3f(LOGGO_DATA(this)->spawnPosition, _gccubesearch_entrypoint_0(PROP_201_CHEATOPAGE_SPAWN, this)->position);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(this, 4);
    } else if (collectable_isSpawned(0x10, TYPE_4_CHEATO)) {
        actor_disableCollision(this);
    } else {
        actor_setCollision(this, flag_getValue(FLAG_169_UNK));
    }
}

void func_808000AC_chloggo(Actor* this)
{
    switch (this->unk70_10) {
        case 1:
            func_80800460_chloggo(this);
            if (collectable_isSpawned(0x10, TYPE_4_CHEATO)) {
                _subaddiedialog_entrypoint_8(this, this->position, (s32)D_808006D8_chloggo, (s32)D_80800610_chloggo, 2);
            } else {
                _subaddiedialog_entrypoint_8(this, this->position, (s32)D_808006D8_chloggo, (s32)D_808005E0_chloggo, 6);
            }
            break;

        case 2:
        case 4:
            func_80800460_chloggo(this);
            break;

        case 3:
            if (func_800F52B8(character_getActiveIndex(), this->unk0) != 0xB) {
                func_80800398_chloggo(this);
            }
            break;
    }
    this->unk94_30 = FALSE;
}

s32 func_808001B8_chloggo(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (((s16*)&arg2)[0]) {
                case 0x1343:
                case 0x1380:
                    collectable_spawnItem(0x10, TYPE_4_CHEATO, LOGGO_DATA(this)->spawnPosition, 1, NULL);
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808006E8_chloggo);
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(this->unk0, NULL, 6, 0x2030);
                    break;

                case 0x1367:
                    _capod_entrypoint_14();
                    func_80102424(this, 1);
                    break;

                default:
                    if (_subaddiedialog_entrypoint_9(this, ((s16*)&arg2)[0], (s32)D_808005E0_chloggo, 6) == 1) {
                        actor_enableCollision(this);
                    }
                    func_80102424(this, 1);
                    break;
            }
            break;

        case EVENT_3E_ACTOR_TOUCHED:
            if ((*(Unk80132ED0**)&arg2)->unk18_16) {
                return FALSE;
            }
            if (func_800F52B8((*(Unk80132ED0**)&arg2)->unk18_5, this->unk0) == 0xB && this->unk70_10 != 3) {
                func_80102424(this, 3);
            }
            break;

        case 0x40:
            func_80800398_chloggo(this);
            break;

        case 0xB:
            if (arg2 == 6) {
                _subaddiedialog_entrypoint_11(this->unk0, 0x1367, 6, this->position, 0xAD);
            }
            return 3;

        case EVENT_91_ACTOR_STOOD_ON:
            this->unk94_30 = TRUE;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800398_chloggo(Actor* this)
{
    f32 pos[3];
    s32 text;
    s32 chr;

    chr = character_getActiveIndex();
    ml_vec3f_copy(pos, this->position);
    ml_translateAngleDist(pos, this->rotation[1] - 40.0f, 200.0f);
    func_800F77E8(chr, pos);
    if (character_includedInTransformMask(chr, 0x201)) {
        text = 0x1343;
    } else {
        text = 0x1380;
    }
    _subaddiedialog_entrypoint_11(this->unk0, text, 6, this->position, 0xAD);
    func_80102424(this, 2);
    actor_disableCollision(this);
    _capod_entrypoint_13(this->unk0, NULL, 3, 0x30);
}

void func_80800460_chloggo(Actor* this)
{
    _subaddieaudioquick_entrypoint_3(this, this->position, D_808006F8_chloggo, 0.09f);
    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800740_chloggo, 0.16f);
    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800710_chloggo, 0.22f);
    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800728_chloggo, 0.6f);
}

void func_808004F8_chloggo(Actor* this)
{
    if (_glcutDll_entrypoint_20()) {
        actor_mark_delete(this);
    }
}

s32 func_80800528_chloggo(Actor* this, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case 0x40:
            ml_vec3f_copy(pos, this->position);
            ml_translateAngleDist(pos, this->rotation[1], -200.0f);
            _chexploder_entrypoint_3(this, pos, 0xF);
            flag_setValueTrue(FLAG_181_UNK);
            break;

        case 0x90:
            _chexploder_entrypoint_13(func_80106790(func_80101080()), 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
