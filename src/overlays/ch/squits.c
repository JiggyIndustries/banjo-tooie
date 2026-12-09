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

SquitsSound D_808005B0_chsquits[4] = {
    {SFX_42B_POOP_NOISE, 22000, 0.8f, 0.3f},
    {SFX_42B_POOP_NOISE, 22000, 0.6f, 0.8f},
    {SFX_557_BLUBBER_TALKING_1, 22000, 1.2f, 3.0f},
    {SFX_4E4_UNKNOWN, 22000, 1.3f, 4.2f},
};
SquitsSound D_808005E0_chsquits[2] = {{SFX_42B_POOP_NOISE, 22000, 0.65f, 0.3f}, {SFX_4E4_UNKNOWN, 22000, 1.3f, 1.0f}};
SquitsSound D_808005F8_chsquits[3] = {{SFX_559_BLUBBER_TALKING_4, 22000, 1.4f, 0.0f}, {SFX_42B_POOP_NOISE, 22000, 0.7f, 0.6f}, {SFX_42B_POOP_NOISE, 22000, 0.4f, 3.8f}};
SquitsSound D_8080061C_chsquits[10] = {
    {SFX_42B_POOP_NOISE, 22000, 1.6f, 0.2f},
    {SFX_42B_POOP_NOISE, 22000, 1.4f, 0.4f},
    {SFX_42B_POOP_NOISE, 22000, 1.2f, 0.6f},
    {SFX_42B_POOP_NOISE, 22000, 1.6f, 0.8f},
    {SFX_42B_POOP_NOISE, 22000, 1.7f, 1.0f},
    {SFX_42B_POOP_NOISE, 22000, 1.8f, 1.2f},
    {SFX_42B_POOP_NOISE, 22000, 1.2f, 1.4f},
    {SFX_42B_POOP_NOISE, 32000, 0.35f, 1.6f},
    {SFX_409_SMALL_WATER_SPLASH, 22000, 0.85f, 2.4f},
    {SFX_4E4_UNKNOWN, 22000, 1.3f, 3.2f},
};
SquitsPhrase D_80800694_chsquits[4] = {{D_808005B0_chsquits, 4, 8.0f}, {D_808005E0_chsquits, 2, 6.0f}, {D_808005F8_chsquits,
    3, 6.0f}, {D_8080061C_chsquits, 10, 8.0f}};
s16 D_808006C4_chsquits[10] = {ASSET_136A_DIALOG_SKIVVY_TOILET_1, ASSET_136B_DIALOG_SKIVVY_TOILET_2, ASSET_136C_DIALOG_SKIVVY_TOILET_3, ASSET_136D_DIALOG_SKIVVY_TOILET_4, ASSET_136E_DIALOG_SKIVVY_TOILET_5, ASSET_136F_DIALOG_SKIVVY_TOILET_6, ASSET_1377_DIALOG_SKIVVY_TOILET_7, ASSET_1378_DIALOG_SKIVVY_TOILET_8, ASSET_1379_DIALOG_SKIVVY_TOILET_9, ASSET_137A_DIALOG_SKIVVY_TOILET_10};
ActorData D_808006D8_chsquits = {MARKER_158_GENERIC, PROP_4E9_SQUITS, 0, 1, NULL, func_80800054_chsquits, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080000C_chsquits, actor_new,
    {{-32768, 1538}}, func_80800108_chsquits, NULL};
s16 D_80800720_chsquits[8] = {33, 30, 29, 1, 500, 1500, 0, 0};

ActorData* chsquits_entrypoint_0(void)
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
        if (_subaddiedialog_entrypoint_11(arg0->unk0, func_808001A4_chsquits(arg0), 0, arg0->position, ZOOMBOX_SPRITE_8F_SKIVVY)) {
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
