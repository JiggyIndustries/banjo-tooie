#include "gc/dialogcamera.h"

f32 D_808007C0_gcdialogcamera[21][4] = {{1.3e+02f, 7e+01f, 1e+02f, 75.0f}, {1.3e+02f, 7e+01f, 1e+02f, 75.0f}, {9e+01f, 6e+01f,
    1.8e+02f, 2e+01f}, {1.9e+02f, 1.5e+02f, 1.8e+02f, 8e+01f}, {1.2e+02f, 6e+01f,
    6e+01f, 4e+01f}, {9e+01f, 6e+01f, 7e+01f, 4e+01f}, {165.0f, 8e+01f, 1e+02f, 5e+01f},
    {1e+02f, 7e+01f, 1e+02f, 45.0f}, {1.5e+02f, 1.5e+02f, 1.5e+02f, 0.0f}, {165.0f,
    165.0f, 165.0f, 25.0f}, {9e+01f, 9e+01f, 9e+01f, 0.0f}, {1.2e+02f, 1.2e+02f,
    1.6e+02f, 5e+01f}, {1.5e+02f, 1.5e+02f, 1.5e+02f, 0.0f}, {1.8e+02f, 2.2e+02f,
    2.4e+02f, 0.0f}, {1.8e+02f, 1.5e+02f, 1.5e+02f, 0.0f}, {45.0f, 4e+01f, 4e+01f,
    1e+01f}, {115.0f, 1e+02f, 1.2e+02f, 5e+01f}, {1.2e+02f, 1e+02f, 7e+01f, 6e+01f},
    {9e+01f, 9e+01f, 9e+01f, 2e+01f}, {725.0f, 3e+02f, 3e+02f, 3.5e+02f}, {6.5e+02f,
    6e+02f, 8e+02f, 1.5e+02f}};

void func_80800000_gcdialogcamera(s32 arg0, s32* arg1, s32* arg2)
{
    s32 id;
    s32 base;

    if (arg0 < 50) {
        id = arg0;
        base = 0;
    } else if (arg0 >= 100) {
        id = arg0 - 100;
        base = 1;
    } else {
        id = arg0 - 50;
        base = 50;
    }
    *arg2 = base;
    *arg1 = id;
}

s32 func_8080003C_gcdialogcamera(Unk80132ED0* arg0, s32 arg1)
{
    s32 ret;

    if (arg1 == -1) {
        ret = FALSE;
    } else {
        ret = arg1 == arg0->unk12_1;
    }
    return ret;
}

s32 gcdialogcamera_entrypoint_0(s32 arg0, s32 arg1)
{
    return 1 - _ncpoddialog_entrypoint_11(arg0, arg1, 0);
}

s32 gcdialogcamera_entrypoint_1(s32 arg0, s32 arg1, PodDialog *arg2)
{
    s32 id;
    s32 base;

    func_80800000_gcdialogcamera(arg1, &id, &base);
    if (arg0 == EVENT_58_DIALOG_CAMERA_ARRIVED) {
        if (_ncpoddialog_entrypoint_11(id, base, 0)) {
            _capod_entrypoint_3(0);
            return 4;
        }
        return 3;
    }
    return 0;
}

void gcdialogcamera_entrypoint_2(DialogExec* arg0)
{
    switch (_capod_entrypoint_4()) {
        case -1:
        case 1:
            break;
        case 6:
            _capod_entrypoint_7(0, 100);
            break;
        default:
            _capod_entrypoint_0(EVENT_57_DIALOG_CAMERA_REQUEST, 0x10000, arg0->caller);
            break;
    }
}

void func_8080015C_gcdialogcamera(Unk80132ED0* arg0)
{
    Actor* actor;
    f32 size;
    f32 sp18[4];

    actor = actorList_getFromMarker(arg0);
    size = actor->unk68_16 * actor->scale;
    sp18[0] = size;
    sp18[1] = size;
    sp18[2] = size;
    sp18[3] = size * 0.5f;
    _capod_entrypoint_9(0, sp18);
}

void gcdialogcamera_entrypoint_3(f32* arg0, f32 arg1)
{
    f32 sp18[4];

    sp18[0] = arg0[0] * arg1;
    sp18[1] = arg0[1] * arg1;
    sp18[2] = arg0[2] * arg1;
    sp18[3] = arg0[3] * arg1;
    _capod_entrypoint_9(0, sp18);
}

void gcdialogcamera_entrypoint_4(f32* arg0)
{
    _capod_entrypoint_10(0, arg0);
}

void gcdialogcamera_entrypoint_5(f32* arg0)
{
    _capod_entrypoint_11(0, arg0);
}

