#include "ch/captainblubber.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x10];
    /* 0x1C */ f32 unk1C;
} CaptainBlubberData;

typedef struct {
    /* 0x00 */ f32 unk0[3];
} CaptainBlubberF32x3;

typedef struct {
    /* 0x00 */ f32 unk0[4];
} CaptainBlubberF32x4;

typedef struct {
    /* 0x00 */ f32 unk0[7];
} CaptainBlubberF32x7;

#define CAPTAINBLUBBER_DATA(a) ((CaptainBlubberData*)(a)->actorData)

void func_80800A1C_chcaptainblubber(Actor* arg0);
void func_8080143C_chcaptainblubber(Actor* arg0);

void func_808001F0_chcaptainblubber(Actor* arg0);
void func_808014C8_chcaptainblubber(Actor* arg0);
void func_808000CC_chcaptainblubber(Actor* arg0);
s32 func_80800580_chcaptainblubber(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80801650_chcaptainblubber[14] = {
    {0.0f, 0, 0},
    {9.5f, ASSET_159_ANIM_CAPTAIN_BLUBBER_IDLE, 1},
    {9.5f, ASSET_159_ANIM_CAPTAIN_BLUBBER_IDLE, 1},
    {9.5f, ASSET_159_ANIM_CAPTAIN_BLUBBER_IDLE, 1},
    {9.5f, ASSET_159_ANIM_CAPTAIN_BLUBBER_IDLE, 1},
    {9.5f, ASSET_159_ANIM_CAPTAIN_BLUBBER_IDLE, 1},
    {1.2f, ASSET_1C0_ANIM_CAPTAIN_BLUBBER_UNKNOWN, 0x42},
    {1.2f, ASSET_15A_ANIM_CAPTAIN_BLUBBER_UNKNOWN_SHARED, 0x241},
    {0.7f, ASSET_1BF_ANIM_CAPTAIN_BLUBBER_WALK, 0x41},
    {1.2f, ASSET_15A_ANIM_CAPTAIN_BLUBBER_UNKNOWN_SHARED, 0x42},
    {0.7f, ASSET_1BF_ANIM_CAPTAIN_BLUBBER_WALK, 0x41},
    {1.2f, ASSET_15A_ANIM_CAPTAIN_BLUBBER_UNKNOWN_SHARED, 0x41},
    {3.5f, ASSET_17B_ANIM_UFO_ALIEN_UNKNOWN_SHARED, 0x142},
    {2.0f, ASSET_16D_ANIM_CHRIS_P_BACON_HIT_SHARED, 0x142},
};
f32 D_808016C0_chcaptainblubber[3] = {352.0f, 0.0f, -425.0f};
f32 D_808016CC_chcaptainblubber[3] = {636.0f, 0.0f, -3.4e+02f};
f32 D_808016D8_chcaptainblubber[4] = {2.8e+02f, 1.2e+02f, 1.6e+02f, 1.5e+02f};
CaptainBlubberF32x4 D_808016E8_chcaptainblubber = {{0.72f, 0.775f, 0.83f, -1.0f}};
CaptainBlubberF32x3 D_808016F8_chcaptainblubber = {{0.24f, 0.7f, -1.0f}};
CaptainBlubberF32x3 D_80801704_chcaptainblubber = {{0.43f, 0.98f, -1.0f}};
CaptainBlubberF32x3 D_80801710_chcaptainblubber = {{0.42f, 0.92f, -1.0f}};
CaptainBlubberF32x7 D_8080171C_chcaptainblubber = {{0.06f, 0.15f, 0.24f, 0.33f, 0.42f, 0.51f, -1.0f}};
CaptainBlubberF32x3 D_80801738_chcaptainblubber = {{0.66f, 0.77f, -1.0f}};
s16 D_80801744_chcaptainblubber[20] = {29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 43, 256, 384, 34, 128, 256, 512, 512, 21, 51, 51, 25, 0, 7, 32, 25700, 20600, 0};
ActorData D_8080176C_chcaptainblubber = {MARKER_12C_CAPTAIN_BLUBBER, PROP_294_CAPTAIN_BLUBBER, ASSET_6DB_MODEL_BLUBBER, 1, D_80801650_chcaptainblubber, NULL, func_808001F0_chcaptainblubber,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16, 288}}, func_808014C8_chcaptainblubber,
    NULL, 0, 0, func_808000CC_chcaptainblubber, actor_new, {{-32256, 1154}},
    func_80800580_chcaptainblubber, NULL};

