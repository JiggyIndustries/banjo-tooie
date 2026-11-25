#include "core2/1EE92B0.h"

typedef struct {
    /* 0x00 */ f32* unk0;
    /* 0x04 */ PlayerState* unk4;
    /* 0x08 */ NcFixPosRot* unk8;
    /* 0x0C */ void* unkC;
    /* 0x10 */ void* unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C;
} Unk8010FB34;

extern f32 D_80137320[3];
extern f32 D_80137330[3];

void func_8010F9C0(s32 arg0, s32 arg1)
{
    if (arg1 == ((Unk8010FB34*)arg0)->unk16) {
        return;
    }
    switch (((Unk8010FB34*)arg0)->unk16) {
        case 1:
            break;
        case 3:
            _ncfixposrot_entrypoint_1(((Unk8010FB34*)arg0)->unk8);
            ((Unk8010FB34*)arg0)->unk8 = NULL;
            break;
        case 8:
            _ncpod_entrypoint_1(((Unk8010FB34*)arg0)->unk14);
            ((Unk8010FB34*)arg0)->unk14 = 0;
            break;
        case 2:
            if (((Unk8010FB34*)arg0)->unk4 != NULL) {
                func_80110B68(((Unk8010FB34*)arg0)->unk4, 0);
            }
            break;
    }
    ((Unk8010FB34*)arg0)->unk16 = arg1;
    switch (arg1) {
        case 1:
            break;
        case 3:
            ((Unk8010FB34*)arg0)->unk8 = _ncfixposrot_entrypoint_0();
            break;
        case 2:
            if (((Unk8010FB34*)arg0)->unk4 != NULL) {
                func_80110B68(((Unk8010FB34*)arg0)->unk4, 1);
            } else {
                ((Unk8010FB34*)arg0)->unk4 = func_80110424(arg0, ((Unk8010FB34*)arg0)->unk1C);
            }
            break;
        case 8:
            ((Unk8010FB34*)arg0)->unk14 = _ncpod_entrypoint_0(((Unk8010FB34*)arg0)->unk1C);
            break;
    }
}

s32 func_8010FAE4(s32 arg0)
{
    return ((Unk8010FB34*)arg0)->unk16;
}

void func_8010FAEC(GraphicsBuffers *arg0, s32 arg1)
{
    Unk8010FB34* cam = (Unk8010FB34*)arg1;

    if (cam->unkC != NULL) {
        if (func_800A9420(cam->unk1C)) {
            func_80114FA4(arg0, cam->unkC);
        }
    }
}

s32 func_8010FB34(f32* arg0, s32 arg1)
{
    Unk8010FB34* cam;

    cam = heap_alloc(sizeof(Unk8010FB34));
    cam->unk0 = arg0;
    cam->unk18 = FALSE;
    cam->unk19 = FALSE;
    cam->unk20 = 0;
    cam->unk10 = func_80114BD4();
    if (flag_getValue(FLAG2_6B5_UNK)) {
        cam->unkC = func_80115118((s32)cam);
    } else {
        cam->unkC = NULL;
    }
    cam->unk1C = arg1;
    cam->unk4 = func_80110424((s32)cam, arg1);
    cam->unk8 = NULL;
    cam->unk14 = 0;
    cam->unk16 = 0;
    func_8010F9C0((s32)cam, 1);
    return (s32)cam;
}

void func_8010FBD4(s32 arg0)
{
    Unk8010FB34* cam = (Unk8010FB34*)arg0;

    func_8010F9C0(arg0, 1);
    if (cam->unk4 != NULL) {
        func_801104F4(cam->unk4);
    }
    if (cam->unkC != NULL) {
        func_801150F8(cam->unkC);
    }
    func_80114C7C(cam->unk10);
    heap_free(cam);
}

void func_8010FC38(s32 arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    Unk8010FB34* cam = (Unk8010FB34*)arg0;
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
            _ncfixposrot_entrypoint_6(cam->unk8, arg0);
            break;
        case 8:
            _ncpod_entrypoint_14(cam->unk14, arg0);
            break;
    }
    func_800CA8B4(cam->unk0, sp3C, sp30);
    func_800E1A58(sp3C, sp30);
    func_800CA628(cam->unk0, sp3C, sp30);
    if (cam->unkC != NULL) {
        func_801151C4(cam->unkC);
    }
}

void func_8010FD08(s32 arg0)
{
    ((Unk8010FB34*)arg0)->unk19 = TRUE;
    func_8010FC38(arg0);
    ((Unk8010FB34*)arg0)->unk19 = FALSE;
}

void func_8010FD38(s32 arg0, f32 arg1)
{
    func_80114CB0(((Unk8010FB34*)arg0)->unk10, arg1);
}

void func_8010FD60(s32 arg0, f32 arg1)
{
    func_80114CC0(((Unk8010FB34*)arg0)->unk10, arg1);
}

void func_8010FD88(s32 arg0)
{
    func_8010FD08(arg0);
}

void func_8010FDA8(s32 arg0, f32 arg1[3], f32 arg2[3])
{
    ((Unk8010FB34*)arg0)->unk20 = 0x28;
    ml_vec3f_copy(((Unk8010FB34*)arg0)->unk24, arg1);
    ml_vec3f_copy(((Unk8010FB34*)arg0)->unk30, arg2);
}

