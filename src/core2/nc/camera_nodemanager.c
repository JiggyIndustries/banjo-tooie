#include "core2/nc/camera_nodemanager.h"

f32 D_80137320[3];
f32 D_80137330[3];

void func_8010F9C0(Unk8010FB34 *arg0, s32 arg1)
{
    if (arg1 == arg0->unk16) {
        return;
    }
    switch (arg0->unk16) {
        case 1:
            break;
        case 3:
            _ncfixposrot_entrypoint_1(arg0->unk8);
            arg0->unk8 = NULL;
            break;
        case 8:
            _ncpod_entrypoint_1(arg0->unk14);
            arg0->unk14 = 0;
            break;
        case 2:
            if (arg0->unk4 != NULL) {
                func_80110B68(arg0->unk4, 0);
            }
            break;
    }
    arg0->unk16 = arg1;
    switch (arg1) {
        case 1:
            break;
        case 3:
            arg0->unk8 = _ncfixposrot_entrypoint_0();
            break;
        case 2:
            if (arg0->unk4 != NULL) {
                func_80110B68(arg0->unk4, 1);
            } else {
                arg0->unk4 = func_80110424(arg0, arg0->unk1C);
            }
            break;
        case 8:
            arg0->unk14 = _ncpod_entrypoint_0(arg0->unk1C);
            break;
    }
}

s32 func_8010FAE4(Unk8010FB34 *arg0)
{
    return arg0->unk16;
}

void func_8010FAEC(GraphicsBuffers *arg0, Unk8010FB34 *cam)
{

    if (cam->unkC != NULL) {
        if (func_800A9420(cam->unk1C)) {
            func_80114FA4(arg0, cam->unkC);
        }
    }
}

Unk8010FB34 *func_8010FB34(View *arg0, s32 arg1)
{
    Unk8010FB34* cam;

    cam = heap_alloc(sizeof(Unk8010FB34));
    cam->unk0 = arg0;
    cam->unk18 = FALSE;
    cam->unk19 = FALSE;
    cam->unk20 = 0;
    cam->unk10 = func_80114BD4();
    if (flag_getValue(FLAG2_6B5_MAP_HAS_WATER)) {
        cam->unkC = func_80115118(cam);
    } else {
        cam->unkC = NULL;
    }
    cam->unk1C = arg1;
    cam->unk4 = func_80110424(cam, arg1);
    cam->unk8 = NULL;
    cam->unk14 = 0;
    cam->unk16 = 0;
    func_8010F9C0(cam, 1);
    return cam;
}

void func_8010FBD4(Unk8010FB34 *cam)
{

    func_8010F9C0(cam, 1);
    if (cam->unk4 != NULL) {
        func_801104F4(cam->unk4);
    }
    if (cam->unkC != NULL) {
        func_801150F8(cam->unkC);
    }
    func_80114C7C(cam->unk10);
    heap_free(cam);
}

void func_8010FC38(Unk8010FB34 *cam)
{
    f32 sp3C[3];
    f32 sp30[3];
    s32 mode;

    mode = cam->unk16;
    if (!cam->unk18 && !cam->unk19) {
        mode = 0;
    }
    switch (mode) {
        case 2:
            func_80110588(cam->unk4);
            break;
        case 3:
            _ncfixposrot_entrypoint_6(cam->unk8, cam);
            break;
        case 8:
            _ncpod_entrypoint_14(cam->unk14, cam);
            break;
    }
    view_getPositionAndRotation(cam->unk0, sp3C, sp30);
    func_800E1A58(sp3C, sp30);
    view_setPositionAndRotation(cam->unk0, sp3C, sp30);
    if (cam->unkC != NULL) {
        func_801151C4(cam->unkC);
    }
}

void func_8010FD08(Unk8010FB34 *arg0)
{
    arg0->unk19 = TRUE;
    func_8010FC38(arg0);
    arg0->unk19 = FALSE;
}

void func_8010FD38(Unk8010FB34 *arg0, f32 arg1)
{
    func_80114CB0(arg0->unk10, arg1);
}

void func_8010FD60(Unk8010FB34 *arg0, f32 arg1)
{
    func_80114CC0(arg0->unk10, arg1);
}

void func_8010FD88(Unk8010FB34 *arg0)
{
    func_8010FD08(arg0);
}

void func_8010FDA8(Unk8010FB34 *arg0, f32 arg1[3], f32 arg2[3])
{
    arg0->unk20 = 0x28;
    ml_vec3f_copy(arg0->unk24, arg1);
    ml_vec3f_copy(arg0->unk30, arg2);
}

