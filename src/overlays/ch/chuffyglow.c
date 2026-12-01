#include "ch/chuffyglow.h"

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 unkC[5][3];
    /* 0x48 */ f32 unk48[5][4];
} ChuffyGlowMem;

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ u8 pad0C[4];
    /* 0x10 */ f32 rot[3];
} ChuffyGlowData;

typedef struct {
    /* 0x00 */ f32 unk0[5][3];
} ChuffyGlowOffsets;

#define CHUFFYGLOW_DATA(a) ((ChuffyGlowData*)(a)->actorData)

void chchuffyglow_entrypoint_0(s32 param_0);
void func_80800180_chchuffyglow(Actor* arg0);
void func_80800000_chchuffyglow(Actor* arg0, GraphicsBuffers* arg1);
void func_80800484_chchuffyglow(Actor *arg0);
void func_8080048C_chchuffyglow(Actor* arg0);

ActorAnimation D_80800530_chchuffyglow[4] = {{0.0f, 0, 0}, {10000000.0f, ASSET_2CA_ANIM_CHUFFY_GLOW_IDLE, 0}, {10000000.0f, ASSET_2CA_ANIM_CHUFFY_GLOW_IDLE, 0}, {10000000.0f, ASSET_2CA_ANIM_CHUFFY_GLOW_IDLE, 0}};
Vec3f D_80800550_chchuffyglow = {{0.0f, 0.0f, 0.0f}};
Vec3f D_8080055C_chchuffyglow = {{0.0f, 0.0f, 0.0f}};
ChuffyGlowOffsets D_80800568_chchuffyglow = {{{0.0f, -0.052f, 7.84f}, {0.0f, -0.035f, 1.66f}, {0.0f, -0.519f, -4.74f}, {0.0f,
    -0.26f, -10.82f}, {0.0f, -0.474f, -17.03f}}};
Vec3f D_808005A4_chchuffyglow = {{0.0f, 2.91f, 4.3f}};
ActorData D_808005B0_chchuffyglow = {MARKER_2D3_CHUFFY_GLOW, PROP_30E_CHUFFY_GLOW, ASSET_739_MODEL_CHUFFY_GLOW, 1, D_80800530_chchuffyglow, func_80800180_chchuffyglow, func_80105834,
    func_80800000_chchuffyglow, 0, 0, 0.0f, 0, 0, {{0, 5132}}, func_80800484_chchuffyglow,
    NULL, 0x98, 0, func_8080048C_chchuffyglow, actor_new, {{-32768, 2}}, NULL,
    NULL};

void func_80800000_chchuffyglow(Actor* arg0, GraphicsBuffers* arg1)
{
    Vec3f position;
    Vec3f rotation;
    f32 quat[4];
    AnimCtrl* anctrl;
    ChuffyGlowMem* mem;
    BoneTransformList *model;
    s32 i;

    position = D_80800550_chchuffyglow;
    rotation = D_8080055C_chchuffyglow;
    anctrl = func_80104248(arg0);
    mem = actor_getAdditionalMem(arg0, 0);
    func_80102780(arg0, rotation.f);
    func_8008B304(anctrl);
    model = func_8008B4D4(anctrl);
    boneTransformList_setBoneTranslation(model, 3, mem->pos);
    for (i = 0; i < 5; i++) {
        boneTransformList_setBoneTranslation(model, i + 0x2A, mem->unkC[i]);
        func_800D93A0(quat, mem->unk48[i]);
        boneTransformList_setBoneRotation(model, i + 0x2A, quat);
    }
    modelRender_setDepthMode(2);
    modelRender_setAlpha(_subaddiefade_entrypoint_0(arg0));
    modelRender_setBoneTransformList(model);
    func_800DE448(position.f, rotation.f, arg0->scale, NULL, func_8010347C(arg0->unk0));
}

void func_80800180_chchuffyglow(Actor* arg0)
{
    ChuffyGlowOffsets offsets;
    Vec3f base;
    f32 sp6C[3];
    s32 i;
    ChuffyGlowMem* mem;

    offsets = D_80800568_chchuffyglow;
    base = D_808005A4_chchuffyglow;
    mem = actor_getAdditionalMem(arg0, 0);
    _chchuffy_entrypoint_1(arg0->unk3C, CHUFFYGLOW_DATA(arg0)->pos, CHUFFYGLOW_DATA(arg0)->rot);
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk58 <= 0.0f) {
                if (_subaddiefade_entrypoint_0(arg0) < 0xFD) {
                    _subaddiefade_entrypoint_1(arg0, _subaddiefade_entrypoint_0(arg0) + 3);
                } else {
                    arg0->unk70_10 = 2;
                }
            } else {
                arg0->unk58 -= time_getDelta();
            }
            break;

        case 2:
            if (!arg0->unk64_20) {
                arg0->unk70_10 = 3;
            }
            break;

        case 3:
            if (_subaddiefade_entrypoint_0(arg0) >= 7) {
                _subaddiefade_entrypoint_1(arg0, _subaddiefade_entrypoint_0(arg0) - 7);
            } else {
                actor_mark_delete(arg0);
            }
            break;
    }
    arg0->unk64_20 = _chchuffy_entrypoint_1(arg0->unk3C, CHUFFYGLOW_DATA(arg0)->pos, CHUFFYGLOW_DATA(arg0)->rot);
    ml_vec3f_copy(mem->pos, CHUFFYGLOW_DATA(arg0)->pos);
    ml_vec3f_apply_scale(mem->pos, 0.006666667f);
    ml_vec3f_subtract(mem->pos, base.f);
    viewport_getPosition_vec3f(sp6C);
    for (i = 0; i < 5; i++) {
        func_800EF4E4(mem->unkC[i], CHUFFYGLOW_DATA(arg0)->rot[0], CHUFFYGLOW_DATA(arg0)->rot[1], 0.0f, (i - 1.75f) * 750.0f, 0.0f);
        func_800F18FC(CHUFFYGLOW_DATA(arg0)->pos, sp6C, mem->unk48[i]);
        mem->unk48[i][1] += 90.0f;
        mem->unk48[i][2] = 180.0f - mem->unk48[i][0];
        mem->unk48[i][0] = 0.0f;
        ml_vec3f_apply_scale(mem->unkC[i], 0.006666667f);
        ml_vec3f_subtract(mem->unkC[i], offsets.unk0[i]);
    }
}

void func_80800484_chchuffyglow(Actor *arg0) 
{
}

void func_8080048C_chchuffyglow(Actor* arg0)
{
    _subaddiefade_entrypoint_1(arg0, 0);
    arg0->unk58 = 5.0f;
    arg0->unk64_20 = TRUE;
}

// Spawns the glow actor and links it to the caller.
void chchuffyglow_entrypoint_0(s32 param_0)
{
    Actor *caller;
    s32 pad[2];
    caller = actorList_getFromMarker(*(Unk80132ED0 **) &param_0);
    spawn_child_actor(PROP_30E_CHUFFY_GLOW, &caller)->unk3C = caller->unk0;
}

ActorData* chchuffyglow_entrypoint_1(void)
{
    return &D_808005B0_chchuffyglow;
}
