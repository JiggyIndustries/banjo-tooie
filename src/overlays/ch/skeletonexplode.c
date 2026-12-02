#include "ch/skeletonexplode.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} SkeletonExplodeData;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ u8 unk3C;
} SkeletonExplodeEntry;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s32 unk4[0x3C];
    /* 0xF4 */ u8 unkF4;
    /* 0xF5 */ u8 unkF5;
} SkeletonExplodeMem;

void func_808001BC_chskeletonexplode(Actor* this);
void func_80800034_chskeletonexplode(Actor* this);
void func_80800000_chskeletonexplode(Actor* this);
s32 func_8080100C_chskeletonexplode(Actor* this, s32 msg, s32 arg2);

s16 D_80801090_chskeletonexplode[12] = {19, SFX_415_HITTING_AN_ENEMY_1, 13, 230, 256, 22, 8000, 1, 1500, 2500, 0, 0};
s16 D_808010A8_chskeletonexplode[12] = {19, SFX_416_HITTING_AN_ENEMY_2, 13, 230, 256, 22, 8000, 1, 1500, 2500, 0, 0};
s16 D_808010C0_chskeletonexplode[12] = {19, SFX_417_HITTING_AN_ENEMY_3, 13, 230, 256, 22, 8000, 1, 1500, 2500, 0, 0};
s16 D_808010D8_chskeletonexplode[12] = {19, SFX_45A_METALLIC_THUD, 13, 230, 256, 22, 8000, 1, 1500, 2500, 0, 0};
s16 D_808010F0_chskeletonexplode[12] = {19, SFX_40B_WOOD_BREAKING_1, 13, 243, 268, 22, 8000, 1, 1500, 2500, 0, 0};
s16 D_80801108_chskeletonexplode[12] = {19, SFX_41F_ORANGE_SPLAT, 13, 243, 268, 22, 8000, 1, 1500, 2500, 0, 0};
s16 D_80801120_chskeletonexplode[12] = {19, SFX_4A0_METAL_BREAK, 13, 243, 268, 22, 8000, 1, 1500, 2500, 0, 0};
ActorData D_80801138_chskeletonexplode = {MARKER_2C4_SKELETON_EXPLODE, PROP_304_SKELETON_EXPLODE, 0xFFFF, 1, NULL, func_808001BC_chskeletonexplode, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{128, 1060}}, func_80800034_chskeletonexplode, NULL, 0, 0xF8,
    func_80800000_chskeletonexplode, actor_new, {{-32640, 2}}, func_8080100C_chskeletonexplode,
    NULL};

void func_80800000_chskeletonexplode(Actor* this)
{
    SkeletonExplodeMem* mem;

    mem = actor_getAdditionalMem(this, 1);
    this->unk58 = 0.0f;
    mem->unk0 = 0.0f;
}

void func_80800034_chskeletonexplode(Actor* this)
{
    if (this->unk0->unk10 != 0) {
        func_800ADFE0(this->unk0->unk10);
        this->unk0->unk10 = 0;
    }
}

void func_8080007C_chskeletonexplode(Actor* this, f32 pos[3])
{
    SkeletonExplodeMem* mem;

    mem = actor_getAdditionalMem(this, 1);
    if (mem->unk0 > 0.0f) {
        mem->unk0 -= time_getDelta();
    } else {
        switch (mem->unkF4) {
            case 0:
                break;

            case 1:
                _subaddieaudioquick_entrypoint_2(this, pos, D_80801090_chskeletonexplode);
                break;

            case 2:
                _subaddieaudioquick_entrypoint_2(this, pos, D_808010A8_chskeletonexplode);
                break;

            case 3:
                _subaddieaudioquick_entrypoint_2(this, pos, D_808010C0_chskeletonexplode);
                break;

            case 4:
                _subaddieaudioquick_entrypoint_2(this, pos, D_808010D8_chskeletonexplode);
                break;

            case 5:
                _subaddieaudioquick_entrypoint_2(this, pos, D_808010F0_chskeletonexplode);
                break;

            case 6:
                _subaddieaudioquick_entrypoint_2(this, pos, D_80801108_chskeletonexplode);
                break;

            case 7:
                _subaddieaudioquick_entrypoint_2(this, pos, D_80801120_chskeletonexplode);
                break;
        }
        mem->unk0 = 0.25f;
    }
}