void func_8010FDEC(Unk8010FB34 *arg0, f32 arg1)
{
    arg0->unk20 = 0x29;
    arg0->unk3C = arg1;
}

void func_8010FE00(Unk8010FB34 *arg0, s32 arg1, s32 arg2)
{
    arg0->unk18 = (arg2 == 2);
}

void func_8010FE14(Unk8010FB34 *arg0, f32* arg1, f32* arg2)
{
    view_setPositionAndRotation(arg0->unk0, arg1, arg2);
}

void func_8010FE34(Unk8010FB34 *cam, s32 arg1)
{
    s32 cmd;

    cmd = cam->unk20;
    if (cmd != 0) {
        cam->unk20 = 0;
        if (cam->unk16 == 2) {
            switch (cmd) {
                case 0x28:
                    func_8010FE14(cam, cam->unk24, cam->unk30);
                    func_801108A0(cam->unk4);
                    break;
                case 0x29:
                    func_80110970(cam->unk4, cam->unk3C);
                    break;
            }
            func_8010FD08(cam);
            return;
        }
    }
    if (!_ncstart_entrypoint_0(arg1, D_80137320, D_80137330)) {
        if (cam->unk16 == 2) {
            func_80110928(cam->unk4);
        }
        func_8010FD08(cam);
        return;
    }
    if (cam->unk16 == 2) {
        func_80110A24(cam->unk4, D_80137330, D_80137320);
    }
    view_setPosition_vec3f(cam->unk0, D_80137320);
    view_setRotation_vec3f(cam->unk0, D_80137330);
    view_update(cam->unk0);
    if (cam->unk16 == 2) {
        func_801108A0(cam->unk4);
        func_8010FD08(cam);
    }
}

View *func_8010FF80(Unk8010FB34 *arg0) {
    return arg0->unk0;
}

void func_8010FF88(Unk8010FB34 *arg0, f32* arg1, f32* arg2)
{
    func_80114C9C(arg0->unk10, arg1, arg2);
}

s32 func_8010FFA8(Unk8010FB34 *arg0)
{
    return arg0->unk16;
}

void func_8010FFB0(Unk8010FB34 *arg0, f32* arg1, f32* arg2)
{
    view_getPositionAndRotation(arg0->unk0, arg1, arg2);
}

s32 func_8010FFD0(Unk8010FB34 *arg0)
{
    return arg0->unk19;
}

s32 func_8010FFD8(Unk8010FB34 *arg0)
{
    return (arg0->unkC != NULL) ? func_801150F0(arg0->unkC) : 0;
}

DynCam *func_80110014(Unk8010FB34 *arg0)
{
    return arg0->unk4;
}

NcFixPosRot *func_8011001C(Unk8010FB34 *arg0)
{
    return arg0->unk8;
}

NcPod *func_80110024(Unk8010FB34 *arg0)
{
    if (arg0->unk14 != 0) {
        return _ncpod_entrypoint_2(arg0->unk14);
    }
    return NULL;
}

ClipState *func_80110060(Unk8010FB34 *arg0)
{
    return arg0->unk10;
}

Unk8010FB34 *func_80110068(Unk8010FB34 *arg0, View *arg1)
{
    Unk8010FB34* cam;

    cam = defrag(arg0);
    cam->unk0 = arg1;
    if (cam->unk4 != NULL) {
        cam->unk4 = func_80110FCC(cam->unk4, cam);
    }
    if (cam->unkC != NULL) {
        cam->unkC = func_80115324(cam->unkC, cam);
    }
    if (cam->unk10 != NULL) {
        cam->unk10 = func_80114CD4(cam->unk10);
    }
    return cam;
}

void func_801100E4(Unk8010FB34 *arg0, Unk8010FB34 *arg1)
{
    f32 sp2C[3];
    f32 sp20[3];

    if (arg0 != arg1) {
        func_800CA314(arg0->unk0, arg1->unk0);
        if (arg0->unk4 != NULL) {
            func_8010FFB0(arg1, sp2C, sp20);
            func_80110770(arg0->unk4, sp2C);
            func_80110790(arg0->unk4, sp20);
            func_80111018(arg0->unk4, arg1->unk4);
        }
    }
}

void func_80110164(Unk8010FB34 *arg0)
{
    f32 sp1C;
    f32 sp18;

    func_8011490C(arg0->unk10, arg0, arg0->unk1C);
    func_80114C9C(arg0->unk10, &sp1C, &sp18);
    view_setNearAndFar(arg0->unk0, sp1C, sp18);
}
