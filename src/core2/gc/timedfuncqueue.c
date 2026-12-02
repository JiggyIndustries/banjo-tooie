#include "core2/gc/timedfuncqueue.h"

// The timed function queue and its clock.
// D_8012AB60
unkStruct8012AB60 sTimedFuncQueue;

// func_800C9750
TimedFunction* __timedFuncQueue_insert(f32 arg0, s32 arg1, void (*arg2)(), s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    TimedFunction* sp24;
    Vector* var_a0;
    TimedFunction* temp_v0_2;
    TimedFunction* var_v1;
    TimedFunction* temp_v0_3;

    var_a0 = sTimedFuncQueue.unk0;
    if (var_a0 == NULL) {
        sTimedFuncQueue.unk0 = vector_new(sizeof(TimedFunction), 8);
        var_a0 = sTimedFuncQueue.unk0;
    }
    sp24 = vector_begin(var_a0);
    temp_v0_2 = vector_end(sTimedFuncQueue.unk0);
    if (temp_v0_2 == sp24) {
        sTimedFuncQueue.unk4 = 0.0f;
    } else {
        arg0 += sTimedFuncQueue.unk4;
    }
    for (var_v1 = sp24; var_v1 < temp_v0_2; var_v1++) {
        if (arg0 < var_v1->time) {
            break;
        }
    }
    temp_v0_3 = vector_insert(&sTimedFuncQueue.unk0, var_v1 - sp24);
    temp_v0_3->time = arg0;
    temp_v0_3->argc = arg1;
    temp_v0_3->func = arg2;
    temp_v0_3->arg[0] = arg3;
    temp_v0_3->arg[1] = arg4;
    temp_v0_3->arg[2] = arg5;
    temp_v0_3->arg[3] = arg6;
    temp_v0_3->arg[4] = arg7;
    return temp_v0_3;
}

// func_800C986C
void __timedFunc_execute(TimedFunction* arg0) {
    switch (arg0->argc) {
    case 0:
        arg0->func();
        break;
    case 1:
        arg0->func(arg0->arg[0]);
        break;
    case 2:
        arg0->func(arg0->arg[0], arg0->arg[1]);
        break;
    case 3:
        arg0->func(arg0->arg[0], arg0->arg[1], arg0->arg[2]);
        break;
    case 4:
        arg0->func(arg0->arg[0], arg0->arg[1], arg0->arg[2], arg0->arg[3]);
        break;
    case 5:
        arg0->func(arg0->arg[0], arg0->arg[1], arg0->arg[2], arg0->arg[3], arg0->arg[4]);
        break;
    case 6:
        arg0->func(&arg0->data);
        break;
    }
}

// Plays music at a volume (timed call target).
void func_800C9974(u32 arg0, u32 arg1)
{
    coMusicPlayer_playMusic(arg0, arg1);
}

void func_800C9994(u32 arg0, u32 arg1, u32 arg2)
{
    func_800FCAE0(arg0, arg1, arg2);
}

// Plays a sound with the pitch passed in thousandths (timed call target).
void func_800C99B4(SfxId arg0, s32 arg1, s32 arg2) {
    func_800C3FF0(arg0, arg1 / 1000.0f, arg2);
}

// Plays a positional sound from a packed argument (timed call target).
// func_800C99F0
void __timed_playSfxAtPosition(unkStruct800C99F0* arg0) {
    func_800C4244(arg0->sfx_id, arg0->unk4, arg0->unk8, arg0->unkC, arg0->unk18, arg0->unk1C);
}

// Shows a dialog from a packed argument (timed call target).
void func_800C9A38(unkStruct800C9A38* arg0) {
    f32* sp28;

    sp28 = arg0->unkC;
    if (ml_vec3f_is_zero(sp28) != 0) {
        _subaddiedialog_entrypoint_11(arg0->unk0, arg0->unk4, arg0->unk8, NULL, arg0->unk18);
        return;
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg0->unk4, arg0->unk8, sp28, arg0->unk18);
}

