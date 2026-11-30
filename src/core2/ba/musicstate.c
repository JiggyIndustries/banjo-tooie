#include "ba/musicstate.h"

extern D_8012760C_unk D_8012760C;

typedef struct {
    u8 state;
    s8 disabled;
} LocalState;

s16 D_8011A910[16] = {0, 0, 32, 31, 100, 101, 102, 126, 130, 0, 0, 0, 0, 0, 0, 0};

s32 func_800C75A0(s32 arg0)
{
    return D_8011A910[arg0];
}

u8 func_800C75B4(void) {
    return D_8012760C.unk0;
}

void func_800C75C0(void)
{
    func_800C77DC(1);
    func_800FC81C();
}

void func_800C75E8(void)
{
    D_8012760C.unk0 = 0;
    D_8012760C.unk1 = 0;
    func_800C77DC(1);
}

void func_800C7618(s32 arg0, s32 arg1)
{
    if (arg1 != 0) {
        if (comusic_isTrackQueued(arg0)) {
            if (arg1 == 1) {
                func_800FCDE0(arg0, 0, 1.5f);
            } else {
                func_800FCDE0(arg0, -1, 1.5f);
            }
            func_800FCAE0(arg0, arg1, 1000);
        } else {
            func_800FC660(arg0);
            func_800FC788(arg0, 1);
        }
    } else {
        func_800FCAE0(arg0, arg1, 1000);
        func_800FCA90(arg0);
        func_800FC788(arg0, 0);
    }
}

void func_800C76E8(void)
{
    if (D_8012760C.unk1 == 0) {
        switch (D_8012760C.unk0) {
            case 0:
            case 1:
                break;
            default:
                func_800C7618(func_800C75A0(D_8012760C.unk0), 1);
                func_800FECB8(0xA);
                break;
        }
    }
    D_8012760C.unk1++;
}

void func_800C775C(void)
{
    if (D_8012760C.unk1 == 1) {
        switch (D_8012760C.unk0) {
            case 0:
            case 1:
                break;
            default:
                func_800C7618(func_800C75A0(D_8012760C.unk0), -1);
                func_800FEC60(0xA);
                break;
        }
    }
    D_8012760C.unk1--;
    if (D_8012760C.unk1 < 0) {
        D_8012760C.unk1 = 0;
    }
}

// Switch the zone music layer to new_state; state 1 is the main theme.
void func_800C77DC(s32 new_state)
{
    switch ((*(LocalState *) &D_8012760C.unk0).state) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_800C7618(func_800C75A0((*(LocalState *) &D_8012760C.unk0).state), 0);
            break;
        case 1:
        default:
            if (!(*(LocalState *) &D_8012760C.unk0).disabled)
                func_800FEC60(10);
    }
    (*(LocalState *) &D_8012760C.unk0).state = new_state;
    if (!(*(LocalState *) &D_8012760C.unk0).disabled) {
        switch ((*(LocalState *) &D_8012760C.unk0).state) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                func_800C7618(func_800C75A0((*(LocalState *) &D_8012760C.unk0).state), -1);
                break;
            case 1:
            default:
                func_800FECB8(10);
        }
    }
}

void func_800C78CC(u32 arg0)
{
    if (arg0 != 0) {
        func_800C76E8();
        return;
    }
    func_800C775C();
}

void func_800C7900(void) 
{
    s32 temp_v0;

    if ((D_8012760C.unk1 == 0) && ((s32)D_8012760C.unk0 >= 2) && (globalTimer_getTimeMasked(3) != 0))
    {
        temp_v0 = func_800C75A0(D_8012760C.unk0);
        if (comusic_isTrackQueued(temp_v0) == 0)
        {
            func_800C7618(temp_v0, -1);
        }
    }
}