void func_808001BC_chskeletonexplode(Actor* this)
{
    SkeletonExplodeEntry* entry;
    f32 point[3];
    f32 step[3];
    f32 normal[3];
    u32 i;
    f32 from[3];
    f32 to[3];
    f32 speed;
    s32 done;
    f32 dt;
    f32 limit;
    f32 dist;

    entry = actor_getAdditionalMem(this, 0);
    done = TRUE;
    dt = time_getDelta();
    if (this->unk58 < 5.0f) {
        this->unk58 += dt;
    } else {
        _subaddiefade_entrypoint_3(this);
    }
    for (i = 0; i < this->unk6C_0; i++) {
        if (entry->unk3C != 1) {
            entry++;
            continue;
        }
        ml_getScaledVec3f(step, entry->unk24, dt);
        ml_vec3f_sum(point, entry->unkC, entry->unk0);
        ml_vec3f_add(point, this->position);
        done = FALSE;
        ml_vec3f_copy(from, point);
        ml_vec3f_copy(to, from);
        ml_vec3f_add(to, step);
        ml_vec3f_add(to, step);
        if (this->position[1] - to[1] > 2000.0f) {
            entry->unk3C = 2;
        } else if (mapModel_intersectLine(from, to, normal, 0x20020)) {
            speed = ml_vec3f_magnitude(entry->unk24);
            limit = ml_vec3f_magnitude(step) * 2;
            dist = ml_vec3f_distance(from, to);
            if (dist < limit) {
                ml_vec3f_apply_scale(step, (dist / limit) * 0.9f);
            }
            func_800EFDE8(entry->unk24, entry->unk24, normal);
            ml_vec3f_set_length(entry->unk24, speed * 0.35f);
            ml_vec3f_apply_scale(entry->unk30, 0.35f);
            if (speed < 250.0f) {
                entry->unk3C = 2;
            }
            func_8080007C_chskeletonexplode(this, to);
        } else {
            entry->unk24[0] *= 0.95f;
            entry->unk24[2] *= 0.95f;
            entry->unk24[1] += ((SkeletonExplodeData*)&this->actorData)->unk1C * time_getDelta();
            ml_vec3f_add(entry->unk18, entry->unk30);
            ml_vec3f_apply_scale(entry->unk30, 0.99f);
        }
        ml_vec3f_add(entry->unk0, step);
        entry++;
    }
    if (done) {
        _subaddiefade_entrypoint_3(this);
    }
}

void func_808004DC_chskeletonexplode(Actor* this, Actor* src, s32 arg2, s32 arg3)
{
    this->rotation[0] = src->rotation[0];
    this->rotation[2] = src->rotation[2];
    this->rotation[1] = src->rotation[1];
    this->scale = src->scale;
    func_80103140(this, arg2, arg3);
    this->unk74_0 = src->unk74_0;
    this->unk7A_9 = src->unk7A_9;
    this->unk7A_12 = src->unk7A_12;
}

void func_80800594_chskeletonexplode(Actor* this)
{
    SkeletonExplodeData* data = (SkeletonExplodeData*)&this->actorData;

    data->unk18 = 15.0f;
    data->unk0 = 15.0f;
    data->unk10 = 800.0f;
    data->unk14 = 1000.0f;
    data->unk1C = -2000.0f;
}

void func_808005CC_chskeletonexplode(Actor* this, Actor* src, f32 pos[3])
{
    DbSkeleton *skeleton;
    AnimCtrl* anctrl;
    AnimMtxList* mtxList;
    BoneTransformList* transforms;
    SkeletonExplodeEntry* entry;
    u32 i;
    s32 bone;
    f32 yaw;
    f32 pitch;
    f32 point[3];
    s32 pad[4];

    skeleton = modelbin_getSkeleton(actor_getModel(this->unk0));
    anctrl = func_80104248(src);
    func_8008C200(this->unk0->unk10, skeleton, func_8008AEDC(anctrl));
    transforms = func_8008C27C(func_8008AEDC(anctrl));
    this->unk6C_0 = func_800AE124(this->unk0->unk10);
    mtxList = func_800AE080(this->unk0->unk10);
    actor_reallocAdditionalMem(this, 0, this->unk6C_0 * sizeof(SkeletonExplodeEntry));
    entry = actor_getAdditionalMem(this, 0);
    for (i = 0; i < this->unk6C_0; i++) {
        bone = _dbskeleton_entrypoint_4(skeleton, i);
        func_800F2C1C(func_800ADE50(mtxList, skeleton, bone), entry->unk18);
        func_800AE630(mtxList, skeleton, bone, entry->unk0);
        ml_vec3f_sum(point, this->position, entry->unk0);
        yaw = func_800F1DF4(point, pos) - this->rotation[1];
        _dbskeleton_entrypoint_2(skeleton, bone, entry->unkC);
        ml_vec3f_subtract(entry->unk0, entry->unkC);
        pitch = rand_fBounded(-20.0f, 20.0f);
        func_800EEC30(entry->unk24, pitch + 130.0f, rand_fBounded(-65.0f, 65.0f) + yaw, 1000.0f);
        entry->unk3C = 1;
        entry++;
    }
    for (i = 0; i < this->unk6C_0; i++) {
        entry = (SkeletonExplodeEntry*)actor_getAdditionalMem(this, 0) + i;
        if (entry->unk3C == 4) {
            boneTransformList_getBoneTranslation(transforms, _dbskeleton_entrypoint_4(skeleton, i), entry->unk0);
            ml_vec3f_apply_scale(entry->unk0, _dbskeleton_entrypoint_1(skeleton));
        }
    }
}