// func_8080026C_gcdialogcamera
void __gcdialogcamera_getFraming(Unk80132ED0* arg0)
{
    if (event_sendToActorByMarker(arg0, EVENT_52_DIALOG_CAMERA_FRAMING, 0) <= 0) {
        func_8080015C_gcdialogcamera(arg0);
    }
}

void func_808002A4_gcdialogcamera(Unk80132ED0* arg0)
{
    Actor* actor;

    actor = actorList_getFromMarker(arg0);
    _capod_entrypoint_10(0, actor->position);
    _capod_entrypoint_11(0, actor->rotation);
}

void gcdialogcamera_entrypoint_6(Unk80132ED0* arg0)
{
    func_808002A4_gcdialogcamera(arg0);
    __gcdialogcamera_getFraming(arg0);
}

void func_8080030C_gcdialogcamera(void)
{
    f32 position[3];
    Vec3f rotation;
    s32 index;

    index = character_getActiveIndex();
    character_getCoords(index, position);
    character_getIdealRotation(index, &rotation);
    _capod_entrypoint_10(1, position);
    _capod_entrypoint_11(1, rotation.f);
}

void gcdialogcamera_entrypoint_7(s32 arg0, f32* arg1)
{
    s32 id;
    s32 i;
    f32 scale;

    scale = 1.0f;
    switch (character_getTransformBit(arg0)) {
        case 0x1:
            if (func_800F7058(arg0)) {
                id = 0x10;
                break;
            }
        case 0x200:
            switch (func_800F5D18(arg0)) {
                case 0:
                    if (func_800F6720(arg0)) {
                        id = 0xC;
                    } else {
                        id = 1;
                    }
                    break;
                case 1:
                    id = 7;
                    break;
                case 2:
                    id = 8;
                    break;
            }
            break;
        case 0x80:
            id = 2;
            break;
        case 0x8000:
            id = 3;
            break;
        case 0x4000:
            id = 4;
            break;
        case 0x400:
            if (func_800F67EC(arg0)) {
                id = 0x11;
            } else {
                id = 5;
            }
            break;
        case 0x1000:
            id = 6;
            break;
        case 0x40:
            id = 9;
            break;
        case 0x20:
            id = 0xA;
            break;
        case 0x100:
            id = 0xB;
            break;
        case 0x20000:
            id = 0xD;
            break;
        case 0x800:
            id = 0xE;
            break;
        case 0x10000:
            id = 0xF;
            break;
        case 0x2:
            id = 0x12;
            scale = func_800F5C44(arg0);
            break;
        case 0x2000:
            id = 0x13;
            break;
        case 0x40000:
            id = 0x14;
            break;
        default:
            id = 0;
            break;
    }
    for (i = 0; i < 4; i++) {
        arg1[i] = D_808007C0_gcdialogcamera[id][i] * scale;
    }
}

void func_808005C0_gcdialogcamera(void)
{
    f32 sp20[4];
    s32 index;

    index = character_getActiveIndex();
    gcdialogcamera_entrypoint_7(index, sp20);
    _capod_entrypoint_9(1, sp20);
}

void gcdialogcamera_entrypoint_8(void)
{
    func_8080030C_gcdialogcamera();
    func_808005C0_gcdialogcamera();
}

s32 func_80800620_gcdialogcamera(s32 arg0)
{
    if (_capod_entrypoint_2(NULL, 6, arg0)) {
        _capod_entrypoint_8(1);
        return TRUE;
    }
    return FALSE;
}

void gcdialogcamera_entrypoint_9(Unk80132ED0* arg0, s32 arg1, s32 arg2)
{
    gcdialogcamera_entrypoint_6(arg0);
    gcdialogcamera_entrypoint_8();
    if (arg1 == 7) {
        _capod_entrypoint_5(0x200);
    }
    _capod_entrypoint_7(arg1, arg2);
}

void gcdialogcamera_entrypoint_10(DialogExec* arg0, s32 arg1, s32 arg2)
{
    s32 id;
    s32 base;

    func_80800000_gcdialogcamera(arg1, &id, &base);
    if (arg0->unk167 == 0) {
        return;
    }
    if (func_8080003C_gcdialogcamera(arg0->caller, arg0->caller_id)) {
        switch (_capod_entrypoint_4()) {
            case -1:
                func_80800620_gcdialogcamera(arg2);
            case 6:
                gcdialogcamera_entrypoint_9(arg0->caller, id, base);
                return;
            default:
                switch (_capod_entrypoint_0(EVENT_57_DIALOG_CAMERA_REQUEST, (base << 16) | id, arg0->caller)) {
                    case 0:
                    case 1:
                        break;
                    case 2:
                        gcdialogcamera_entrypoint_9(arg0->caller, id, base);
                        return;
                }
                break;
        }
    } else if (_capod_entrypoint_4() == 6) {
        gcdialogcamera_entrypoint_9(arg0->caller, id, base);
    }
}
