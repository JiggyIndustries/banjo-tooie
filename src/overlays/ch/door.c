#include "ch/door.h"

void func_80800028_chdoor(Actor* arg0);
void func_8080032C_chdoor(Actor* arg0, f32 t);
void func_8080050C_chdoor(Actor* arg0);
void func_8080069C_chdoor(Actor* arg0, s32 arg1);
void func_80800754_chdoor(Actor* arg0);
void func_808008A0_chdoor(Actor* arg0);
void func_80800B14_chdoor(Actor* arg0, s32 state);
void func_80800FC0_chdoor(Actor* arg0, s32 index);
void func_80801330_chdoor(Actor* arg0, s32 arg1);
s32 func_808013C0_chdoor(Actor* arg0, s32 arg1);

s16 D_808015B0_chdoor[8] = {33, 29, 30, 2, 0, 0, 0, 0};

// chdoor_entrypoint_0
void chdoor_update(Actor* arg0)
{
    func_80800028_chdoor(arg0);
    func_8080050C_chdoor(arg0);
}

void func_80800028_chdoor(Actor* arg0)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 1: {
            s32 cut;

            if (d->flags & 4) {
                if (flag_getValue(d->flagId)) {
                    func_80800754_chdoor(arg0);
                }
            } else {
                cut = d->unk1E[0].unk2;
                if (cut && _glcutDll_entrypoint_19(cut)) {
                    func_80800754_chdoor(arg0);
                }
            }
            break;
        }
        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                func_80800B14_chdoor(arg0, 3);
            }
            break;
        case 3: {
            f32 prev;
            s32 done;

            prev = arg0->unk58;
            done = timer_reachedZero(&arg0->unk58);
            func_8080032C_chdoor(arg0, func_800F12D4(arg0->unk58, 0.0f, d->unkA * 0.00390625f, 1.0f, 0.0f));
            if (prev >= 0.2f && arg0->unk58 < 0.2f) {
                func_8080069C_chdoor(arg0, 1);
            }
            if (done) {
                func_80800B14_chdoor(arg0, 4);
                event_sendToActor(arg0, EVENT_9D_DOOR_OPENED, 0);
            }
            break;
        }
        case 4: {
            s32 cut;

            if (d->flags & 2) {
                if (d->flags & 4) {
                    if (!flag_getValue(d->flagId)) {
                        func_808008A0_chdoor(arg0);
                    }
                } else {
                    cut = d->unk1E[1].unk2;
                    if (cut && _glcutDll_entrypoint_19(cut)) {
                        func_808008A0_chdoor(arg0);
                    }
                }
                if (d->flags & 0x400) {
                    func_808008A0_chdoor(arg0);
                }
            }
            break;
        }
        case 5:
            if (timer_reachedZero(&arg0->unk58)) {
                func_80800B14_chdoor(arg0, 6);
            }
            break;
        case 6: {
            s32 pad;
            f32 prev;
            s32 done;

            prev = arg0->unk58;
            done = timer_reachedZero(&arg0->unk58);
            func_8080032C_chdoor(arg0, func_800F12D4(arg0->unk58, 0.0f, d->unkA * 0.00390625f, 0.0f, 1.0f));
            if (prev >= 0.2f && arg0->unk58 < 0.2f) {
                func_8080069C_chdoor(arg0, 0);
            }
            if (done) {
                func_80800B14_chdoor(arg0, 1);
                event_sendToActor(arg0, EVENT_9E_DOOR_CLOSED, 0);
            }
            break;
        }
    }
}

void func_8080032C_chdoor(Actor* arg0, f32 t)
{
    DoorMakeData* d;
    f32 from1[3];
    f32 to1[3];
    f32 from2[3];
    f32 to2[3];
    s32 pad;
    f32 sp44[3];
    f32 sp38[3];

    d = actor_getAdditionalMem(arg0, 0);
    switch (d->type) {
        case 1:
            arg0->rotation[1] = d->unk10[1] + mlDiffDegF(d->unk10[0], d->unk10[1]) * t;
            break;
        case 2:
            ml_vec3s_to_vec3f(from1, d->unk10);
            ml_vec3s_to_vec3f(to1, d->unk16);
            ml_vec3f_interpolate(arg0->position, from1, to1, t);
            break;
        case 3:
            arg0->rotation[0] = d->unk10[1] + mlDiffDegF(d->unk10[0], d->unk10[1]) * t;
            break;
        case 4:
            ml_vec3s_to_vec3f(from2, d->unk10);
            ml_vec3s_to_vec3f(to2, d->unk16);
            ml_vec3f_interpolate(arg0->position, from2, to2, t);
            arg0->rotation[2] = d->unk1C * 0.00390625f * t;
            break;
        case 5:
            _subaddiefade_entrypoint_1(arg0, (1.0f - t) * 255.0f);
            break;
    }
    func_80103014(arg0);
    if (d->flags & 0x10000) {
        func_80104004(arg0, sp44, sp38);
        _sudeflect_entrypoint_3(arg0->position, arg0->rotation, sp44, sp38, 2);
    }
}