void func_80800000_chcaptainblubber(Actor* arg0)
{
    if (!arg0->unk64_20) {
        func_8008F8B0();
        func_8008F8D8(1);
        func_8008F904(actor_sendGotoDone, arg0->unk0);
        func_8008F938(1);
        func_8008F990(D_808016C0_chcaptainblubber, 500.0f);
        arg0->unk64_20 = TRUE;
    }
}

void func_80800078_chcaptainblubber(Actor* arg0)
{
    BaddieItem *item;

    item = actor_getOrAllocAdditionalMem(arg0, 0, 0x14);
    _subaddieitem_entrypoint_0(item, PROP_4E4_PICKUP_DOUBLOON, 1000, 3);
    _subaddieitem_entrypoint_2(item);
    func_80102424(arg0, 5);
}

void func_808000CC_chcaptainblubber(Actor* arg0)
{
    Prop* prop;

    if (_glcutDll_entrypoint_20()) {
        ml_vec3f_copy(arg0->position, D_808016CC_chcaptainblubber);
        func_80102424(arg0, 0xB);
        return;
    }
    prop = _gccubesearch_entrypoint_1(PROP_299_POINT_D_UNKNOWN, arg0->position);
    if (prop == NULL) {
        actorMarker_mark_delete(arg0->unk0);
        return;
    }
    _gspropctrl_entrypoint_11(prop, CAPTAINBLUBBER_DATA(arg0)->unk0);
    arg0->unk54 = _gspropctrl_entrypoint_12(prop);
    arg0->unk79_4 = 0;
    if (1000000.0f < ml_vec3f_distance(arg0->position, CAPTAINBLUBBER_DATA(arg0)->unk0)) {
        actorMarker_mark_delete(arg0->unk0);
        return;
    }
    CAPTAINBLUBBER_DATA(arg0)->unk1C = 0.0f;
    arg0->position[0] += 175.0f;
    arg0->position[2] += -33.0f;
    if (flag_getValue(FLAG_0E0_JRL_BLUBBERS_ITEM_UNLOCKED)) {
        actor_queueSpawnCall(arg0, 1);
    }
}

void func_808001F0_chcaptainblubber(Actor* arg0)
{
    f32 pos[3];
    BaddieItem *mem;

    func_8010C93C(arg0, arg0->position, 0.75f);
    if (arg0->unk70_3) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
    inventory_showValue(ITEM_4E_DOUBLOON);
    switch (arg0->unk70_10) {
        case 1:
        case 2:
            if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK)) {
                if (flag_getValue(FLAG_0DF_DIALOG_JRL_CAPTAIN_BLUBBER)) {
                    if (_subaddiedialog_entrypoint_6(arg0->position, arg0->rotation[1], 300, 60, 0)) {
                        func_80800000_chcaptainblubber(arg0);
                    }
                } else {
                    if (_subaddiedialog_entrypoint_3(arg0->position, arg0->rotation[1], 300, 60, 0)) {
                        func_80800000_chcaptainblubber(arg0);
                    }
                }
            } else {
                if (_subaddiedialog_entrypoint_6(arg0->position, arg0->rotation[1], 300, 60, 0)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0xE, arg0->position, ZOOMBOX_SPRITE_64_BLUBBER);
                }
            }
            break;

        case 5:
            mem = actor_getAdditionalMem(arg0, 0);
            _subaddieskeleton_entrypoint_0(arg0, 0x1E, pos);
            if (_subaddieitem_entrypoint_3(arg0, pos, mem)) {
                func_80102424(arg0, 6);
                actor_reallocAdditionalMem(arg0, 0, 0);
                func_800F82D4(character_getActiveIndex(), 1);
            }
            break;

        case 6:
            if (func_80101DDC(arg0)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_100B_DIALOG_CAPTAIN_BLUBBER_ITEM_UNLOCKED, 0xE, arg0->position, ZOOMBOX_SPRITE_64_BLUBBER);
                arg0->unk64_19 = FALSE;
                func_80102424(arg0, 7);
                arg0->position[0] -= 175.0f;
                arg0->position[2] -= -33.0f;
            }
            break;

        case 7:
            if (func_80101E14(arg0, 0.999f) && arg0->unk64_19) {
                func_800F82D4(character_getActiveIndex(), 0);
                func_80102424(arg0, 8);
                func_80105A9C(arg0, 500.0f);
            }
            break;

        case 8:
            func_80105834(arg0);
            func_800A54C0(arg0->position);
            if (func_80105998(arg0, 0.84f)) {
                func_80102424(arg0, 9);
            }
            break;

        case 9:
            func_800A54C0(arg0->position);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 0xA);
            }
            break;

        case 10:
            func_80105834(arg0);
            if (func_80105A5C(arg0)) {
                _capod_entrypoint_22();
                actorMarker_mark_delete(arg0->unk0);
            }
            break;

        case 12:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 0xD);
            }
            break;

        case 13:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 0xC);
            }
            break;
    }
    func_80800A1C_chcaptainblubber(arg0);
    func_8080143C_chcaptainblubber(arg0);
}