void func_80800894_chskeletonexplode(Actor* this, Actor* src, f32 pos[3])
{
    DbSkeleton *skeleton;
    SkeletonExplodeEntry* entry;
    u32 i;
    s32 bone;
    f32 yaw;
    f32 pitch;
    f32 point[3];

    skeleton = modelbin_getSkeleton(actor_getModel(this->unk0));
    this->unk6C_0 = _dbskeleton_entrypoint_0(skeleton);
    actor_reallocAdditionalMem(this, 0, this->unk6C_0 * sizeof(SkeletonExplodeEntry));
    entry = actor_getAdditionalMem(this, 0);
    for (i = 0; i < this->unk6C_0; i++) {
        bone = _dbskeleton_entrypoint_4(skeleton, i);
        _dbskeleton_entrypoint_2(skeleton, bone, entry->unkC);
        ml_vec3f_clear(entry->unk0);
        ml_vec3f_sum(point, entry->unkC, this->position);
        yaw = func_800F1DF4(point, pos);
        entry->unk18[0] = 0.0f;
        entry->unk18[1] = this->rotation[1];
        entry->unk18[2] = 0.0f;
        pitch = rand_fBounded(-20.0f, 20.0f);
        func_800EEC30(entry->unk24, pitch + 130.0f, rand_fBounded(-65.0f, 65.0f) + yaw, 1000.0f);
        entry->unk3C = 1;
        entry++;
    }
    this->rotation[1] = 0.0f;
    this->rotation[0] = 0.0f;
    this->rotation[2] = 0.0f;
}

void chskeletonexplode_entrypoint_0(s32 arg0, s32 x, s32 y, s32 z, s32 arg4, s32 arg5)
{
    Unk80132ED0* marker;
    Actor* other;
    Actor* actor;
    SkeletonExplodeMem* mem;
    SkeletonExplodeEntry* entry;
    f32 pos[3];
    u32 i;

    marker = *(Unk80132ED0**)&arg0;
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    other = actorList_getFromMarker(marker);
    actor = spawn_child_actor(PROP_304_SKELETON_EXPLODE, &other);
    other = actorList_getFromMarker(marker);
    mem = actor_getAdditionalMem(actor, 1);
    func_808004DC_chskeletonexplode(actor, other, arg4, arg5);
    if (actor->unk0->unk10 == 0) {
        actor->unk0->unk10 = func_800AE020();
    }
    other->unk64_16 = FALSE;
    func_80800594_chskeletonexplode(actor);
    if (func_80104248(other)) {
        func_808005CC_chskeletonexplode(actor, other, pos);
    } else {
        func_80800894_chskeletonexplode(actor, other, pos);
    }
    mem->unk4[0] = 0;
    mem->unkF4 = 0;
    mem->unkF5 = 0;
    if (marker->unk18_16) {
        event_setPointer(actor->unk0);
        event_sendToActorByMarker(marker, EVENT_0F_SKELETON_EXPLODE_CREATED, 0);
    }
    entry = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++) {
        ml_vec3f_apply_scale(entry->unk24, rand_fBounded(((SkeletonExplodeData*)&actor->actorData)->unk10, ((SkeletonExplodeData*)&actor->actorData)->unk14) / 1000.0f);
        entry->unk30[0] = rand_fBounded(((SkeletonExplodeData*)&actor->actorData)->unk18, ((SkeletonExplodeData*)&actor->actorData)->unk0);
        entry->unk30[1] = rand_fBounded(((SkeletonExplodeData*)&actor->actorData)->unk18, ((SkeletonExplodeData*)&actor->actorData)->unk0);
        entry->unk30[2] = rand_fBounded(((SkeletonExplodeData*)&actor->actorData)->unk18, ((SkeletonExplodeData*)&actor->actorData)->unk0);
        entry++;
    }
}

