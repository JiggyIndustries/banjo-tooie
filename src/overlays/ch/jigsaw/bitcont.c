#include "ch/jigsawbitcont.h"

void func_80800890_chjigsawbitcont(Actor* this, s32 index, s32 arg2);

#define CONT_DATA(a) ((JigsawBitContData*)(a)->actorData)
#define BIT_DATA(a) ((JigsawBitData*)(a)->actorData)

void func_80800214_chjigsawbitcont(Actor *actor);
void func_808002E4_chjigsawbitcont(Actor* this);
s32 func_80800084_chjigsawbitcont(Actor* this, s32 msg, s32 arg2);
void func_808006D8_chjigsawbitcont(Actor* this);
void func_80800868_chjigsawbitcont(Actor* this);

s16 D_808009A0_chjigsawbitcont[4] = {19, SFX_3E9_UNKNOWN, 24, 0};
JigsawBitContEntry D_808009A8_chjigsawbitcont[1] = {{17, 3, 0.5f, 2.5f, FLAG_40F_GGM_JIGGY_BOULDER_PIECES_RELEASED, FLAG_410_GGM_JIGGY_BOULDER_PIECE_1_COLLECTED}};
ActorData D_808009B8_chjigsawbitcont = {MARKER_264_GGM_JIGGY_BOULDER_PIECE_CONTROLLER, PROP_180_GGM_JIGGY_BOULDER_PIECE_CONTROLLER, 0, 1, NULL, func_80800214_chjigsawbitcont, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{8, 4}}, NULL, NULL, 0x28, 0, func_808002E4_chjigsawbitcont,
    actor_new, {{-32768, 514}}, func_80800084_chjigsawbitcont, NULL};
s16 D_80800A00_chjigsawbitcont[20] = {29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 12, 20, 34, 76, 102, 25, 12, 42, 0, 2, 128, 192, 21, 0, 2, 22, 4, 0};
ActorData D_80800A28_chjigsawbitcont = {MARKER_263_GGM_JIGGY_BOULDER_PIECE, PROP_17F_GGM_JIGGY_BOULDER_PIECE, ASSET_6A5_MODEL_GGM_JIGGY_BOULDER_PIECE, 1, NULL, func_808006D8_chjigsawbitcont, func_80105834, actor_draw,
    0x5DC, 0, 0.8f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_80800868_chjigsawbitcont,
    actor_new, {{-32768, 2}}, NULL, NULL};

void func_80800000_chjigsawbitcont(Actor* this, s32 state)
{
    func_80101FDC(this, state);
    if (state == 2 && !flag_getValue(D_808009A8_chjigsawbitcont[this->unk74_7].flag)) {
        flag_setValueTrue(D_808009A8_chjigsawbitcont[this->unk74_7].flag);
        actor_queueSpawnCall(this, 0);
    }
}