void func_8080050C_chdoor(Actor* arg0)
{
    s32 moving;
    DoorMakeData* d;

    moving = FALSE;
    d = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk70_10 == 3 || arg0->unk70_10 == 6) {
        moving = TRUE;
    }
    if (d->unk2E[0] != 0) {
        if (moving || (!moving && arg0->unk5F)) {
            func_800C4B7C(d->unk2E[0]);
            func_800C4B70(d->unk2E[1]);
            func_800C4B64(d->unk2E[2] * 0.00390625f);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, moving, D_808015B0_chdoor);
        }
    }
}

void func_808005E4_chdoor(Actor* arg0, s32 arg1)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    if (d->unk34[2] != 0) {
        if ((arg1 && d->unk34[0] != 0) || (!arg1 && d->unk34[1] != 0)) {
            func_800C4B7C(d->unk34[2]);
            func_800C4B70(d->unk34[3]);
            func_800C4B64(d->unk34[4] * 0.00390625f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808015B0_chdoor);
        }
    }
}

void func_8080069C_chdoor(Actor* arg0, s32 arg1)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    if (d->unk3E[2] != 0) {
        if ((arg1 && d->unk3E[0] != 0) || (!arg1 && d->unk3E[1] != 0)) {
            func_800C4B7C(d->unk3E[2]);
            func_800C4B70(d->unk3E[3]);
            func_800C4B64(d->unk3E[4] * 0.00390625f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808015B0_chdoor);
        }
    }
}

// __chdoor_updateOpening?
void func_80800754_chdoor(Actor* arg0)
{
    DoorMakeData* d;
    s32 state;

    d = actor_getAdditionalMem(arg0, 0);
    if (d->unkC != 0) {
        state = 2;
    } else {
        state = 3;
    }
    if (flag_getValue(FLAG3_9CC_ANTI_TAMPER_DOORS)) {
        if ((d->flags & 0x4000) && (!(d->flags & 0x80) || !flag_getValue(d->unk1E[0].unk4_0))) {
            state = 7;
        }
        func_80800B14_chdoor(arg0, state);
        switch (d->type) {
            case 1:
                arg0->rotation[1] = d->unk10[1];
                break;
            case 2:
                ml_vec3s_to_vec3f(arg0->position, d->unk10);
                break;
            case 3:
                arg0->rotation[0] = d->unk10[1];
                break;
            case 4:
                ml_vec3s_to_vec3f(arg0->position, d->unk10);
                arg0->rotation[2] = 0.0f;
                break;
            case 5:
                _subaddiefade_entrypoint_1(arg0, 0xFF);
                break;
        }
        func_80103014(arg0);
    }
}

// __chdoor_updateClosing?
void func_808008A0_chdoor(Actor* arg0)
{
    DoorMakeData* d;
    s32 state;

    d = actor_getAdditionalMem(arg0, 0);
    if (d->unkE != 0) {
        state = 5;
    } else {
        state = 6;
    }
    if ((d->flags & 0x4000) && (!(d->flags & 0x80) || !flag_getValue(d->unk1E[1].unk4_0))) {
        state = 8;
    }
    func_80800B14_chdoor(arg0, state);
    switch (d->type) {
        case 1:
            arg0->rotation[1] = d->unk10[0];
            break;
        case 2:
            ml_vec3s_to_vec3f(arg0->position, d->unk16);
            break;
        case 3:
            arg0->rotation[0] = d->unk10[0];
            break;
        case 4:
            ml_vec3s_to_vec3f(arg0->position, d->unk16);
            arg0->rotation[2] = d->unk1C * 0.00390625f;
            break;
        case 5:
            _subaddiefade_entrypoint_1(arg0, 0);
            break;
    }
    func_80103014(arg0);
}

