#include "ch/linkpipefan.h"

#define LINKPIPEFAN_DATA(a) ((LinkPipeFanData*)((a)->actorData))

void func_808003B4_chlinkpipefan(Actor* this, s32 state);

void func_80800080_chlinkpipefan(Actor* this);
void func_80800000_chlinkpipefan(Actor* this);
s32 func_80800638_chlinkpipefan(Actor* this, s32 msg, s32 arg2);

s16 D_80800910_chlinkpipefan[6] = {19, SFX_4A9_UNKNOWN, 22, 24000, 27, 0};
s16 D_8080091C_chlinkpipefan[34] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 1024, 1536, 34, 512, 640, 1536, 2048, 21, 0, 38, 25, 0, 7, 44, -20, 20, -20, 20,
    40, 20, 32, 24672, 24704, 10, -20, -50, -20, 20, 50, 20, 0
};
s16 D_80800960_chlinkpipefan[26] = {
    29, ASSET_9D9_SPRITE_BUBBLE, 27, 200, 400, 14, 50, 150, 21, 0, 253, 43, 1024, 1536, 32, -8482, -34, 34, 12, 25,
    25, 38, 45, 200, 400, 0
};
s16 D_80800994_chlinkpipefan[6] = {19, SFX_4C8_BREAK, 22, 28000, 27, 0};
s16 D_808009A0_chlinkpipefan[6] = {19, SFX_52B_FREEZE, 22, 20000, 27, 0};
s16 D_808009AC_chlinkpipefan[6] = {19, SFX_4A0_METAL_BREAK, 22, 28000, 27, 0};
s16 D_808009B8_chlinkpipefan[8] = {19, SFX_546_BIG_FISH_TOOTH_HIT, 10, 128, 22, 28000, 27, 0};
ActorData D_808009C8_chlinkpipefan = {MARKER_133_LINK_PIPE_FAN, PROP_29C_LINK_PIPE_FAN, ASSET_6F1_MODEL_WATER_SUPPLY_PIPE_FAN, 2, NULL, func_80800080_chlinkpipefan, func_80105834, actor_drawWithPreDrawEvent,
    0x1770, 0, 0.0f, 0, 0, {{130, 4096}}, NULL, func_80108ED0, 0, 0, func_80800000_chlinkpipefan,
    actor_new, {{-32768, 1024}}, func_80800638_chlinkpipefan, NULL};

void func_80800000_chlinkpipefan(Actor* this)
{
    if ((s32)this->unk74_7 < 0x33 || (s32)this->unk74_7 >= 0x3A) {
        actorMarker_mark_delete(this->unk0);
    }
    if (flag_getValue(this->unk74_7 + FLAG_15C_DOUBLOON_JRL_NEAR_CAVE_OPPOSITE_ENTRANCE_4)) {
        actorMarker_mark_delete(this->unk0);
    }
    LINKPIPEFAN_DATA(this)->timer = 1.5f;
}

void func_80800080_chlinkpipefan(Actor* this)
{
    switch (this->unk70_10) {
        case 1:
            this->rotation[2] = func_800F1FF0(this->rotation[2], 0.0f, 0.1f, 0.1f, 3.0f);
            break;

        case 2:
            if (timer_reachedValueInc(&LINKPIPEFAN_DATA(this)->timer, 1.5f)) {
                this->unk54 = 450.0f;
            } else {
                this->unk54 = ml_map_f(LINKPIPEFAN_DATA(this)->timer, 1.5f, 0, 450.0f, 0);
            }
            break;

        case 3:
            if (timer_reachedValueDec(&LINKPIPEFAN_DATA(this)->timer, 0.75f)) {
                if (timer_reachedZero_dupe(&this->unk58)) {
                    func_808003B4_chlinkpipefan(this, 2);
                }
            } else {
                this->unk54 = ml_map_f(LINKPIPEFAN_DATA(this)->timer, 1.5f, 0, 450.0f, 0);
            }
            break;

        case 4:
            if (timer_reachedZero_dupe(&LINKPIPEFAN_DATA(this)->timer)) {
                this->unk54 = 0.0f;
                if (timer_reachedZero_dupe(&this->unk58)) {
                    func_808003B4_chlinkpipefan(this, 2);
                }
            } else {
                this->unk54 = ml_map_f(LINKPIPEFAN_DATA(this)->timer, 1.5f, 0, 450.0f, 0);
            }
            break;
    }
    LINKPIPEFAN_DATA(this)->prevYaw = this->rotation[2];
    this->rotation[2] = ml_normalizeAngle_f(this->rotation[2] + time_getDelta() * this->unk54);
    if (ml_remainder_f(LINKPIPEFAN_DATA(this)->prevYaw, 90.0f) > ml_remainder_f(this->rotation[2], 90.0f) && this->unk54 > 225.0f) {
        func_800C4208(SFX_3FF_CLAW_SWIPE, ml_map_f(this->unk54, 225.0f, 450.0f, 0.3f, 0.6f) + rand_fBounded(-0.05f, 0.05f), 0x4A38, this->position, 200.0f, 1500.0f);
    }
    if (this->unk54 != 0.0f) {
        _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800910_chlinkpipefan);
        _subaddieaudioloop_entrypoint_0(this, ml_map_f(this->unk54, 225.0f, 450.0f, 0.4f, 0.8f));
    }
    if (this->unk6C_0) {
        this->unk6C_0--;
    }
    if (func_801065A4(this)) {
        _glid_entrypoint_0(func_801065A4(this), 1, (GlIdRunFunc) _chlinkpipefan_entrypoint_0, this->unk0);
    }
    func_8010A654(this, this->unk70_10 == 4);
}