void func_800C9AB0(s32 arg0) {
    switch (arg0) {
    case 1:
        func_80090708(1);
        break;
    case 2:
        func_80090708(3);
        break;
    case 3:
        func_80090708(2);
        break;
    case 0:
        func_80090708(0);
        break;
    case 5:
        func_800A51C0();
        break;
    }
}

void func_800C9B30(Unk80132ED0* arg0, s32 arg1, s32 arg2)
{
    Unk80132ED0* sp1C = arg0;
    s32* p2 = &arg2;
    s32* p1 = &arg1;
    s32* p0 = (s32*)&arg0;

    if (sp1C->unk12_1) {
    }
    if ((func_801069A4(sp1C) != 0) && (arg1 == ((u32)sp1C->unk12_1)))
    {
        event_sendToActorByMarker(sp1C, EVENT_22_DELAY_ELAPSED, arg2);
    }
}

// Clears the timed function queue.
void func_800C9B84(void) {
    if (sTimedFuncQueue.unk0 != NULL) {
        vector_clear(sTimedFuncQueue.unk0);
    }
}

// func_800C9BB4
void timed_playSfx(f32 arg0, SfxId arg1, f32 arg2, s32 arg3) {
    timedFunc_set_3(arg0, func_800C99B4, arg1, arg2 * 1000.0f, arg3);
}

// Plays music after a delay.
void func_800C9C04(f32 arg0, u32 arg1, u32 arg2) {
    timedFunc_set_2(arg0, func_800C9974, arg1, arg2);
}

void func_800C9C34(f32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    timedFunc_set_3(arg0, func_800C9994, arg1, arg2, arg3);
}

// func_800C9C70
void timed_playSfxAtPosition(f32 arg0, u32 arg1, f32 arg2, u32 arg3, f32* arg4, f32 arg5, f32 arg6) {
    unkStruct800C9C70 sp18;

    sp18.unk0 = arg1;
    sp18.unk8 = arg3;
    sp18.unk4 = arg2;
    sp18.unk18 = arg5;
    sp18.unk1C = arg6;
    ml_vec3f_copy(sp18.unkC, arg4);
    timedFunc_set_6(arg0, __timed_playSfxAtPosition, &sp18);
}

// Shows a dialog after a delay?
void func_800C9CD0(f32 arg0, Unk80132ED0* arg1, u32 arg2, u32 arg3, f32* arg4, s16 arg5) {
    unkStruct800C9A38 sp1C;

    sp1C.unk0 = arg1;
    sp1C.unk4 = arg2;
    sp1C.unk8 = arg3;
    sp1C.unk18 = arg5;
    if (arg4 != NULL) {
        ml_vec3f_copy(sp1C.unkC, arg4);
    } else {
        ml_vec3f_clear(sp1C.unkC);
    }
    timedFunc_set_6(arg0, func_800C9A38, &sp1C);
}

void func_800C9D38(f32 arg0, s32 arg1) {
    timedFunc_set_1(arg0, func_800C9AB0, arg1);
}

void func_800C9D60(f32 arg0, s32 arg1) {
    timedFunc_set_1(arg0, func_800A54F8, arg1);
}

void func_800C9D88(f32 arg0) {
    timedFunc_set_0(arg0, func_800A5524);
}

// func_800C9DAC
void timedFunc_set_0(f32 arg0, void (*arg1)(void)) {
    __timedFuncQueue_insert(arg0, 0, arg1, 0, 0, 0, 0, 0);
}

// func_800C9DE4
void timedFunc_set_1(f32 arg0, void (*arg1)(s32), s32 arg2) {
    __timedFuncQueue_insert(arg0, 1, arg1, arg2, 0, 0, 0, 0);
}

// func_800C9E20
void timedFunc_set_2(f32 arg0, void (*arg1)(), s32 arg2, s32 arg3) {
    __timedFuncQueue_insert(arg0, 2, arg1, arg2, arg3, 0, 0, 0);
}