void func_808009F4_chdoor(Actor* arg0)
{
    DoorMakeData* d;
    f32 t;
    s16 saved;

    d = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 1:
        case 2:
        case 7:
            saved = d->unkC;
            d->unkC = 0;
            func_80800754_chdoor(arg0);
            d->unkC = saved;
            break;
        case 6:
            t = d->unkA * 0.00390625f - arg0->unk58;
            func_80800B14_chdoor(arg0, 3);
            arg0->unk58 = t;
            break;
        case 3:
            t = d->unkA * 0.00390625f - arg0->unk58;
            func_80800B14_chdoor(arg0, 6);
            arg0->unk58 = t;
            break;
        case 4:
        case 5:
        case 8:
            saved = d->unkE;
            d->unkE = 0;
            func_808008A0_chdoor(arg0);
            d->unkE = saved;
            break;
    }
}

void func_80800B14_chdoor(Actor* arg0, s32 state)
{
    DoorMakeData* d;
    s32 cur;
    s32 a;
    s32 b;

    d = actor_getAdditionalMem(arg0, 0);
    cur = arg0->unk70_10;
    a = (d->flags & 4) ? TRUE : FALSE;
    b = (d->flags & 8) ? TRUE : FALSE;
    if (d->unk8_25) {
        switch (cur) {
            case 3:
                func_80101FDC(arg0, 6);
                func_80800FC0_chdoor(arg0, 1);
                arg0->unk58 = d->unkA * 0.00390625f;
                break;
            case 6:
                func_80101FDC(arg0, 3);
                if (d->unkC == 0) {
                    func_80800FC0_chdoor(arg0, 0);
                }
                arg0->unk58 = d->unkA * 0.00390625f;
                break;
        }
        d->unk8_25 = 0;
        return;
    }
    func_80101FDC(arg0, state);
    switch (state) {
        case 1:
            _subaddieaudioloop_entrypoint_2(arg0);
            func_80103110(arg0, a | b);
            func_80801330_chdoor(arg0, 0);
            if (d->flags & 0x100) {
                func_800E148C(func_800E1610(2, 100.0f, 0.85f, arg0->position), 1000.0f, 4000.0f);
                func_80018820(0, 1.0f, 0.4f);
            }
            break;
        case 2:
            func_80800FC0_chdoor(arg0, 0);
            arg0->unk58 = d->unkC * 0.00390625f;
            func_80103110(arg0, 1);
            break;
        case 3:
            if (d->flags & 0x40) {
                func_800FC660(0x10);
            }
            if (d->unkC == 0) {
                func_80800FC0_chdoor(arg0, 0);
            }
            arg0->unk58 = d->unkA * 0.00390625f;
            func_808005E4_chdoor(arg0, 1);
            func_80103110(arg0, 1);
            func_80801330_chdoor(arg0, 1);
            break;
        case 4:
            _subaddieaudioloop_entrypoint_2(arg0);
            func_80103110(arg0, a | b);
            if (d->flags & 0x800) {
                func_8010A624(arg0);
            }
            if (d->flags & 0x2000) {
                arg0->unk64_16 = 0;
            }
            if (d->flags & 1) {
                actor_mark_delete(arg0);
            }
            break;
        case 5:
            func_80800FC0_chdoor(arg0, 1);
            arg0->unk58 = d->unkE * 0.00390625f;
            func_80103110(arg0, 1);
            break;
        case 6:
            if (d->flags & 0x1000) {
                func_800FC660(0x17);
            }
            if (d->unkE == 0) {
                func_80800FC0_chdoor(arg0, 1);
            }
            if (d->flags & 0x800) {
                func_8010A63C(arg0);
            }
            if (d->flags & 0x2000) {
                arg0->unk64_16 = 1;
            }
            arg0->unk58 = d->unkA * 0.00390625f;
            func_808005E4_chdoor(arg0, 0);
            func_80103110(arg0, 1);
            break;
        case 7:
            func_80800FC0_chdoor(arg0, 0);
            func_80103110(arg0, b);
            break;
        case 8:
            func_80800FC0_chdoor(arg0, 1);
            func_80103110(arg0, b);
            break;
    }
}

