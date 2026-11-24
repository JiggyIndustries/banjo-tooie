#include "ch/captainblubber.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x10];
    /* 0x1C */ f32 unk1C;
} CaptainBlubberData;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 pad2[6];
} CaptainBlubberEntry;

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

u32 D_80801650_chcaptainblubber[1] = {0x0};
CaptainBlubberEntry D_80801654_chcaptainblubber[13] = {{0, {0, 0, 0x41, 0x18, 0, 0}}, {0x159, {0, 1, 0x41, 0x18, 0, 0}}, {0x159, {0, 1,
    0x41, 0x18, 0, 0}}, {0x159, {0, 1, 0x41, 0x18, 0, 0}}, {0x159, {0, 1, 0x41, 0x18,
    0, 0}}, {0x159, {0, 1, 0x3F, 0x99, 0x99, 0x9A}}, {0x1C0, {0, 0x42, 0x3F, 0x99,
    0x99, 0x9A}}, {0x15A, {2, 0x41, 0x3F, 0x33, 0x33, 0x33}}, {0x1BF, {0, 0x41, 0x3F,
    0x99, 0x99, 0x9A}}, {0x15A, {0, 0x42, 0x3F, 0x33, 0x33, 0x33}}, {0x1BF, {0, 0x41,
    0x3F, 0x99, 0x99, 0x9A}}, {0x15A, {0, 0x41, 0x40, 0x60, 0, 0}}, {0x17B, {1, 0x42,
    0x40, 0, 0, 0}}};
static u32 D_80801654_chcaptainblubber_rest[1] = {0x16D0142};
f32 D_808016C0_chcaptainblubber[3] = {352.0f, 0.0f, -425.0f};
f32 D_808016CC_chcaptainblubber[3] = {636.0f, 0.0f, -3.4e+02f};
f32 D_808016D8_chcaptainblubber[4] = {2.8e+02f, 1.2e+02f, 1.6e+02f, 1.5e+02f};
CaptainBlubberF32x4 D_808016E8_chcaptainblubber = {{0.72f, 0.775f, 0.83f, -1.0f}};
CaptainBlubberF32x3 D_808016F8_chcaptainblubber = {{0.24f, 0.7f, -1.0f}};
CaptainBlubberF32x3 D_80801704_chcaptainblubber = {{0.43f, 0.98f, -1.0f}};
CaptainBlubberF32x3 D_80801710_chcaptainblubber = {{0.42f, 0.92f, -1.0f}};
CaptainBlubberF32x7 D_8080171C_chcaptainblubber = {{0.06f, 0.15f, 0.24f, 0.33f, 0.42f, 0.51f, -1.0f}};
CaptainBlubberF32x3 D_80801738_chcaptainblubber = {{0.66f, 0.77f, -1.0f}};
s32 D_80801744_chcaptainblubber[10] = {0x1D09C9, 0x2B0100, 0x1800022, 0x800100, 0x2000200, 0x150033, 0x330019, 7, 0x206464, 0x50780000};
ActorData D_8080176C_chcaptainblubber = {300, 660, 0x6DB, 1, D_80801650_chcaptainblubber, NULL, func_808001F0_chcaptainblubber,
    func_80101870, 0, 0, 0.0f, 0, 0, {{16, 288}}, func_808014C8_chcaptainblubber,
    NULL, 0, 0, func_808000CC_chcaptainblubber, func_80107C2C, {{-32256, 1154}},
    func_80800580_chcaptainblubber, 0, 0};

void func_80800000_chcaptainblubber(Actor* arg0)
{
    if (!arg0->unk64_20) {
        func_8008F8B0();
        func_8008F8D8(1);
        func_8008F904(func_8010D5DC, (s32)arg0->unk0);
        func_8008F938(1);
        func_8008F990((s32)D_808016C0_chcaptainblubber, 500.0f);
        arg0->unk64_20 = TRUE;
    }
}