void chskeletonexplode_entrypoint_1(Actor* this, f32 min, f32 max)
{
    SkeletonExplodeData* data = (SkeletonExplodeData*)&this->actorData;

    data->unk10 = min;
    data->unk14 = max;
}

void chskeletonexplode_entrypoint_2(Actor* this, f32 min, f32 max)
{
    SkeletonExplodeData* data = (SkeletonExplodeData*)&this->actorData;

    data->unk18 = min;
    data->unk0 = max;
}

void chskeletonexplode_entrypoint_3(Actor* this, s32 index, s32 value)
{
    SkeletonExplodeMem* mem;

    mem = actor_getAdditionalMem(this, 1);
    mem->unk4[index] = value;
    if (mem->unk4[0] < index) {
        mem->unk4[0] = index;
    }
}

void chskeletonexplode_entrypoint_4(Actor* this, s32 arg1)
{
    SkeletonExplodeMem* mem;

    mem = actor_getAdditionalMem(this, 1);
    mem->unkF4 = arg1;
}

void chskeletonexplode_entrypoint_5(Actor* this, s32 arg1)
{
    SkeletonExplodeMem* mem;

    mem = actor_getAdditionalMem(this, 1);
    mem->unkF5 = arg1;
}

void chskeletonexplode_entrypoint_6(Actor* this, f32 pos[3], s32 arg2, s32 arg3)
{
    s32 vec[3];

    ml_vec3f_to_vec3i(vec, pos);
    _chbaddiesetup_entrypoint_6(_chskeletonexplode_entrypoint_0, (s32) this->unk0,vec[0], vec[1], vec[2], arg2, arg3);
}

void chskeletonexplode_entrypoint_7(Actor* this, f32 pos[3])
{
    s32 vec[3];
    s32 model[1];
    s32 unk16[1];

    model[0] = this->unk0->unk14;
    unk16[0] = this->unk0->unk16;
    ml_vec3f_to_vec3i(vec, pos);
    _chbaddiesetup_entrypoint_6(_chskeletonexplode_entrypoint_0, (s32) this->unk0,vec[0], vec[1], vec[2], model[0], unk16[0]);
}

void chskeletonexplode_entrypoint_8(Actor* this, s16 pos[3])
{
    s32 vec[3];
    s32 model[1];
    s32 unk16[1];

    model[0] = this->unk0->unk14;
    unk16[0] = this->unk0->unk16;
    vec[0] = pos[0];
    vec[1] = pos[1];
    vec[2] = pos[2];
    _chbaddiesetup_entrypoint_6(_chskeletonexplode_entrypoint_0, (s32) this->unk0,vec[0], vec[1], vec[2], model[0], unk16[0]);
}

void func_80800E88_chskeletonexplode(Actor* this)
{
    SkeletonExplodeMem* mem;
    DbSkeleton *skeleton;
    SkeletonExplodeEntry* entry;
    MtxF mtx;
    AnimMtxList* mtxList;
    u32 i;
    s32 bone;

    mem = actor_getAdditionalMem(this, 1);
    skeleton = modelbin_getSkeleton(actor_getModel(this->unk0));
    entry = actor_getAdditionalMem(this, 0);
    actor_predrawMethod(this);
    func_800ADD80(this->unk0->unk10, skeleton);
    mtxList = func_800AE080(this->unk0->unk10);
    for (i = 0; i < this->unk6C_0; i++) {
        bone = _dbskeleton_entrypoint_4(skeleton, i);
        mlMtxIdent();
        mlMtxTranslate(entry->unkC[0], entry->unkC[1], entry->unkC[2]);
        mlMtxTranslate(entry->unk0[0], entry->unk0[1], entry->unk0[2]);
        mlMtxRotatePYR(entry->unk18[0], entry->unk18[1], entry->unk18[2]);
        mlMtxTranslate(-entry->unkC[0], -entry->unkC[1], -entry->unkC[2]);
        mlMtxGet(&mtx);
        func_800ADEC4(mtxList, skeleton, bone, &mtx);
        entry++;
    }
    func_800DF72C(mtxList);
    func_800DF758(mem->unk4);
    if (mem->unkF5) {
        func_800DF6BC(mem->unkF5, this->alpha);
    }
}

s32 func_8080100C_chskeletonexplode(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_80800E88_chskeletonexplode(this);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chskeletonexplode_entrypoint_9(void)
{
    return &D_80801138_chskeletonexplode;
}
