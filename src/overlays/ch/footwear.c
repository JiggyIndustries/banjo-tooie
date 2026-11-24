#include "ch/footwear.h"

typedef struct {
    /* 0x18 */ f32 home[3];
    /* 0x24 */ f32 timer;
    /* 0x28 */ s32 targetAlpha;
    /* 0x2C */ s32 type;
    /* 0x30 */ s32 state;
    /* 0x34 */ f32 angle;
} FootwearData;

typedef struct {
    /* 0x00 */ s16 ability;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 sparkle;
    /* 0x08 */ s16 textId;
} FootwearInfo;

#define FOOTWEAR_DATA(a) ((FootwearData*)(a)->actorData)

void func_80800424_chfootwear(Actor* this, s32 state);
s32 func_8080050C_chfootwear(Actor* this, s32 character, s32 showDialog);
s32 func_80800644_chfootwear(Actor* this, s32 character);
s32 func_80800664_chfootwear(Actor* this, s32 character);

void func_808000B8_chfootwear(Actor* this);
void func_80800000_chfootwear(Actor* this);
s32 func_80800364_chfootwear(Actor* this, s32 msg, s32 arg2);

FootwearInfo D_808006E0_chfootwear[5] = {{17, 26, 3, 13, 0}, {14, 27, 2, 16, 0}, {38, 43, 3, 14, 78}, {37, 41, 3, 15, 79},
    {17, 26, 0, 13, 0}};
u32 D_80800714_chfootwear[4] = {0x0, 0x0, 0x3FC00000, 0xD60000};
u32 D_80800724_chfootwear[4] = {0x0, 0x0, 0x3F333333, 0x670000};
u32 D_80800734_chfootwear[4] = {0x0, 0x0, 0x3F4CCCCD, 0x2140000};
u32 D_80800744_chfootwear[4] = {0x0, 0x0, 0x3FE66666, 0x2990000};
u32 D_80800754_chfootwear[5] = {0x130404, 0xA0199, 0x161B58, 0x10258, 0x5DC0000};
u32 D_80800768_chfootwear[3] = {0x3EC28F5C, 0x3F6147AE, 0xBF800000};
u32 D_80800774_chfootwear[5] = {0x1303F0, 0xA0166, 0x1659D8, 0x10258, 0x5DC0000};
void *D_80800788_chfootwear = (void *) 0x0158021A;
static u32 D_80800788_chfootwear_rest[17] = {0x6170001,
                                             (u32) &D_80800714_chfootwear,
                                             (u32) func_808000B8_chfootwear,
                                             (u32) func_80105834,
                                             (u32) func_80101870,
                                             0x1F40000,
                                             0x0,
                                             0x0,
                                             0x40000000,
                                             0x0,
                                             (u32) func_80108ED0,
                                             0x0,
                                             (u32) func_80800000_chfootwear,
                                             (u32) func_80107C2C,
                                             (u32) func_80104410,
                                             (u32) func_80800364_chfootwear,
                                             0x0};
ActorData D_808007D0_chfootwear = {344, 558, 0x616, 1, D_80800724_chfootwear, func_808000B8_chfootwear, func_80105834,
    func_80101870, 0x1F4, 0, 0.0f, 0, 0, {{16384, 0}}, NULL, func_80108ED0, 0, 0,
    func_80800000_chfootwear, func_80107C2C, {{-32752, 25616}}, func_80800364_chfootwear,
    0, 0};
ActorData D_80800818_chfootwear = {344, 987, 0x7AA, 1, D_80800734_chfootwear, func_808000B8_chfootwear, func_80105834,
    func_80101870, 0x1F4, 0, 0.0f, 0, 0, {{16384, 0}}, NULL, func_80108ED0, 0, 0,
    func_80800000_chfootwear, func_80107C2C, {{-32752, 25680}}, func_80800364_chfootwear,
    0, 0};
ActorData D_80800860_chfootwear = {344, 362, 0x832, 1, D_80800744_chfootwear, func_808000B8_chfootwear, func_80105834,
    func_80101870, 0x1F4, 0, 0.0f, 0, 0, {{16384, 0}}, NULL, func_80108ED0, 0, 0,
    func_80800000_chfootwear, func_80107C2C, {{-32752, 25680}}, func_80800364_chfootwear,
    0, 0};
int D_808008A8_chfootwear[18] = {0x1580471,
                                 0x6170001,
                                 (u32) &D_80800714_chfootwear,
                                 (u32) func_808000B8_chfootwear,
                                 (u32) func_80105834,
                                 (u32) func_80101870,
                                 0x1F40000,
                                 0x0,
                                 0x0,
                                 0x40000000,
                                 0x0,
                                 (u32) func_80108ED0,
                                 0x0,
                                 (u32) func_80800000_chfootwear,
                                 (u32) func_80107C2C,
                                 (u32) func_80104410,
                                 (u32) func_80800364_chfootwear,
                                 0x0};

void func_80800000_chfootwear(Actor* this)
{
    switch (this->unk6C_9) {
        case 0x21A:
            FOOTWEAR_DATA(this)->type = 0;
            break;

        case 0x22E:
            FOOTWEAR_DATA(this)->type = 1;
            break;

        case 0x3DB:
            FOOTWEAR_DATA(this)->type = 2;
            break;

        case 0x16A:
            FOOTWEAR_DATA(this)->type = 3;
            break;

        case 0x471:
            FOOTWEAR_DATA(this)->type = 4;
            break;
    }
    ml_vec3f_copy(FOOTWEAR_DATA(this)->home, this->position);
    this->unk50 = this->rotation[1];
    FOOTWEAR_DATA(this)->angle = 0.0f;
    func_80800424_chfootwear(this, 1);
}