void func_80800078_chcaptainblubber(Actor* arg0)
{
    s32 item;

    item = func_801000D8(arg0, 0, 0x14);
    _subaddieitem_entrypoint_0((void*)item, 0x4E4, 1000, 3);
    _subaddieitem_entrypoint_2((void*)item);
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
    prop = _gccubesearch_entrypoint_1(0x299, arg0->position);
    if (prop == NULL) {
        func_800FFA88(arg0->unk0);
        return;
    }
    _gspropctrl_entrypoint_11(prop, CAPTAINBLUBBER_DATA(arg0)->unk0);
    arg0->unk54 = _gspropctrl_entrypoint_12(prop);
    arg0->unk79_4 = 0;
    if (1000000.0f < ml_vec3f_distance(arg0->position, CAPTAINBLUBBER_DATA(arg0)->unk0)) {
        func_800FFA88(arg0->unk0);
        return;
    }
    CAPTAINBLUBBER_DATA(arg0)->unk1C = 0.0f;
    arg0->position[0] += 175.0f;
    arg0->position[2] += -33.0f;
    if (flag_getValue(FLAG_0E0_PROGRESS_JRL_BLUBBERS_ITEM_UNLOCKED)) {
        func_80108B04(arg0, 1);
    }
}

void func_808001F0_chcaptainblubber(Actor* arg0)
{
    f32 pos[3];
    void* mem;

    func_8010C93C(arg0, arg0->position, 0.75f);
    if (arg0->unk70_3) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
    inventory_showValue(0x4E);
    switch (arg0->unk70_10) {
        case 1:
        case 2:
            if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK)) {
                if (flag_getValue(FLAG_0DF_UNK)) {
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
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1208, 0xE, arg0->position, 100);
                }
            }
            break;

        case 5:
            mem = actor_getAdditionalMem(arg0, 0);
            _subaddieskeleton_entrypoint_0(arg0, 0x1E, pos);
            if (_subaddieitem_entrypoint_3(arg0, pos, mem)) {
                func_80102424(arg0, 6);
                func_80100074(arg0, 0, 0);
                func_800F82D4(character_getActiveIndex(), 1);
            }
            break;

        case 6:
            if (func_80101DDC(arg0)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x100B, 0xE, arg0->position, 100);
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
                func_800FFA88(arg0->unk0);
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
                case 0x1006:
                case 0x1007:
                case 0x106B:
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1008, 0x4E, arg0->position, 100);
                    func_80102424(arg0, 2);
                    return TRUE;

                case 0x1008:
                    if (((s16*)&arg2)[1] > 0) {
                        if (inventory_getValue(0x4E) <= 0) {
                            _subaddiedialog_entrypoint_11(arg0->unk0, 0x100A, 0xE, arg0->position, 100);
                            return TRUE;
                        }
                        func_80800078_chcaptainblubber(arg0);
                        return TRUE;
                    }
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1009, 0xE, arg0->position, 100);
                    return TRUE;

                case 0x1009:
                case 0x100A:
                    func_80102424(arg0, 2);
                    return TRUE;

                case 0x100B:
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x103F, 0x4E, arg0->position, 100);
                    flag_setValueTrue(FLAG_0E0_PROGRESS_JRL_BLUBBERS_ITEM_UNLOCKED);
                    inventory_addValue(0x4E, -1);
                    return TRUE;

                case 0x103F:
                    return TRUE;

                default:
                    return FALSE;
            }

        case 0x30:
            switch (((s16*)&arg2)[0]) {
                case 0x1006:
                case 0x1007:
                case 0x1008:
                case 0x106B:
                    return TRUE;

                default:
                    return FALSE;
            }

        case 0xE:
            if (_capod_entrypoint_17(0.3f)) {
                func_80108B04(arg0, 0);
            }
            return 3;

        case 0xB:
            _capod_entrypoint_14();
            if (func_800C064C()) {
                func_800C01A8(0x6B, 0);
                _capod_entrypoint_21(arg0->unk0, (s32)arg0->unk0, 4, 0x2011);
            }
            return 4;

        case 0x2F:
            switch (((s16*)&arg2)[0]) {
                case 0x100B:
                    func_800C01A8(0x6B, 0);
                    _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0, 0x6010);
                    func_800FC6B0(0xE);
                    return TRUE;

                case 0x103F:
                    arg0->unk64_19 = TRUE;
                    break;
            }
            return TRUE;

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_808016D8_chcaptainblubber, arg0->scale);
            return TRUE;

        case 0x3D:
            spawned = func_80108528(0x1F0, CAPTAINBLUBBER_DATA(arg0)->unk0, arg0->unk54, &arg0);
            spawned->unk74_7 = 0x33;
            if (func_800DB9B0()) {
                _chappearfx_entrypoint_1(spawned, 0x20, 0, 1.0f);
            }
            if (arg2) {
                func_800FFA88(arg0->unk0);
            }
            return TRUE;

        case 0x32:
            sp24 = 0xE;
            textId = 0;
            switch (arg0->unk70_10) {
                case 1:
                    if (flag_getValue(FLAG_0DF_UNK)) {
                        textId = 0x1007;
                    } else {
                        flag_setValueTrue(FLAG_0DF_UNK);
                        switch (character_getTransform(character_getActiveIndex())) {
                            case TRANSFORM_1_BK:
                                textId = 0x1006;
                                break;

                            case TRANSFORM_A_BANJO:
                                textId = 0x106B;
                                break;
                        }
                    }
                    break;

                case 2:
                    textId = 0x1008;
                    sp24 = 0x4E;
                    break;
            }
            if (textId) {
                _subaddiedialog_entrypoint_11(arg0->unk0, textId, sp24, arg0->position, 100);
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
    switch (D_80801654_chcaptainblubber[arg0->unk70_10].unk0) {
        case 0x159:
            frames1 = D_808016E8_chcaptainblubber;
            if (func_80101E4C(arg0, frames1.unk0)) {
                func_800C4140(((u16)(rand_fBounded(0.9f, 1.1f) * 1023.0f) << 21) + 0x119564, arg0->position, 0x4B000FA);
                func_800C4140(((u16)(rand_fBounded(0.9f, 1.1f) * 1023.0f) << 21) + 0x119614, arg0->position, 0x4B000FA);
            }
            if (func_80101E14(arg0, 0.22f)) {
                func_800C4140(0x4CB194E3, arg0->position, 0x4B000FA);
            } else if (func_80101E14(arg0, 0.4f)) {
                func_800C4140(0x4CB194E4, arg0->position, 0x4B000FA);
            }
            break;

        case 0x1C0:
            if (func_80101E14(arg0, 0.14f)) {
                func_800C4140(0x7FF19612, arg0->position, 0x4B000FA);
            } else if (func_80101E14(arg0, 0.55f)) {
                particles = TRUE;
                func_800C4140(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x1B5C50, arg0->position, 0x4B000FA);
            }
            break;

        case 0x15A:
            frames2 = D_808016F8_chcaptainblubber;
            frames3 = D_80801704_chcaptainblubber;
            if (arg0->unk70_10 == 0xB) {
                if (func_80101E14(arg0, 0.24f)) {
                    func_800C3F48(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x9C612);
                }
            } else if (func_80101E4C(arg0, frames2.unk0)) {
                if (arg0->unk70_10 == 9) {
                    func_800C3F48(0x7FE7D612);
                } else {
                    func_800C4140(0x7FE7D612, arg0->position, 0x4B000FA);
                }
            }
            if (func_80101E4C(arg0, frames3.unk0)) {
                particles = TRUE;
                func_800C4140(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x177450, arg0->position, 0x4B000FA);
            }
            break;

        case 0x1BF:
            frames4 = D_80801710_chcaptainblubber;
            if (func_80101E4C(arg0, frames4.unk0)) {
                particles = TRUE;
                func_800C4140(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x119451, arg0->position, 0x4B000FA);
            }
            break;

        case 0x17B:
            frames5 = D_8080171C_chcaptainblubber;
            frames6 = D_80801738_chcaptainblubber;
            if (func_80101E4C(arg0, frames5.unk0)) {
                particles = TRUE;
                func_800C4140((((rand_iBounded(0x36B0, 0x3E81) >> 5) & 0x3FF) << 11) + ((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x451, arg0->position, 0x4B000FA);
            }
            break;

        case 0x16D:
            if (func_80101E14(arg0, 0.07f)) {
                func_800C4140(0x7FF19612, arg0->position, 0x4B000FA);
            } else if (func_80101E14(arg0, 0.9f)) {
                particles = TRUE;
                func_800C4140(((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x9C451, arg0->position, 0x4B000FA);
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

    if (D_80801654_chcaptainblubber[arg0->unk70_10].unk0 == 0x1C0) {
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
ActorData* chcaptainblubber_entrypoint_0()
{
    return &D_8080176C_chcaptainblubber;
}