s32 func_80800580_chcaptainblubber(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* spawned;
    s32 textId;
    s32 sp24;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            _suexpression_entrypoint_7(arg0, 1, 0x64);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 30.0f, 15.0f);
            return TRUE;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (((s16*)&arg2)[0]) {
                case ASSET_1006_DIALOG_CAPTAIN_BLUBBER_MEET:
                case ASSET_1007_DIALOG_CAPTAIN_BLUBBER_REPEAT:
                case ASSET_106B_DIALOG_CAPTAIN_BLUBBER_MEET_AS_BANJO:
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1008_DIALOG_CAPTAIN_BLUBBER_SALE_QUESTION, 0x4E, arg0->position, ZOOMBOX_SPRITE_64_BLUBBER);
                    func_80102424(arg0, 2);
                    return TRUE;

                case ASSET_1008_DIALOG_CAPTAIN_BLUBBER_SALE_QUESTION:
                    if (((s16*)&arg2)[1] > 0) {
                        if (inventory_getValue(ITEM_4E_DOUBLOON) <= 0) {
                            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_100A_DIALOG_CAPTAIN_BLUBBER_NOT_ENOUGH_DOUBLOONS, 0xE, arg0->position, ZOOMBOX_SPRITE_64_BLUBBER);
                            return TRUE;
                        }
                        func_80800078_chcaptainblubber(arg0);
                        return TRUE;
                    }
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1009_DIALOG_CAPTAIN_BLUBBER_SALE_DECLINED, 0xE, arg0->position, ZOOMBOX_SPRITE_64_BLUBBER);
                    return TRUE;

                case ASSET_1009_DIALOG_CAPTAIN_BLUBBER_SALE_DECLINED:
                case ASSET_100A_DIALOG_CAPTAIN_BLUBBER_NOT_ENOUGH_DOUBLOONS:
                    func_80102424(arg0, 2);
                    return TRUE;

                case ASSET_100B_DIALOG_CAPTAIN_BLUBBER_ITEM_UNLOCKED:
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_103F_DIALOG_CAPTAIN_BLUBBER_LEAVES_FOR_QUIZ, 0x4E, arg0->position, ZOOMBOX_SPRITE_64_BLUBBER);
                    flag_setValueTrue(FLAG_0E0_JRL_BLUBBERS_ITEM_UNLOCKED);
                    inventory_addValue(ITEM_4E_DOUBLOON, -1);
                    return TRUE;

                case ASSET_103F_DIALOG_CAPTAIN_BLUBBER_LEAVES_FOR_QUIZ:
                    return TRUE;

                default:
                    return FALSE;
            }

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            switch (((s16*)&arg2)[0]) {
                case ASSET_1006_DIALOG_CAPTAIN_BLUBBER_MEET:
                case ASSET_1007_DIALOG_CAPTAIN_BLUBBER_REPEAT:
                case ASSET_1008_DIALOG_CAPTAIN_BLUBBER_SALE_QUESTION:
                case ASSET_106B_DIALOG_CAPTAIN_BLUBBER_MEET_AS_BANJO:
                    return TRUE;

                default:
                    return FALSE;
            }

        case EVENT_0E_CAMERA_UPDATE:
            if (_capod_entrypoint_17(0.3f)) {
                actor_queueSpawnCall(arg0, 0);
            }
            return 3;

        case EVENT_0B_CAMERA_PATH_ENDED:
            _capod_entrypoint_14();
            if (gcdialog_getCurrentTextId()) {
                func_800C01A8(0x6B, 0);
                _capod_entrypoint_21(arg0->unk0, arg0->unk0, 4, 0x2011);
            }
            return 4;

        case EVENT_2F_ACTOR_DIALOG_EVENT:
            switch (((s16*)&arg2)[0]) {
                case ASSET_100B_DIALOG_CAPTAIN_BLUBBER_ITEM_UNLOCKED:
                    func_800C01A8(0x6B, 0);
                    _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0, 0x6010);
                    comusic_playTrack(0xE);
                    return TRUE;

                case ASSET_103F_DIALOG_CAPTAIN_BLUBBER_LEAVES_FOR_QUIZ:
                    arg0->unk64_19 = TRUE;
                    break;
            }
            return TRUE;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808016D8_chcaptainblubber, arg0->scale);
            return TRUE;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            spawned = func_80108528(PROP_1F0_CRATE_1, CAPTAINBLUBBER_DATA(arg0)->unk0, arg0->unk54, &arg0);
            spawned->unk74_7 = 0x33;
            if (func_800DB9B0()) {
                _chappearfx_entrypoint_1(spawned, 0x20, 0, 1.0f);
            }
            if (arg2) {
                actorMarker_mark_delete(arg0->unk0);
            }
            return TRUE;

        case EVENT_32_PLAYER_GOTO_DONE:
            sp24 = 0xE;
            textId = 0;
            switch (arg0->unk70_10) {
                case 1:
                    if (flag_getValue(FLAG_0DF_DIALOG_JRL_CAPTAIN_BLUBBER)) {
                        textId = ASSET_1007_DIALOG_CAPTAIN_BLUBBER_REPEAT;
                    } else {
                        flag_setValueTrue(FLAG_0DF_DIALOG_JRL_CAPTAIN_BLUBBER);
                        switch (character_getTransform(character_getActiveIndex())) {
                            case TRANSFORM_1_BK:
                                textId = ASSET_1006_DIALOG_CAPTAIN_BLUBBER_MEET;
                                break;

                            case TRANSFORM_A_BANJO:
                                textId = ASSET_106B_DIALOG_CAPTAIN_BLUBBER_MEET_AS_BANJO;
                                break;
                        }
                    }
                    break;

                case 2:
                    textId = ASSET_1008_DIALOG_CAPTAIN_BLUBBER_SALE_QUESTION;
                    sp24 = 0x4E;
                    break;
            }
            if (textId) {
                _subaddiedialog_entrypoint_11(arg0->unk0, textId, sp24, arg0->position, ZOOMBOX_SPRITE_64_BLUBBER);
            }
            arg0->unk64_20 = FALSE;
            return TRUE;
    }
    return FALSE;
}