s32 func_80800084_chjigsawbitcont(Actor* this, s32 msg, s32 arg2)
{
    JigsawBitContMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(this, 0);
    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            if (arg2 == -1) {
                _chjigsawcollect_entrypoint_1(&this, D_808009A8_chjigsawbitcont[this->unk74_7].jiggyId, 0);
            } else {
                for (i = 0; i < D_808009A8_chjigsawbitcont[this->unk74_7].count; i++) {
                    if (!flag_getValue(D_808009A8_chjigsawbitcont[this->unk74_7].firstFlag + i)) {
                        func_80800890_chjigsawbitcont(this, i, arg2);
                    } else {
                        mem->collected++;
                    }
                }
            }
            break;

        case EVENT_0A_TRIGGER:
            if (!this->unk74_21) {
                func_80100120(this);
            }
            if (arg2 == this->unk74_7 && !flag_getValue(D_808009A8_chjigsawbitcont[this->unk74_7].flag)) {
                func_80800000_chjigsawbitcont(this, 2);
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

// Per frame: counts down the music cue; on expiry fades out track 5 while pieces are still missing.
void func_80800214_chjigsawbitcont(Actor *actor)
{
    JigsawBitContMem *counter;

    counter = actor_getAdditionalMem(actor, 0);
    // Matching: empty triple test burns temporaries.
    if (actor->unk74_7 && actor->unk74_7 && actor->unk74_7) {
    }
    if (actor->unk64_20) {
        CONT_DATA(actor)->timer -= time_getDelta();
        if (CONT_DATA(actor)->timer < 0.0f) {
            CONT_DATA(actor)->timer = 0.0f;
            actor->unk64_20 = 0;
            if (counter->collected < D_808009A8_chjigsawbitcont[actor->unk74_7].count &&
                comusic_isTrackQueued(5)) {
                func_800FCAE0(5, 0, 0x1F40);
                func_800FCA90(5);
            }
        }
    }
}

void func_808002E4_chjigsawbitcont(Actor* this)
{
    Prop* props[3];
    JigsawBitContMem* mem;
    s32 count;
    s32 i;

    mem = actor_getAdditionalMem(this, 0);
    this->unk74_7 = this->unk74_7 - 50;
    if (this->unk74_7 != 0) {
        actor_mark_delete(this);
        return;
    }
    if (collectable_isCollected(D_808009A8_chjigsawbitcont[this->unk74_7].jiggyId, TYPE_1_JIGGY)) {
        actor_mark_delete(this);
        return;
    }
    mem->collected = 0;
    count = _gccubesearch_entrypoint_9(PROP_312_GGM_JIGGY_BOULDER_PIECE_SPAWN, props, 3);
    for (i = 0; i < count; i++) {
        ml_vec3s_to_vec3f(mem->positions[i], props[i]->position);
    }
    if (flag_getValue(D_808009A8_chjigsawbitcont[this->unk74_7].flag)) {
        actor_queueSpawnCall(this, 1);
    }
}

void func_8080040C_chjigsawbitcont(Actor* this)
{
    Actor* controller;
    JigsawBitContMem* mem;
    f32 frac;

    controller = actorList_getFromMarker(this->unk3C);
    mem = actor_getAdditionalMem(controller, 0);
    mem->collected++;
    flag_setValueTrue(D_808009A8_chjigsawbitcont[controller->unk74_7].firstFlag + this->unk6C_0);
    if (D_808009A8_chjigsawbitcont[controller->unk74_7].count == mem->collected) {
        collectable_collectItem(D_808009A8_chjigsawbitcont[controller->unk74_7].jiggyId, TYPE_1_JIGGY);
        func_800FC660(5);
        actor_queueSpawnCall(controller, -1);
        return;
    }
    if (!controller->unk64_20) {
        frac = (f32)mem->collected / D_808009A8_chjigsawbitcont[controller->unk74_7].count;
        CONT_DATA(controller)->timer = 1.75f * frac;
        func_800FC660(5);
    } else {
        frac = 1.0f / D_808009A8_chjigsawbitcont[controller->unk74_7].count;
        CONT_DATA(controller)->timer += 1.75f * frac;
        func_800FCAE0(5, 0x7FFF, 8000);
    }
    controller->unk64_20 = TRUE;
}

ActorData* chjigsawbitcont_entrypoint_0(void)
{
    return &D_808009B8_chjigsawbitcont;
}

void func_80800570_chjigsawbitcont(Actor* this, s32 state)
{
    func_80101FDC(this, state);
    switch (this->unk70_10) {
        case 2:
            this->unk79_4 = 3;
            BIT_DATA(this)->unkC = rand_fBounded(0.0f, 250.0f);
            _subaddiebounce_entrypoint_0(this);
            this->unk64_16 = TRUE;
            break;

        case 3:
            ml_vec3f_copy(this->position, BIT_DATA(this)->home);
            _subaddieDll_entrypoint_4(this, 0);
            break;

        case 4:
            ml_vec3f_copy(this->position, BIT_DATA(this)->home);
            this->unk64_16 = TRUE;
            break;
    }
}

void func_80800634_chjigsawbitcont(Actor* this)
{
    if (func_800E3E8C(this->position, 50.0f) && !(globalTimer_getTime() & 3) && rand_f() < 0.1f) {
        func_800BBCB8(this->position, NULL, 1.0f, 2, D_80800A00_chjigsawbitcont);
    }
    if (func_8010C9B0(this->position, 50)) {
        func_8080040C_chjigsawbitcont(this);
        actor_mark_delete(this);
    }
}

void func_808006D8_chjigsawbitcont(Actor* this)
{
    f32 dt;

    switch (this->unk70_10) {
        case 1:
            this->unk64_16 = FALSE;
            if (this->unk58 > 0.0f) {
                this->unk58 -= time_getDelta();
            } else {
                func_80800570_chjigsawbitcont(this, 2);
            }
            break;

        case 2:
            dt = time_getDelta();
            func_80800634_chjigsawbitcont(this);
            if (this->unk79_4 >= 3) {
                if (_subaddiebounce_entrypoint_1(this)) {
                    this->unk79_4 = 2;
                    _subaddieaudioquick_entrypoint_2(this, this->position, D_808009A0_chjigsawbitcont);
                }
                this->rotation[1] += 360.0f * dt;
                this->rotation[0] += 360.0f * dt;
            } else if (_subaddiebounce_entrypoint_2(this)) {
                this->unk79_4--;
                if (this->unk79_4 <= 0) {
                    func_80800570_chjigsawbitcont(this, 3);
                }
                _subaddieaudioquick_entrypoint_2(this, this->position, D_808009A0_chjigsawbitcont);
            }
            break;

        case 3:
        case 4:
            func_80800634_chjigsawbitcont(this);
            break;
    }
}

void func_80800868_chjigsawbitcont(Actor* this)
{
    this->scale = 0.2f;
    BIT_DATA(this)->unk1C = -1500.0f;
    BIT_DATA(this)->unkC = 840.0f;
}

void func_80800890_chjigsawbitcont(Actor* this, s32 index, s32 arg2)
{
    Actor* bit;
    JigsawBitContMem* mem;

    bit = spawn_child_actor(PROP_17F_GGM_JIGGY_BOULDER_PIECE, &this);
    mem = actor_getAdditionalMem(this, 0);
    bit->unk6C_0 = index;
    ml_vec3f_copy(BIT_DATA(bit)->home, mem->positions[bit->unk6C_0]);
    bit->unk3C = this->unk0;
    bit->unk58 = rand_fBounded(D_808009A8_chjigsawbitcont[this->unk74_7].minDelay, D_808009A8_chjigsawbitcont[this->unk74_7].maxDelay);
    switch (arg2) {
        case 0:
            _subaddieDll_entrypoint_4(bit, 1);
            break;

        case 1:
            func_80800570_chjigsawbitcont(bit, 4);
            break;
    }
}

ActorData* chjigsawbitcont_entrypoint_1(void)
{
    return &D_80800A28_chjigsawbitcont;
}