void func_80800FC0_chdoor(Actor* arg0, s32 index)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    if (d->unk1E[index].unk4_15) {
        if ((d->flags & 0x80) && d->unk1E[index].unk4_0 != 0) {
            if (!flag_getAndSetValue(d->unk1E[index].unk4_0, 1)) {
                _capod_entrypoint_13(arg0->unk0, NULL, d->unk1E[index].unk3, d->unk1E[index].unk0);
            }
        } else {
            _capod_entrypoint_13(arg0->unk0, NULL, d->unk1E[index].unk3, d->unk1E[index].unk0);
        }
    }
}

// chdoor_entrypoint_1
s32 chdoor_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    DoorMakeData* d;
    s32 cut1;
    s32 cut2;

    d = actor_getAdditionalMem(arg0, 0);
    switch (msg) {
        case EVENT_07_ACTIVATE:
            if (arg2 != 0 && d->unkA * 0.00390625f == 0.0f) {
                _chdoormake_entrypoint_5(arg0, arg2);
            }
            switch (arg0->unk70_10) {
                case 6:
                    d->unk8_25 = 1;
                    break;
                case 1:
                    func_80800754_chdoor(arg0);
                    return TRUE;
            }
            break;
        case EVENT_08_DEACTIVATE:
            if (!(d->flags & 2)) {
                return FALSE;
            }
            switch (arg0->unk70_10) {
                case 3:
                    d->unk8_25 = 1;
                    break;
                case 4:
                    func_808008A0_chdoor(arg0);
                    return TRUE;
            }
            break;
        case EVENT_49_MAP_LOADED:
            cut1 = d->unk1E[0].unk2;
            cut2 = d->unk1E[1].unk2;
            if (cut1 != -1 && _glcutDll_entrypoint_19(cut1)) {
                func_80800754_chdoor(arg0);
                return TRUE;
            }
            if (cut2 != -1 && _glcutDll_entrypoint_19(cut2)) {
                func_808008A0_chdoor(arg0);
                return TRUE;
            }
            return FALSE;
        case EVENT_6F_FIRST_PERSON_A_PRESSED:
            if (!(d->flags & 0x200)) {
                return FALSE;
            }
            return func_808013C0_chdoor(arg0, arg2);
        case EVENT_0E_CAMERA_UPDATE:
            if (!(d->flags & 0x4000)) {
                return 2;
            }
            if (arg2 == d->unk1E[0].unk3) {
                if (_capod_entrypoint_17(d->unk1E[0].unk6 * 0.00390625f)) {
                    func_80800B14_chdoor(arg0, 3);
                    return 3;
                }
            } else if (arg2 == d->unk1E[1].unk3) {
                if (_capod_entrypoint_17(d->unk1E[1].unk6 * 0.00390625f)) {
                    func_80800B14_chdoor(arg0, 6);
                }
            }
            return 3;
        default:
            return FALSE;
    }
    return TRUE;
}

void func_80801330_chdoor(Actor* arg0, s32 arg1)
{
    DoorMakeData* d;
    s32 set;

    d = actor_getAdditionalMem(arg0, 0);
    if (d->flagId != -1 && !(d->flags & 0x20)) {
        set = arg1 ? TRUE : FALSE;
        if (d->flags & 0x10) {
            flag_setValue(d->flagId, set ? FALSE : TRUE);
        } else {
            flag_setValue(d->flagId, set);
        }
    }
}

s32 func_808013C0_chdoor(Actor* arg0, s32 arg1)
{
    DoorMakeData* d;
    f32 pos[3];
    f32 y;
    f32 left[3];
    f32 right[3];
    f32 dir[3];
    f32 dx;
    f32 dz;

    d = actor_getAdditionalMem(arg0, 0);
    character_getCoords(arg1, pos);
    if (d->type == 2) {
        y = d->unk10[1];
    } else {
        y = arg0->position[1];
    }
    if (mlAbsF(pos[1] - y) > 100.0f) {
        return FALSE;
    }
    dx = ml_cosf_deg(arg0->rotation[1]) * 100.0f;
    dz = ml_cachedSinf() * 100.0f;
    left[0] = arg0->position[0] - dx;
    left[2] = arg0->position[2] - dz;
    right[0] = arg0->position[0] + dx;
    right[2] = arg0->position[2] + dz;
    ml_vec3f_getVecFromYaw(dir, character_getYaw(arg1), 200.0f);
    ml_vec3f_add(dir, pos);
    if (!func_800F0AA4(left, right, pos, dir)) {
        return FALSE;
    }
    func_808009F4_chdoor(arg0);
    return TRUE;
}
