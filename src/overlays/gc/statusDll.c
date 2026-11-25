#include "common.h"
#include "core2/1EAD060.h"

// The multiplayer setup.
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4;    // Player count.
    /* 0x05 */ u8 unk5[4]; // Character of each player.
    /* 0x09 */ u8 unk9;    // Game type.
    /* 0x0A */ u8 unkA[4]; // Team of each player.
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
} Status;
extern Status D_8012B400;
extern u8 D_8012762C;
void gcstatusDll_entrypoint_3();
void gcstatusDll_entrypoint_6();

// TU-NOTE: the .data table below is defined in C so IDO schedules the functions as in the original.
u8 D_80800230_gcstatusDll[4][2] = {0x1, 0x0, 0x2, 0x1, 0x4, 0x2, 0x5, 0x3};

// Set the default multiplayer setup.
void gcstatusDll_entrypoint_0(void)
{
    s32 i;

    D_8012B400.unk4 = 2;
    for (i = 0; i < 4; i++) {
        gcstatusDll_entrypoint_3(i, D_80800230_gcstatusDll[i][0]);
        gcstatusDll_entrypoint_6(i, D_80800230_gcstatusDll[i][1]);
    }
    D_8012B400.unk9 = 1;
    D_8012B400.unkF = 0;
    D_8012B400.unk10 = 0;
    D_8012B400.unk11 = 2;
    D_8012B400.unk0 = 0x173;
}

void gcstatusDll_entrypoint_1(s32 value)
{
    D_8012B400.unk0 = value;
}

void gcstatusDll_entrypoint_2(long player_count)
{
    D_8012B400.unk4 = player_count;
}

void gcstatusDll_entrypoint_3(player, character) s32 player;
s32 character;
{
    D_8012B400.unk5[player] = character;
}

void gcstatusDll_entrypoint_4(long value)
{
    D_8012B400.unk9 = value;
}

int gcstatusDll_entrypoint_5(s32 value)
{
    Status *status = &D_8012B400;
    status->unkE = value;
}

void gcstatusDll_entrypoint_6(player, team) s32 player;
s32 team;
{
    D_8012B400.unkA[player] = team;
}

int gcstatusDll_entrypoint_7(int value)
{
    Status *status = &D_8012B400;
    status->unkF = value;
}

void gcstatusDll_entrypoint_8(long value)
{
    D_8012B400.unk10 = value;
}

int gcstatusDll_entrypoint_9(unsigned int value)
{
    D_8012B400.unk11 = value;
}

int gcstatusDll_entrypoint_10()
{
    Status *status = &D_8012B400;
    return status->unk4;
}

// Player count; 1 outside the multiplayer level.
int gcstatusDll_entrypoint_11()
{
    u8 count;
    Status *status = &D_8012B400;
    count = status->unk4;
    if (D_8012762C != 0x1B) {
        return 1;
    }
    return count;
}

int gcstatusDll_entrypoint_12()
{
    return D_8012B400.unk0;
}

int gcstatusDll_entrypoint_13(s32 player)
{
    Status *status = &D_8012B400;
    return status->unk5[player];
}

s32 gcstatusDll_entrypoint_14(void)
{
    unsigned int value;
    Status *status = &D_8012B400;
    return value = status->unk9;
}

int gcstatusDll_entrypoint_15()
{
    u8 *field = &D_8012B400.unkE;
    return *field;
}

int gcstatusDll_entrypoint_16(s32 player)
{
    u8 *teams = D_8012B400.unkA;
    return teams[player];
}

int gcstatusDll_entrypoint_17()
{
    u8 value;
    Status *status = &D_8012B400;
    return value = status->unkF;
}

int gcstatusDll_entrypoint_18()
{
    u8 value;
    Status *status = &D_8012B400;
    value = status->unk10;
    return value;
}

unsigned int gcstatusDll_entrypoint_19(void)
{
    unsigned char value;
    value = D_8012B400.unk11;
    return value;
}

// Does the current game type need special first-person handling?
int gcstatusDll_entrypoint_20()
{
    int game_type;
    if (func_800D3948()) {
        game_type = gcstatusDll_entrypoint_14();
        switch (game_type) {
            case 0:

            case 4:
                break;

            case 3:
            case 5:
                return 1;

            case 6:

                break;
        }
    }
    return 0;
}
