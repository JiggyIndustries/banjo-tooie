#include "ch/loggo.h"

#define LOGGO_DATA(a) ((LoggoData*)((a)->actorData))

void func_80800398_chloggo(Actor* this);
void func_80800460_chloggo(Actor* this);

extern void (*_bsbabykaz_entrypoint_11(s32))(PlayerState *);

void func_808000AC_chloggo(Actor* this);
void func_80800018_chloggo(Actor* this);
s32 func_808001B8_chloggo(Actor* this, s32 msg, s32 arg2);
void func_808004F8_chloggo(Actor* this);
s32 func_80800528_chloggo(Actor* this, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_808005E0_chloggo[6] = {
    {1, ASSET_1341_DIALOG_LOGGO_FIRST_MEET, 1, 0},
    {0x401, ASSET_1342_DIALOG_LOGGO_REPEAT, 2, 0},
    {512, ASSET_1381_DIALOG_LOGGO_FIRST_MEET_AS_BANJO, 1, 0},
    {512, ASSET_1383_DIALOG_LOGGO_REPEAT_AS_BANJO, 2, 0},
    {0x400, ASSET_1382_DIALOG_LOGGO_FIRST_MEET_AS_KAZOOIE, 1, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80800610_chloggo[2] = {{0x601, ASSET_1368_DIALOG_LOGGO_DONE, 2, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
ActorAnimation D_80800620_chloggo[5] = {{0.0f, 0, 0}, {0.8f, ASSET_238_ANIM_LOGGO_IDLE, 0}, {0.8f, ASSET_238_ANIM_LOGGO_IDLE, 0}, {0.8f, ASSET_238_ANIM_LOGGO_IDLE, 0}, {0.8f, ASSET_238_ANIM_LOGGO_IDLE, 0}};
ActorData D_80800648_chloggo = {MARKER_0AD_LOGGO, PROP_435_LOGGO, ASSET_63E_MODEL_LOGGO, 1, D_80800620_chloggo, func_808000AC_chloggo, func_80105834, actor_draw,
    0, 0, 2.5f, 0, 0, {{16384, 2316}}, NULL, func_80108ED0, 0, 0, func_80800018_chloggo,
    actor_new, {{-32768, 9362}}, func_808001B8_chloggo, NULL};
ActorData D_80800690_chloggo = {
    MARKER_156_GI_LOGGO_TOILET_DOOR, PROP_436_GI_LOGGO_TOILET_DOOR, ASSET_7AF_MODEL_GI_LOGGO_TOILET_DOOR, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f, FLAG_181_GI_LOGGO_TOILET_DOOR_BLOWN_OPEN, 0,
    {{16384, 2048}}, NULL, func_80108ED0, 0, 0, func_808004F8_chloggo, actor_new, {{-32760,
    10256}}, func_80800528_chloggo, NULL
};
subaddiedialog_UnkStruct2 D_808006D8_chloggo = {FLAG_169_DIALOG_GI_LOGGO, 0, 300, ZOOMBOX_SPRITE_AD_LOGGO, 0, 12, 2, 60, 2};
s16 D_808006E8_chloggo[8] = {19, SFX_42B_POOP_NOISE, 10, 128, 24, 2, 0, 0};
s16 D_808006F8_chloggo[12] = {19, SFX_627_LOGGO_LID_CLAP, 1, 400, 1000, 13, 243, 268, 22, 22000, 0, 0};
s16 D_80800710_chloggo[12] = {19, SFX_5C1_METAL_CLANK_1, 1, 400, 1000, 13, 422, 448, 22, 12000, 0, 0};
s16 D_80800728_chloggo[12] = {19, SFX_555_CAULDRON_SQUEAK_1, 1, 400, 1000, 13, 243, 268, 22, 8000, 0, 0};
s16 D_80800740_chloggo[16] = {19, SFX_556_CAULDRON_SQUEAK_2, 1, 400, 1000, 13, 243, 268, 22, 8000, 0, 0, 0, 0, 0, 0};

ActorData* chloggo_entrypoint_0(void)
{
    return &D_80800648_chloggo;
}
ActorData* chloggo_entrypoint_1(void)
{
    return &D_80800690_chloggo;
}
void func_80800018_chloggo(Actor* this)
{
    ml_vec3s_to_vec3f(LOGGO_DATA(this)->spawnPosition, _gccubesearch_entrypoint_0(PROP_201_CHEATO_PAGE_SPAWN, this)->position);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(this, 4);
    } else if (collectable_isSpawned(CHEATO_PAGE_10_GI_LOGGO, TYPE_4_CHEATO)) {
        actor_disableCollision(this);
    } else {
        actor_setCollision(this, flag_getValue(FLAG_169_DIALOG_GI_LOGGO));
    }
}

void func_808000AC_chloggo(Actor* this)
{
    switch (this->unk70_10) {
        case 1:
            func_80800460_chloggo(this);
            if (collectable_isSpawned(CHEATO_PAGE_10_GI_LOGGO, TYPE_4_CHEATO)) {
                _subaddiedialog_entrypoint_8(this, this->position, &D_808006D8_chloggo, D_80800610_chloggo, 2);
            } else {
                _subaddiedialog_entrypoint_8(this, this->position, &D_808006D8_chloggo, D_808005E0_chloggo, 6);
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
                case ASSET_1343_DIALOG_LOGGO_UNBLOCKED_1:
                case ASSET_1380_DIALOG_LOGGO_UNBLOCKED_2:
                    collectable_spawnItem(CHEATO_PAGE_10_GI_LOGGO, TYPE_4_CHEATO, LOGGO_DATA(this)->spawnPosition, 1, NULL);
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808006E8_chloggo);
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(this->unk0, NULL, 6, 0x2030);
                    break;

                case ASSET_1367_DIALOG_LOGGO_CHEATO_PAGE:
                    _capod_entrypoint_14();
                    func_80102424(this, 1);
                    break;

                default:
                    if (_subaddiedialog_entrypoint_9(this, ((s16*)&arg2)[0], D_808005E0_chloggo, 6) == 1) {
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

        case EVENT_40_ACTOR_KILLED:
            func_80800398_chloggo(this);
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 6) {
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_1367_DIALOG_LOGGO_CHEATO_PAGE, 6, this->position, ZOOMBOX_SPRITE_AD_LOGGO);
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
        text = ASSET_1343_DIALOG_LOGGO_UNBLOCKED_1;
    } else {
        text = ASSET_1380_DIALOG_LOGGO_UNBLOCKED_2;
    }
    _subaddiedialog_entrypoint_11(this->unk0, text, 6, this->position, ZOOMBOX_SPRITE_AD_LOGGO);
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
        case EVENT_40_ACTOR_KILLED:
            ml_vec3f_copy(pos, this->position);
            ml_translateAngleDist(pos, this->rotation[1], -200.0f);
            _chexploder_entrypoint_3(this, pos, 0xF);
            flag_setValueTrue(FLAG_181_GI_LOGGO_TOILET_DOOR_BLOWN_OPEN);
            break;

        case EVENT_90_EXPLODER_CREATED:
            _chexploder_entrypoint_13(actorList_getFromMarker(event_getPointer()), 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