// func_800C9E64
void timedFunc_set_3(f32 arg0, void (*arg1)(), s32 arg2, s32 arg3, s32 arg4) {
    __timedFuncQueue_insert(arg0, 3, arg1, arg2, arg3, arg4, 0, 0);
}

// func_800C9EAC
void timedFunc_set_4(f32 arg0, void (*arg1)(s32, s32, s32, s32), s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    __timedFuncQueue_insert(arg0, 4, arg1, arg2, arg3, arg4, arg5, 0);
}

// func_800C9EF8
void timedFunc_set_6(f32 arg0, void (*arg1)(), void* arg2) {
    rare_memcpy(__timedFuncQueue_insert(arg0, 6, arg1, 0, 0, 0, 0, 0)->data, arg2, 0x50);
}

// func_800C9F48
void timed_sendDelayElapsed(f32 arg0, Unk80132ED0 *arg1, s32 arg2) {
    __timedFuncQueue_insert(arg0, 3, func_800C9B30, *(s32*)&arg1, arg1->unk12_1, arg2, 0, 0);
}

// func_800C9F94
s32 timedFuncQueue_is_empty(void) {
    s32 var_v0;

    var_v0 = sTimedFuncQueue.unk0 == NULL;
    if (var_v0 == 0) {
        var_v0 = vector_size(sTimedFuncQueue.unk0) == 0;
        return var_v0;
    }
#ifdef AVOID_UB
    return var_v0;
#endif
}

// func_800C9FD0
void timedFuncQueue_flush(void) {
    TimedFunction* temp_v0;
    TimedFunction sp24;

    if (sTimedFuncQueue.unk0 != NULL) {
        if (vector_size(sTimedFuncQueue.unk0) > 0) {
            do {
                temp_v0 = vector_begin(sTimedFuncQueue.unk0);
                rare_memcpy(&sp24, temp_v0, sizeof(TimedFunction));
                vector_erase(sTimedFuncQueue.unk0, 0);
                __timedFunc_execute(&sp24);
            } while (vector_size(sTimedFuncQueue.unk0) > 0);
        }
        vector_free(sTimedFuncQueue.unk0);
        sTimedFuncQueue.unk0 = NULL;
    }
}

// func_800CA060
void timedFuncQueue_free(void) {
    if (sTimedFuncQueue.unk0 != NULL) {
        vector_free(sTimedFuncQueue.unk0);
        sTimedFuncQueue.unk0 = NULL;
    }
}

// Only resets the queue clock; the vector is made on first insert.
// func_800CA098
void timedFuncQueue_init(void) {
    sTimedFuncQueue.unk4 = 0.0f;
}

// func_800CA0A8
void timedFuncQueue_update(void) {
    f32* temp_v0;
    TimedFunction sp24;

    if (timedFuncQueue_is_empty() == 0) {
        sTimedFuncQueue.unk4 += time_getDelta();
        if (vector_size(sTimedFuncQueue.unk0) > 0) {
            do {
                temp_v0 = vector_begin(sTimedFuncQueue.unk0);
                if (sTimedFuncQueue.unk4 < *temp_v0) {
                    break;
                }
                rare_memcpy(&sp24, temp_v0, sizeof(TimedFunction));
                vector_erase(sTimedFuncQueue.unk0, 0);
                __timedFunc_execute(&sp24);
            } while (vector_size(sTimedFuncQueue.unk0) > 0);
        }
        if (vector_size(sTimedFuncQueue.unk0) == 0) {
            vector_free(sTimedFuncQueue.unk0);
            sTimedFuncQueue.unk0 = NULL;
        }
    }
}

// func_800CA174
void timedFuncQueue_defrag(void) {
    if (sTimedFuncQueue.unk0 != NULL) {
        sTimedFuncQueue.unk0 = vector_defrag(sTimedFuncQueue.unk0);
    }
}