void func_808000B8_chfootwear(Actor* this)
{
    f32 offset[3];
    f32 target[3];

    switch (FOOTWEAR_DATA(this)->state) {
        case 1:
            switch (FOOTWEAR_DATA(this)->type) {
                case 0:
                case 4:
                    _subaddieaudioquick_entrypoint_4(this, this->position, D_80800754_chfootwear, D_80800768_chfootwear);
                    func_800EFCD8(offset, FOOTWEAR_DATA(this)->angle, 40.0f);
                    offset[1] = 0.0f;
                    ml_vec3f_sum(this->position, FOOTWEAR_DATA(this)->home, offset);
                    FOOTWEAR_DATA(this)->angle += 70.0f * time_getDelta();
                    this->rotation[1] = ml_normalizeAngle_f(FOOTWEAR_DATA(this)->angle + 90.0f);
                    break;

                case 1:
                    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800774_chfootwear, 0.25f);
                    break;

                case 2:
                case 3:
                    if (func_8010D23C()) {
                        func_8010D254(target);
                    } else {
                        func_800E3980(target);
                    }
                    func_8010D600(target);
                    this->unk54 = func_80102D78(this, target);
                    func_80102BF8(this, 0.1f, 3.0f, 120.0f);
                    break;
            }
            if (func_80800644_chfootwear(this, character_getActiveIndex()) || _glcutDll_entrypoint_20()) {
                FOOTWEAR_DATA(this)->targetAlpha = 0xFF;
            } else {
                FOOTWEAR_DATA(this)->targetAlpha = 0x78;
            }
            if (this->alpha < FOOTWEAR_DATA(this)->targetAlpha - 5) {
                this->alpha += 5;
            } else if (FOOTWEAR_DATA(this)->targetAlpha + 5 < this->alpha) {
                this->alpha -= 5;
            } else {
                this->alpha = FOOTWEAR_DATA(this)->targetAlpha;
            }
            break;

        case 2:
            if (timer_reachedZero_dupe(&FOOTWEAR_DATA(this)->timer)) {
                func_80800424_chfootwear(this, D_808006E0_chfootwear[FOOTWEAR_DATA(this)->type].unk4 ? 3 : 4);
            }
            break;

        case 3:
            if (func_800F549C(this->unk79_4, D_808006E0_chfootwear[FOOTWEAR_DATA(this)->type].unk4) == 0.0f) {
                func_80800424_chfootwear(this, 4);
            }
            break;

        case 4:
            if (timer_reachedZero_dupe(&FOOTWEAR_DATA(this)->timer)) {
                func_80800424_chfootwear(this, 1);
            }
            break;
    }
}

s32 func_80800364_chfootwear(Actor* this, s32 msg, s32 arg2)
{
    Unk80132ED0* other;

    if (msg == 0x3E) {
        other = *(Unk80132ED0**)&arg2;
        if (other->unk24_22 == 0 && flag_getValue(FLAG2_64F_UNK) && func_80800664_chfootwear(this, other->unk18_5)) {
            this->unk79_4 = other->unk18_5;
            func_80800424_chfootwear(this, 2);
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

void func_80800424_chfootwear(Actor* this, s32 state)
{
    switch (state) {
        case 1:
            _subaddieDll_entrypoint_4(this, 0);
            this->unk64_16 = TRUE;
            actor_enableCollision(this);
            break;

        case 2:
            actor_disableCollision(this);
            _fxsparkle_entrypoint_1(this->position, D_808006E0_chfootwear[FOOTWEAR_DATA(this)->type].sparkle);
            _subaddieDll_entrypoint_4(this, 1);
            this->unk64_16 = FALSE;
            FOOTWEAR_DATA(this)->timer = 1.0f;
            break;

        case 3:
            break;

        case 4:
            this->alpha = 0;
            FOOTWEAR_DATA(this)->timer = 1.0f;
            break;
    }
    FOOTWEAR_DATA(this)->state = state;
}

s32 func_8080050C_chfootwear(Actor* this, s32 character, s32 showDialog)
{
    if (!this->unk64_16) {
        return FALSE;
    }
    if (func_800F6D24(character)) {
        return FALSE;
    }
    if (!func_800F65D0(character)) {
        return FALSE;
    }
    if (!ability_getValue(D_808006E0_chfootwear[FOOTWEAR_DATA(this)->type].ability)) {
        if (showDialog && D_808006E0_chfootwear[FOOTWEAR_DATA(this)->type].textId) {
            _sudialog_entrypoint_0(D_808006E0_chfootwear[FOOTWEAR_DATA(this)->type].textId, 0xE);
        }
        return FALSE;
    }
    if (!character_includedInTransformMask(character, 0x501)) {
        return FALSE;
    }
    if (showDialog && func_800F7C0C(character, D_808006E0_chfootwear[FOOTWEAR_DATA(this)->type].unk2, this->unk50) != 2) {
        return FALSE;
    }
    return TRUE;
}

s32 func_80800644_chfootwear(Actor* this, s32 character)
{
    return func_8080050C_chfootwear(this, character, FALSE);
}

s32 func_80800664_chfootwear(Actor* this, s32 character)
{
    return func_8080050C_chfootwear(this, character, TRUE);
}

ActorData* chfootwear_entrypoint_0()
{
    return &D_80800788_chfootwear;
}
ActorData* chfootwear_entrypoint_1()
{
    return &D_808007D0_chfootwear;
}
ActorData* chfootwear_entrypoint_2()
{
    return &D_80800818_chfootwear;
}
ActorData* chfootwear_entrypoint_3()
{
    return &D_80800860_chfootwear;
}
ActorData* chfootwear_entrypoint_4()
{
    return &D_808008A8_chfootwear;
}
