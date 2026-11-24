#include "ch/squits.h"

typedef struct {
    /* 0x00 */ s16 sfx;
    /* 0x02 */ s16 volume;
    /* 0x04 */ f32 pitch;
    /* 0x08 */ f32 time;
} SquitsSound;

typedef struct {
    /* 0x00 */ SquitsSound* sounds;
    /* 0x04 */ s32 count;
    /* 0x08 */ f32 duration;
} SquitsPhrase;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 phrase;
    /* 0x14 */ f32 timer;
    /* 0x18 */ u32 usedDialogs;
} SquitsData;

#define SQUITS_DATA(a) ((SquitsData*)(a)->actorData)

s32 func_808001A4_chsquits(Actor* arg0);
void func_80800358_chsquits(Actor* arg0);
void func_808003C4_chsquits(Actor* arg0);
s32 func_80800528_chsquits(f32 arg0, f32 arg1, f32 arg2);
void func_80800564_chsquits(Actor* arg0);

void func_80800054_chsquits(Actor* arg0);
void func_8080000C_chsquits(Actor* arg0);
s32 func_80800108_chsquits(Actor* arg0, s32 msg, s32 arg2);

u32 D_808005B0_chsquits[12] = {0x42B55F0,  0x3F4CCCCD, 0x3E99999A, 0x42B55F0,
                               0x3F19999A, 0x3F4CCCCD, 0x55755F0,  0x3F99999A,
                               0x40400000, 0x4E455F0,  0x3FA66666, 0x40866666};
u32 D_808005E0_chsquits[6] = {0x42B55F0, 0x3F266666, 0x3E99999A, 0x4E455F0, 0x3FA66666, 0x3F800000};
u32 D_808005F8_chsquits[9] = {0x55955F0,  0x3FB33333, 0x0,        0x42B55F0, 0x3F333333,
                              0x3F19999A, 0x42B55F0,  0x3ECCCCCD, 0x40733333};
u32 D_8080061C_chsquits[30] = {
    0x42B55F0,  0x3FCCCCCD, 0x3E4CCCCD, 0x42B55F0,  0x3FB33333, 0x3ECCCCCD, 0x42B55F0,  0x3F99999A,
    0x3F19999A, 0x42B55F0,  0x3FCCCCCD, 0x3F4CCCCD, 0x42B55F0,  0x3FD9999A, 0x3F800000, 0x42B55F0,
    0x3FE66666, 0x3F99999A, 0x42B55F0,  0x3F99999A, 0x3FB33333, 0x42B7D00,  0x3EB33333, 0x3FCCCCCD,
    0x40955F0,  0x3F59999A, 0x4019999A, 0x4E455F0,  0x3FA66666, 0x404CCCCD};
SquitsPhrase D_80800694_chsquits[4] = {{D_808005B0_chsquits, 4, 8.0f}, {D_808005E0_chsquits, 2, 6.0f}, {D_808005F8_chsquits,
    3, 6.0f}, {D_8080061C_chsquits, 10, 8.0f}};
s16 D_808006C4_chsquits[2] = {4970, 4971};
u32 D_808006C8_chsquits[4] = {0x136C136D, 0x136E136F, 0x13771378, 0x1379137A};
ActorData D_808006D8_chsquits = {344, 1257, 0, 1, NULL, func_80800054_chsquits, func_80105834, func_80101870, 0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080000C_chsquits, func_80107C2C,
    {{-32768, 1538}}, func_80800108_chsquits, 0, 0};
s32 D_80800720_chsquits[4] = {0x21001E, 0x1D0001, 0x1F405DC, 0};

ActorData* chsquits_entrypoint_0()
{
    return &D_808006D8_chsquits;
}
void func_8080000C_chsquits(Actor* arg0) {
    arg0->unk6C_0 = 1;
    SQUITS_DATA(arg0)->timer = rand_fBounded(5.0f, 8.0f);
}

void func_80800054_chsquits(Actor* arg0) {
    s32 pad;

    if (arg0->unk70_10 == 1 && timer_reachedZero_dupe(&arg0->unk58) && func_8010CAC0(arg0->position, 400)) {
        if (_subaddiedialog_entrypoint_11(arg0->unk0, func_808001A4_chsquits(arg0), 0, arg0->position, 0x8F)) {
            func_80101FDC(arg0, 2);
        }
        arg0->unk58 = rand_fBounded(5.0f, 8.0f);
    }
    func_80800358_chsquits(arg0);
}

s32 func_80800108_chsquits(Actor* arg0, s32 msg, s32 arg2) {
    switch (msg) {
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_80101FDC(arg0, 1);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        if (!rand_percentChance(0.2f)) {
            func_800BF744(1, 0);
            actor_mark_delete(arg0);
        } else {
            func_800BF744(1, 1);
        }
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

s32 func_808001A4_chsquits(Actor* arg0) {
    s32 count;
    u32 i;
    s32 pick;
    s32 n;

    count = 0;
    for (i = 0; i < 10; i++) {
        if (!(SQUITS_DATA(arg0)->usedDialogs & (1 << i))) {
            count++;
        }
    }
    if (count == 0) {
        SQUITS_DATA(arg0)->usedDialogs = 0;
        count = 10;
    }
    pick = rand_iBounded(0, count);
    n = 0;
    for (i = 0; i < 10; i++) {
        if (!(SQUITS_DATA(arg0)->usedDialogs & (1 << i))) {
            if (n == pick) {
                SQUITS_DATA(arg0)->usedDialogs |= (1 << i);
                return D_808006C4_chsquits[i];
            }
            n++;
        }
    }
    return D_808006C4_chsquits[0];
}

void func_80800358_chsquits(Actor* arg0) {
    switch (arg0->unk6C_0) {
    case 1:
        if (timer_reachedZero_dupe(&SQUITS_DATA(arg0)->timer)) {
            arg0->unk6C_0 = 0;
            func_80800564_chsquits(arg0);
        }
        break;
    case 0:
        func_808003C4_chsquits(arg0);
        break;
    }
}

void func_808003C4_chsquits(Actor* arg0) {
    SquitsPhrase* phrase;
    f32 prev;
    s32 done;
    s32 i;
    SquitsSound* sound;

    phrase = &D_80800694_chsquits[SQUITS_DATA(arg0)->phrase];
    prev = SQUITS_DATA(arg0)->timer;
    done = timer_reachedValueInc(&SQUITS_DATA(arg0)->timer, phrase->duration);
    for (i = 0; i < phrase->count; i++) {
        sound = &phrase->sounds[i];
        if (func_80800528_chsquits(SQUITS_DATA(arg0)->timer, prev, sound->time)) {
            func_800C4B7C(sound->sfx);
            func_800C4B70(sound->volume);
            func_800C4B64(rand_fBounded(-0.05f, 0.05f) + sound->pitch);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800720_chsquits);
        }
    }
    if (done) {
        arg0->unk6C_0 = 1;
        SQUITS_DATA(arg0)->timer = rand_fBounded(5.0f, 8.0f);
    }
}

s32 func_80800528_chsquits(f32 arg0, f32 arg1, f32 arg2) {
    if (arg2 < arg0 && arg1 <= arg2) {
        return TRUE;
    }
    return FALSE;
}

void func_80800564_chsquits(Actor* arg0) {
    SQUITS_DATA(arg0)->phrase = rand_iBounded(0, 4);
    SQUITS_DATA(arg0)->timer = 0.0f;
}