void func_8010FDEC(s32 arg0, f32 arg1)
{
    ((Unk8010FB34*)arg0)->unk20 = 0x29;
    ((Unk8010FB34*)arg0)->unk3C = arg1;
}

void func_8010FE00(s32 arg0, s32 arg1, s32 arg2)
{
    ((Unk8010FB34*)arg0)->unk18 = (arg2 == 2);
}

void func_8010FE14(s32 arg0, f32* arg1, f32* arg2)
{
    func_800CA628(((Unk8010FB34*)arg0)->unk0, arg1, arg2);
}

void func_8010FE34(s32 arg0, s32 arg1)
{
    Unk8010FB34* cam = (Unk8010FB34*)arg0;
    s32 cmd;

    cmd = cam->unk20;
    if (cmd != 0) {
        cam->unk20 = 0;
        if (cam->unk16 == 2) {
            switch (cmd) {
                case 0x28:
                    func_8010FE14(arg0, cam->unk24, cam->unk30);
                    func_801108A0(cam->unk4);
                    break;
                case 0x29:
                    func_80110970(cam->unk4, cam->unk3C);
                    break;
            }
            func_8010FD08(arg0);
            return;
        }
    }
    if (!_ncstart_entrypoint_0(arg1, D_80137320, D_80137330)) {
        if (cam->unk16 == 2) {
            func_80110928(cam->unk4);
        }
        func_8010FD08(arg0);
        return;
    }
    if (cam->unk16 == 2) {
        func_80110A24(cam->unk4, D_80137330, D_80137320);
    }
    func_800CA5B8(cam->unk0, D_80137320);
    func_800CA668(cam->unk0, D_80137330);
    func_800CAF34(cam->unk0);
    if (cam->unk16 == 2) {
        func_801108A0(cam->unk4);
        func_8010FD08(arg0);
    }
}

s32 func_8010FF80(s32* arg0) {
    return *arg0;
}

void func_8010FF88(s32 arg0, f32* arg1, f32* arg2)
{
    func_80114C9C(((Unk8010FB34*)arg0)->unk10, arg1, arg2);
}

s32 func_8010FFA8(s32 arg0)
{
    return ((Unk8010FB34*)arg0)->unk16;
}

void func_8010FFB0(s32 arg0, f32* arg1, f32* arg2)
{
    func_800CA8B4(((Unk8010FB34*)arg0)->unk0, arg1, arg2);
}

s32 func_8010FFD0(s32 arg0)
{
    return ((Unk8010FB34*)arg0)->unk19;
}

s32 func_8010FFD8(s32 arg0)
{
    return (((Unk8010FB34*)arg0)->unkC != NULL) ? func_801150F0(((Unk8010FB34*)arg0)->unkC) : 0;
}

PlayerState* func_80110014(s32 arg0)
{
    return ((Unk8010FB34*)arg0)->unk4;
}

void* func_8011001C(s32 arg0)
{
    return ((Unk8010FB34*)arg0)->unk8;
}

void* func_80110024(s32 arg0)
{
    if (((Unk8010FB34*)arg0)->unk14 != 0) {
        return _ncpod_entrypoint_2(((Unk8010FB34*)arg0)->unk14);
    }
    return NULL;
}

void* func_80110060(u8 *arg0)
{
    return ((Unk8010FB34*)arg0)->unk10;
}

s32 func_80110068(s32 arg0, f32* arg1)
{
    Unk8010FB34* cam;

    cam = defrag((void*)arg0);
    cam->unk0 = arg1;
    if (cam->unk4 != NULL) {
        cam->unk4 = func_80110FCC(cam->unk4, (s32)cam);
    }
    if (cam->unkC != NULL) {
        cam->unkC = func_80115324(cam->unkC, (s32)cam);
    }
    if (cam->unk10 != NULL) {
        cam->unk10 = func_80114CD4(cam->unk10);
    }
    return (s32)cam;
}

void func_801100E4(s32 arg0, s32 arg1)
{
    f32 sp2C[3];
    f32 sp20[3];

    if (arg0 != arg1) {
        func_800CA314(((Unk8010FB34*)arg0)->unk0, ((Unk8010FB34*)arg1)->unk0);
        if (((Unk8010FB34*)arg0)->unk4 != NULL) {
            func_8010FFB0(arg1, sp2C, sp20);
            func_80110770(((Unk8010FB34*)arg0)->unk4, sp2C);
            func_80110790(((Unk8010FB34*)arg0)->unk4, sp20);
            func_80111018(((Unk8010FB34*)arg0)->unk4, ((Unk8010FB34*)arg1)->unk4);
        }
    }
}

void func_80110164(s32 arg0)
{
    f32 sp1C;
    f32 sp18;

    func_8011490C(((Unk8010FB34*)arg0)->unk10, arg0, ((Unk8010FB34*)arg0)->unk1C);
    func_80114C9C(((Unk8010FB34*)arg0)->unk10, &sp1C, &sp18);
    func_800CA6C0(((Unk8010FB34*)arg0)->unk0, sp1C, sp18);
}
