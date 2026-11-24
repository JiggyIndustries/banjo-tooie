#include "ch/statuebossbits.h"

#define STATUEBOSSBITS_DATA(a) ((StatueBossBitsData*)(a)->actorData)

void func_80800270_chstatuebossbits(Actor* this);
void func_80800604_chstatuebossbits(Actor* this, Unk80132ED0* marker);

extern void _chdoor_entrypoint_0();
extern void _chdoor_entrypoint_1();

void func_80800038_chstatuebossbits(Actor* this);
void func_80800030_chstatuebossbits(s32 arg0);
s32 func_80800224_chstatuebossbits(Actor* this, s32 msg, s32 arg2);
void func_80800360_chstatuebossbits(Actor* this);
void func_8080040C_chstatuebossbits(Actor* this, GraphicsBuffers* gfx);
void func_808002CC_chstatuebossbits(Actor* this);
s32 func_808004D8_chstatuebossbits(Actor* this, s32 msg, s32 arg2);
void func_8080064C_chstatuebossbits(Actor* this);

ActorData D_808006F0_chstatuebossbits = {353, 1096, 0x664, 1, NULL, func_80800038_chstatuebossbits, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_80800030_chstatuebossbits,
    func_80107C2C, {{-32704, 0}}, func_80800224_chstatuebossbits, 0, 0};
ActorData D_80800738_chstatuebossbits = {674, 1097, 0x7C2, 2, NULL, func_80800360_chstatuebossbits, func_80105834, func_8080040C_chstatuebossbits,
    0, 0, 0.0f, 0x36F, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_808002CC_chstatuebossbits,
    func_80107C2C, {{-32760, 3074}}, func_808004D8_chstatuebossbits, 0, 0};
ActorData D_80800780_chstatuebossbits = {172, 1104, 0x83F, 4, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0, 0.0f, 0x36F, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_8080064C_chstatuebossbits,
    func_80107C2C, {{-32760, 11266}}, _chdoor_entrypoint_1, 0, 0};
ActorData D_808007C8_chstatuebossbits = {344, 1103, 0x7C3, 1, NULL, func_80102EC0, func_80105834, func_8010A73C, 0, 0, 0.0f,
    0, 0, {{0, 3072}}, NULL, NULL, 0, 0, NULL, func_80107C2C, {{-32768, 3074}}, NULL,
    0, 0};
s32 D_80800810_chstatuebossbits[15] = {0x160004, 0x1D09C9, 0x20DCDC, 0xDCA00022, 0x330066, 0x9900CC, 0x2B004C, 0x800015,
    0x19004C, 0x2CFFCE, 0x3CFFCE, 0x320064, 0x32000E, 0x5000A, 0};
s16 D_8080084C_chstatuebossbits[8] = {19, 1031, 22, 13000, 13, 435, 460, 0};
s32 D_8080085C_chstatuebossbits[2] = {0x1304F4, 0x180000};
s32 D_80800864_chstatuebossbits[11] = {0x1D0652, 0x14002D, 0x1900258, 0x1BFCE0, 0xFDA80022, 0x260033, 0x140019, 0xE0014, 0x1E0005, 0, 0};

ActorData* chstatuebossbits_entrypoint_0()
{
    return &D_808006F0_chstatuebossbits;
}
ActorData* chstatuebossbits_entrypoint_1()
{
    return &D_80800738_chstatuebossbits;
}
ActorData* chstatuebossbits_entrypoint_2()
{
    return &D_80800780_chstatuebossbits;
}
ActorData* chstatuebossbits_entrypoint_3()
{
    return &D_808007C8_chstatuebossbits;
}
void func_80800030_chstatuebossbits(s32 arg0)
{
}

void func_80800038_chstatuebossbits(Actor* this)
{
    s32 hit;
    s32 defeated;
    Actor* other;
    s32 done;
    s32 dir;

    switch (this->unk70_10)
    {
        case 1:
            this->unk3C = NULL;
            func_800EA600(func_80109FB8, this->unk0);
            hit = func_8010B990(this, 0x100005);
            func_800EA614();
            this->rotation[2] += time_getDelta() * 150.0f;
            if (hit)
            {
                defeated = FALSE;
                if (this->unk3C != NULL)
                {
                    other = func_80106790(this->unk3C);
                    if (other->unk6C_9 == 0x449)
                    {
                        event_sendToActor(other, 0x40, (s32)this->unk0);
                        if (other->unk54s >= 3)
                        {
                            defeated = TRUE;
                        }
                    }
                }
                ml_translateAngleDist(this->position, this->rotation[1] + 180.0f, 100.0f);
                func_80800270_chstatuebossbits(this);
                actor_disableCollision(this);
                if (defeated)
                {
                    func_80101FDC(this, 3);
                    _subaddiefade_entrypoint_3(this);
                }
                else
                {
                    func_80101FDC(this, 2);
                    this->unk58 = 1.4f;
                }
            }
            break;

        case 2:
            done = timer_reachedZero(&this->unk58);
            dir = func_8001210C(1) ? -1 : 1;
            this->rotation[0] = ml_map_f(this->unk58, 0.0f, 1.4f, 0.0f, 10.0f) * dir;
            if (done)
            {
                _subaddiefade_entrypoint_3(this);
            }
            break;
    }
}