void func_80800A1C_chcaptainblubber(Actor* arg0)
{
    s32 particles;
    CaptainBlubberF32x4 frames1;
    CaptainBlubberF32x3 frames2;
    CaptainBlubberF32x3 frames3;
    CaptainBlubberF32x3 frames4;
    CaptainBlubberF32x7 frames5;
    CaptainBlubberF32x3 frames6;
    f32 pos2[3];
    f32 pos1[3];

    particles = FALSE;
    switch (D_80801650_chcaptainblubber[arg0->unk70_10].anim_index) {
        case ASSET_159_ANIM_CAPTAIN_BLUBBER_IDLE:
            frames1 = D_808016E8_chcaptainblubber;
            if (func_80101E4C(arg0, frames1.unk0)) {
                sfx_playFadeShorthand(((u16)(rand_fBounded(0.9f, 1.1f) * 1023.0f) << 21) + 0x119000 + SFX_564_UNKNOWN, arg0->position, 0x4B000FA);
                sfx_playFadeShorthand(((u16)(rand_fBounded(0.9f, 1.1f) * 1023.0f) << 21) + 0x119000 + SFX_614_UNKNOWN, arg0->position, 0x4B000FA);
            }
            if (func_80101E14(arg0, 0.22f)) {
                sfx_playFadeShorthand(0x4CB19000 + SFX_4E3_UNKNOWN, arg0->position, 0x4B000FA);
            } else if (func_80101E14(arg0, 0.4f)) {
                sfx_playFadeShorthand(0x4CB19000 + SFX_4E4_UNKNOWN, arg0->position, 0x4B000FA);
            }
            break;

        case ASSET_1C0_ANIM_CAPTAIN_BLUBBER_UNKNOWN:
            if (func_80101E14(arg0, 0.14f)) {
                sfx_playFadeShorthand(0x7FF19000 + SFX_612_UNKNOWN, arg0->position, 0x4B000FA);
            } else if (func_80101E14(arg0, 0.55f)) {
                particles = TRUE;
                sfx_playFadeShorthand(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x1B5800 + SFX_450_WALKING_NOISE_7, arg0->position, 0x4B000FA);
            }
            break;

        case ASSET_15A_ANIM_CAPTAIN_BLUBBER_UNKNOWN_SHARED:
            frames2 = D_808016F8_chcaptainblubber;
            frames3 = D_80801704_chcaptainblubber;
            if (arg0->unk70_10 == 0xB) {
                if (func_80101E14(arg0, 0.24f)) {
                    func_800C3F48(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x9C000 + SFX_612_UNKNOWN);
                }
            } else if (func_80101E4C(arg0, frames2.unk0)) {
                if (arg0->unk70_10 == 9) {
                    func_800C3F48(0x7FE7D000 + SFX_612_UNKNOWN);
                } else {
                    sfx_playFadeShorthand(0x7FE7D000 + SFX_612_UNKNOWN, arg0->position, 0x4B000FA);
                }
            }
            if (func_80101E4C(arg0, frames3.unk0)) {
                particles = TRUE;
                sfx_playFadeShorthand(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x177000 + SFX_450_WALKING_NOISE_7, arg0->position, 0x4B000FA);
            }
            break;

        case ASSET_1BF_ANIM_CAPTAIN_BLUBBER_WALK:
            frames4 = D_80801710_chcaptainblubber;
            if (func_80101E4C(arg0, frames4.unk0)) {
                particles = TRUE;
                sfx_playFadeShorthand(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x119000 + SFX_451_WALKING_NOISE_8, arg0->position, 0x4B000FA);
            }
            break;

        case ASSET_17B_ANIM_UFO_ALIEN_UNKNOWN_SHARED:
            frames5 = D_8080171C_chcaptainblubber;
            frames6 = D_80801738_chcaptainblubber;
            if (func_80101E4C(arg0, frames5.unk0)) {
                particles = TRUE;
                sfx_playFadeShorthand((((rand_iBounded(0x36B0, 0x3E81) >> 5) & 0x3FF) << 11) + ((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + SFX_451_WALKING_NOISE_8, arg0->position, 0x4B000FA);
            }
            break;

        case ASSET_16D_ANIM_CHRIS_P_BACON_HIT_SHARED:
            if (func_80101E14(arg0, 0.07f)) {
                sfx_playFadeShorthand(0x7FF19000 + SFX_612_UNKNOWN, arg0->position, 0x4B000FA);
            } else if (func_80101E14(arg0, 0.9f)) {
                particles = TRUE;
                sfx_playFadeShorthand(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x9C000 + SFX_451_WALKING_NOISE_8, arg0->position, 0x4B000FA);
            }
            break;
    }
    if (particles) {
        _subaddieskeleton_entrypoint_0(arg0, 0x14, pos1);
        _subaddieskeleton_entrypoint_0(arg0, 6, pos2);
        func_800BBCB8(pos1, NULL, 1.0f, 1, D_80801744_chcaptainblubber);
        func_800BBCB8(pos2, NULL, 1.0f, 1, D_80801744_chcaptainblubber);
    }
}

void func_8080143C_chcaptainblubber(Actor* arg0)
{
    f32 pos[3];

    if (D_80801650_chcaptainblubber[arg0->unk70_10].anim_index == ASSET_1C0_ANIM_CAPTAIN_BLUBBER_UNKNOWN) {
        _subaddieskeleton_entrypoint_0(arg0, 3, pos);
        pos[1] = 0.0f;
    } else {
        ml_vec3f_assign_value(pos, arg0->position[0], 0.0f, arg0->position[2]);
    }
    _chbadshad_entrypoint_1(arg0, pos, arg0->scale + arg0->scale);
}

void func_808014C8_chcaptainblubber(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
ActorData* chcaptainblubber_entrypoint_0(void)
{
    return &D_8080176C_chcaptainblubber;
}