void func_808003B4_chlinkpipefan(Actor* this, s32 state)
{
    switch (state) {
        case 1:
            this->rotation[2] = ml_remainder_f(this->rotation[2], 90.0f);
            if (this->rotation[2] > 45.0f) {
                this->rotation[2] = 90.0f - this->rotation[2];
            }
            flag_setValueTrue(this->unk74_7 + FLAG_15C_DOUBLOON_JRL_NEAR_CAVE_OPPOSITE_ENTRANCE_4);
            func_800BBCB8(this->position, this->position, 1.0f, 4, D_8080091C_chlinkpipefan);
            func_800BBCB8(this->position, this->position, 1.0f, 10, D_80800960_chlinkpipefan);
            _subaddieaudioquick_entrypoint_2(this, this->position, D_80800994_chlinkpipefan);
            _chskeletonexplode_entrypoint_7(this, this->position);
            break;

        case 2:
            func_80101FDC(this, state);
            break;

        case 3:
            func_80101FDC(this, state);
            this->unk58 = 5.0f;
            break;

        case 4:
            this->unk58 = 5.0f;
            if ((s32)this->unk70_10 != 4) {
                _subaddieaudioquick_entrypoint_2(this, this->position, D_808009A0_chlinkpipefan);
                func_80101FDC(this, state);
            }
            break;
    }
}

void chlinkpipefan_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    Vtx* end;
    u8 alpha;

    alpha = func_800F12D4(actorList_getFromMarker(arg4)->unk54, 225.0f, 450.0f, 0.0f, 255.0f);
    for (end = dst + count; dst < end; dst++) {
        dst->v.cn[3] = alpha;
    }
}

s32 func_80800638_chlinkpipefan(Actor* this, s32 msg, s32 arg2)
{
    Actor* other;

    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            if (this->unk70_10 != 4) {
                if ((s32)this->unk0->unk18_17 == 0xF) {
                    func_800F79DC(character_getActiveIndex(), 6, this->unk0);
                    return TRUE;
                }
                if (this->unk0->unk18_17 == 1) {
                    func_800F79DC(character_getActiveIndex(), 3, this->unk0);
                }
            }
            return TRUE;

        case EVENT_3F_ACTOR_HIT:
            if (actorList_getFromMarker(*(Unk80132ED0**)&arg2)->unk6C_9 == PROP_15C_ICE_EGG) {
                func_808003B4_chlinkpipefan(this, 4);
            } else if (this->unk0->unk18_17 == 1 && this->unk70_10 != 4) {
                func_808003B4_chlinkpipefan(this, 3);
            }
            if (this->unk6C_0 == 0) {
                if (this->unk70_10 == 4) {
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808009B8_chlinkpipefan);
                } else {
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808009AC_chlinkpipefan);
                }
            }
            this->unk6C_0 = 8;
            return TRUE;

        case EVENT_40_ACTOR_KILLED:
            if (this->unk70_10 == 4 && this->unk54 <= 45.0f) {
                func_808003B4_chlinkpipefan(this, 1);
            }
            return TRUE;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(this);
            func_800DF6BC(ml_map_f(this->unk54, 0.0f, 225.0f, 255.0f, 0.0f), 0xFF);
            modelRender_setAppendageVisibility(1, 1);
            return TRUE;

        case EVENT_0F_SKELETON_EXPLODE_CREATED:
            other = actorList_getFromMarker(event_getPointer());
            _chskeletonexplode_entrypoint_3(other, 1, 0);
            _chskeletonexplode_entrypoint_4(other, 7);
            _chskeletonexplode_entrypoint_5(other, ml_map_f(this->unk54, 0.0f, 225.0f, 255.0f, 0.0f));
            actorMarker_mark_delete(this->unk0);
            return TRUE;
    }
    return FALSE;
}

ActorData* chlinkpipefan_entrypoint_1(void)
{
    return &D_808009C8_chlinkpipefan;
}