s32 func_80800224_chstatuebossbits(Actor* this, s32 msg, s32 arg2)
{
    switch (msg)
    {
        case 0x40:
            func_80800270_chstatuebossbits(this);
            func_800FFA88(this->unk0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800270_chstatuebossbits(Actor* this)
{
    func_800BBCB8(this->position, NULL, this->scale, 2, D_80800810_chstatuebossbits);
    func_8010D930(4, -1, this->position, D_8080084C_chstatuebossbits);
}

void func_808002CC_chstatuebossbits(Actor* this)
{
    s32 retry;

    retry = flag_getValue(FLAG_088_RETRY_BOSS_TARGITZAN);
    ml_vec3f_copy(STATUEBOSSBITS_DATA(this)->home, this->position);
    ml_vec3f_copy(STATUEBOSSBITS_DATA(this)->unk10, this->position);
    this->unk54s = 0;
    STATUEBOSSBITS_DATA(this)->unk10[1] -= 180.0f;
    if (retry)
    {
        func_80101FDC(this, 1);
        actor_enableCollision(this);
    }
    else
    {
        this->position[1] = STATUEBOSSBITS_DATA(this)->unk10[1];
    }
}

void func_80800360_chstatuebossbits(Actor* this)
{
    s32 done;

    switch (this->unk70_10)
    {
        case 1:
            break;

        case 2:
            break;

        case 3:
            done = timer_reachedZero(&this->unk58);
            func_800EFE50(this->position, STATUEBOSSBITS_DATA(this)->unk10, STATUEBOSSBITS_DATA(this)->home, func_800F12D4(this->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
            if (done)
            {
                func_80101FDC(this, 1);
                func_80103110(this, 0);
                actor_enableCollision(this);
            }
            break;
    }
}

void func_8080040C_chstatuebossbits(Actor* this, GraphicsBuffers* gfx)
{
    func_800DF744(1, (this->unk54s == 0) ? TRUE : FALSE);
    func_800DF744(2, (this->unk54s == 1) ? TRUE : FALSE);
    func_800DF744(3, (this->unk54s == 2) ? TRUE : FALSE);
    func_800DF744(4, (this->unk54s == 3) ? TRUE : FALSE);
    func_800DF744(5, FALSE);
    func_80101870(this, gfx);
}

s32 func_808004D8_chstatuebossbits(Actor* this, s32 msg, s32 arg2)
{
    Unk80132ED0* marker;
    Actor* other;

    switch (msg)
    {
        case 0x40:
            marker = *(Unk80132ED0**)&arg2;
            this->unk54s++;
            func_80800604_chstatuebossbits(this, marker);
            if (this->unk54s >= 3)
            {
                func_800EC398(marker, STATUEBOSSBITS_DATA(this)->home);
                STATUEBOSSBITS_DATA(this)->home[1] = this->position[1];
                _chexploder_entrypoint_3(this, STATUEBOSSBITS_DATA(this)->home, 0xC);
                _subaddieaudioquick_entrypoint_2(this, this->position, D_8080085C_chstatuebossbits);
            }
            break;

        case 7:
            func_80101FDC(this, 3);
            func_80103110(this, 1);
            this->unk58 = 3.0f;
            break;

        case 0x90:
            other = func_80106790(func_80101080());
            _chexploder_entrypoint_9(other, 2, 0);
            _chexploder_entrypoint_9(other, 5, 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800604_chstatuebossbits(Actor* this, Unk80132ED0* marker)
{
    f32 pos[3];

    func_800EC398(marker, pos);
    func_800BBCB8(pos, pos, 1.0f, 4, D_80800864_chstatuebossbits);
}

void func_8080064C_chstatuebossbits(Actor* this)
{
    s32 active;

    active = flag_getValue(FLAG_088_RETRY_BOSS_TARGITZAN) || _glcutDll_entrypoint_20();
    if (active)
    {
        func_80101FDC(this, 1);
    }
    _chdoormake_entrypoint_3(this, 0.0f, 90.0f, 180.0f, 0x102, -1);
    _chdoormake_entrypoint_5(this, 2.0f);
    _chdoormake_entrypoint_8(this, 0xD);
}
