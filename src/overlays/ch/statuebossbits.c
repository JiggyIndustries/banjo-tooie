#include "ch/statuebossbits.h"

#define STATUEBOSSBITS_DATA(a) ((StatueBossBitsData*)(a)->actorData)

void func_80800270_chstatuebossbits(Actor* this);
void func_80800604_chstatuebossbits(Actor* this, Unk80132ED0* marker);

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800038_chstatuebossbits(Actor* this);
void func_80800030_chstatuebossbits(Actor *arg0);
s32 func_80800224_chstatuebossbits(Actor* this, s32 msg, s32 arg2);
void func_80800360_chstatuebossbits(Actor* this);
void func_8080040C_chstatuebossbits(Actor* this, GraphicsBuffers* gfx);
void func_808002CC_chstatuebossbits(Actor* this);
s32 func_808004D8_chstatuebossbits(Actor* this, s32 msg, s32 arg2);
void func_8080064C_chstatuebossbits(Actor* this);

ActorData D_808006F0_chstatuebossbits = {MARKER_161_DART, PROP_448_TARGITZAN_DART, ASSET_664_MODEL_MT_DART, 1, NULL, func_80800038_chstatuebossbits, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_80800030_chstatuebossbits,
    actor_new, {{-32704, 0}}, func_80800224_chstatuebossbits, NULL};
ActorData D_80800738_chstatuebossbits = {MARKER_2A2_TARGITZAN_DART_BARRIER, PROP_449_TARGITZAN_DART_BARRIER, ASSET_7C2_MODEL_TARGITZAN_DART_BARRIER, 2, NULL, func_80800360_chstatuebossbits, func_80105834, func_8080040C_chstatuebossbits,
    0, 0, 0.0f, FLAG_36F_MT_TARGITZAN_DEFEATED, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_808002CC_chstatuebossbits,
    actor_new, {{-32760, 3074}}, func_808004D8_chstatuebossbits, NULL};
ActorData D_80800780_chstatuebossbits = {MARKER_0AC_DOOR, PROP_450_MT_TARGITZAN_TEMPLE_BOSS_DOOR, ASSET_83F_MODEL_MT_TARGITZAN_TEMPLE_BOSS_DOOR, 4, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, FLAG_36F_MT_TARGITZAN_DEFEATED, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_8080064C_chstatuebossbits,
    actor_new, {{-32760, 11266}}, _chdoor_eventHandler, NULL};
ActorData D_808007C8_chstatuebossbits = {MARKER_158_GENERIC, PROP_44F_TARGITZAN_COLLISION, ASSET_7C3_MODEL_TARGITZAN_COLLISION, 1, NULL, func_80102EC0, func_80105834, func_8010A73C, 0, 0, 0.0f,
    0, 0, {{0, 3072}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768, 3074}}, NULL,
    NULL};
s16 D_80800810_chstatuebossbits[30] = {
    22, 4, 29, ASSET_9C9_SPRITE_DUST, 32, -8996, -9056, 34, 51, 102, 153, 204, 43, 76, 128, 21, 25, 76, 44, -50, 60,
    -50, 50, 100, 50, 14, 5, 10, 0, 0
};
s16 D_8080084C_chstatuebossbits[8] = {19, SFX_407_EGGSHELL_BREAKING, 22, 13000, 13, 435, 460, 0};
s16 D_8080085C_chstatuebossbits[4] = {19, SFX_4F4_SMASH, 24, 0};
s16 D_80800864_chstatuebossbits[22] = {29, ASSET_652_MODEL_TARGITZAN_DART_BARRIER_PIECE, 20, 45, 400, 600, 27, -800, -600, 34, 38, 51, 20, 25, 14, 20, 30, 5, 0, 0, 0, 0};

ActorData* chstatuebossbits_entrypoint_0(void)
{
    return &D_808006F0_chstatuebossbits;
}
ActorData* chstatuebossbits_entrypoint_1(void)
{
    return &D_80800738_chstatuebossbits;
}
ActorData* chstatuebossbits_entrypoint_2(void)
{
    return &D_80800780_chstatuebossbits;
}
ActorData* chstatuebossbits_entrypoint_3(void)
{
    return &D_808007C8_chstatuebossbits;
}
void func_80800030_chstatuebossbits(Actor *arg0)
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
                    other = actorList_getFromMarker(this->unk3C);
                    if (other->unk6C_9 == PROP_449_TARGITZAN_DART_BARRIER)
                    {
                        event_sendToActor(other, EVENT_40_ACTOR_KILLED, (s32)this->unk0);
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
            dir = globalTimer_getTimeMasked(1) ? -1 : 1;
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
        case EVENT_40_ACTOR_KILLED:
            func_80800270_chstatuebossbits(this);
            actorMarker_mark_delete(this->unk0);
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

    retry = flag_getValue(FLAG_088_HAS_ENTERED_TARGITZAN_FIGHT);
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
            ml_vec3f_interpolate(this->position, STATUEBOSSBITS_DATA(this)->unk10, STATUEBOSSBITS_DATA(this)->home, func_800F12D4(this->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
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
    modelRender_setAppendageVisibility(1, (this->unk54s == 0) ? TRUE : FALSE);
    modelRender_setAppendageVisibility(2, (this->unk54s == 1) ? TRUE : FALSE);
    modelRender_setAppendageVisibility(3, (this->unk54s == 2) ? TRUE : FALSE);
    modelRender_setAppendageVisibility(4, (this->unk54s == 3) ? TRUE : FALSE);
    modelRender_setAppendageVisibility(5, FALSE);
    actor_draw(this, gfx);
}

s32 func_808004D8_chstatuebossbits(Actor* this, s32 msg, s32 arg2)
{
    Unk80132ED0* marker;
    Actor* other;

    switch (msg)
    {
        case EVENT_40_ACTOR_KILLED:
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

        case EVENT_07_ACTIVATE:
            func_80101FDC(this, 3);
            func_80103110(this, 1);
            this->unk58 = 3.0f;
            break;

        case EVENT_90_EXPLODER_CREATED:
            other = actorList_getFromMarker(event_getPointer());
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

    active = flag_getValue(FLAG_088_HAS_ENTERED_TARGITZAN_FIGHT) || _glcutDll_entrypoint_20();
    if (active)
    {
        func_80101FDC(this, 1);
    }
    _chdoormake_entrypoint_3(this, 0.0f, 90.0f, 180.0f, 0x102, -1);
    _chdoormake_entrypoint_5(this, 2.0f);
    _chdoormake_entrypoint_8(this, 0xD);
}
