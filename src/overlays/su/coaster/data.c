#include "su/coasterdata.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s16 unk8;
} CoasterDataUnk;

CoasterData D_808003C0_sucoasterdata[9] = {
    {MARKER_15A_WARRIOR_BADDY, 190,
     {{SFX_4BB_WARRIOR_BADDY_ALERT, 28000, 230, 51}, {SFX_3FF_CLAW_SWIPE, 28000, 256, 128}, {SFX_4BD_WARRIOR_BADDY_OW, 28000, 179, 25}, {SFX_4BD_WARRIOR_BADDY_OW, 28000, 204, 25},
      {SFX_443_MUMBO_BUGABUGOW_MUFFLED, 28000, 435, 0}, {0, 28000, 256, 0}, {0, 28000, 256, 0}},
     0x10000, 0x2000, 0x0, -1, 0x8C, 0.12f, 8, 200, 80, 50, 0},
    {MARKER_1A2_DIGGER_GROUND, 191,
     {{SFX_4BE_DIGGER_GROUND_ALERT, 28000, 256, 25}, {SFX_3FF_CLAW_SWIPE, 16000, 256, 115}, {SFX_4BE_DIGGER_GROUND_ALERT, 28000, 230, 76}, {SFX_4C2_DIGGER_GROUND_DIE, 28000, 256, 25},
      {SFX_443_MUMBO_BUGABUGOW_MUFFLED, 28000, 435, 0}, {SFX_416_HITTING_AN_ENEMY_2, 16000, 256, 153}, {0, 28000, 256, 0}},
     0x10000, 0x0, 0x2, -1, 0x50, 0.12f, 8, 150, 60, 50, 1},
    {MARKER_1A1_HILLBILLY, 192,
     {{0, 28000, 256, 25}, {SFX_3FF_CLAW_SWIPE, 16000, 256, 102}, {SFX_4D0_HILLBILLY_OW, 28000, 230, 0}, {SFX_4D0_HILLBILLY_OW, 28000, 256, 25},
      {SFX_443_MUMBO_BUGABUGOW_MUFFLED, 28000, 435, 0}, {0, 28000, 256, 0}, {0, 28000, 256, 0}},
     0x10000, 0x0, 0x0, -1, 0x64, 0.12f, 8, 200, 80, 65, 1},
    {MARKER_190_FAIRGROUND_WORKER, 193,
     {{SFX_4F9_UNKNOWN, 25000, 435, 51}, {0, 28000, 256, 0}, {SFX_4F8_UNKNOWN, 25000, 396, 25}, {SFX_4F8_UNKNOWN, 25000, 435, 25},
      {SFX_443_MUMBO_BUGABUGOW_MUFFLED, 28000, 435, 0}, {SFX_416_HITTING_AN_ENEMY_2, 16000, 256, 130}, {0, 28000, 256, 0}},
     0x10000, 0x8000, 0x2, -1, 0xC8, 0.12f, 8, 200, 100, 70, 2},
    {MARKER_2FE_DINO_COASTER, 88,
     {{SFX_5CF_DINO_COASTER_ALERT, 28000, 153, 51}, {SFX_5BC_CAVEMAN_TALK_1, 28000, 128, 102}, {SFX_510_MUMBO_OW_2, 28000, 153, 25}, {SFX_4F3_VILE_EGH, 28000, 128, 0},
      {SFX_443_MUMBO_BUGABUGOW_MUFFLED, 28000, 435, 0}, {0, 28000, 256, 0}, {0, 28000, 256, 0}},
     0x30000, 0x40000, 0x0, -1, 0x96, 0.12f, 8, 200, 100, 70, 0},
    {MARKER_32B_JRL_PIRATE, 194,
     {{SFX_5E5_PIRATE_ALERT, 25000, 409, 51}, {SFX_3FF_CLAW_SWIPE, 16000, 256, 128}, {SFX_54A_CAPTAIN_BLACKEYE_TALK_3, 25000, 320, 25}, {SFX_54A_CAPTAIN_BLACKEYE_TALK_3, 25000, 358, 25},
      {SFX_443_MUMBO_BUGABUGOW_MUFFLED, 28000, 435, 0}, {0, 28000, 256, 0}, {0, 28000, 256, 0}},
     0x10000, 0x0, 0x0, -1, 0x8C, 0.12f, 8, 200, 70, 70, 2},
    {MARKER_326_GI_GOBLIN, 195,
     {{SFX_5E9_BADDY_ALERT, 25000, 307, 51}, {SFX_3FF_CLAW_SWIPE, 16000, 256, 102}, {SFX_5EA_GOBLIN_OW, 25000, 230, 25}, {SFX_5EB_GOBLIN_DIE, 25000, 230, 25},
      {SFX_443_MUMBO_BUGABUGOW_MUFFLED, 28000, 435, 0}, {SFX_5C1_METAL_CLANK_1, 22000, 204, 148}, {0, 28000, 256, 0}},
     0x10000, 0x0, 0x2, -1, 0x96, 0.12f, 8, 200, 100, 100, 2},
    {MARKER_0AA_BIGFOOT, 196,
     {{SFX_617_BIGFOOT_ALERT, 30000, 217, 51}, {SFX_3FF_CLAW_SWIPE, 16000, 256, 128}, {SFX_618_BIGFOOT_OW, 30000, 230, 25}, {SFX_619_BIGFOOT_DIE, 30000, 230, 25},
      {SFX_443_MUMBO_BUGABUGOW_MUFFLED, 28000, 435, 0}, {0, 28000, 256, 0}, {SFX_5EC_UNKNOWN, 28000, 204, 102}},
     0x10000, 0x0, 0x0, -1, 0x78, 0.12f, 8, 150, 100, 70, 5},
    {MARKER_2F7_2D_BADDY, 197,
     {{0, 25000, 256, 51}, {SFX_3FF_CLAW_SWIPE, 16000, 256, 128}, {SFX_5ED_2D_BADDY_OW, 28000, 256, 76}, {SFX_5EE_2D_BADDY_DIE, 28000, 256, 51},
      {SFX_443_MUMBO_BUGABUGOW_MUFFLED, 28000, 435, 0}, {0, 28000, 256, 0}, {0, 28000, 256, 0}},
     0x10000, 0x0, 0x0, -1, 0xA0, 0.12f, 8, 200, 70, 70, 2},
};
CoasterDataUnk D_808006FC_sucoasterdata[7] = {{42, 1.8f, 555}, {30, 1.5f, 540}, {16, 1.5f, 526}, {20, 1.85f, 536}, {6, 1.85f,
    522}, {3, 2.2f, 274}, {68, 1.6f, 583}};
CoasterDataUnk D_80800750_sucoasterdata[7] = {{18, 2.2f, 555}, {30, 1.5f, 540}, {16, 1.5f, 526}, {20, 1.85f, 536}, {6, 1.85f,
    522}, {3, 2.2f, 274}, {68, 1.6f, 583}};
CoasterDataUnk D_808007A4_sucoasterdata[7] = {{18, 2.2f, 556}, {30, 1.5f, 540}, {16, 1.5f, 526}, {20, 1.85f, 536}, {6, 1.85f,
    522}, {3, 2.2f, 274}, {68, 1.6f, 583}};
CoasterDataUnk D_808007F8_sucoasterdata[7] = {{18, 2.5f, 252}, {30, 1.5f, 540}, {16, 1.5f, 526}, {20, 1.85f, 536}, {6, 1.85f,
    522}, {3, 2.2f, 274}, {68, 1.6f, 583}};
CoasterDataUnk D_8080084C_sucoasterdata[7] = {{44, 0.8f, 554}, {30, 0.8f, 540}, {16, 0.8f, 526}, {20, 0.7f, 511}, {6, 0.7f, 511},
    {1, 1.2f, 18}, {68, 0.95f, 253}};
CoasterDataUnk D_808008A0_sucoasterdata[7] = {{42, 1.0f, 18}, {30, 1.0f, 540}, {16, 1.0f, 526}, {20, 1.0f, 536}, {6, 1.0f, 522},
    {3, 0.8f, 274}, {44, 1.1f, 299}};
CoasterDataUnk D_808008F4_sucoasterdata[7] = {{42, 1.4f, 43}, {30, 1.4f, 540}, {16, 1.4f, 526}, {20, 1.4f, 536}, {6, 1.4f, 522},
    {3, 2.1f, 274}, {46, 2.4f, 557}};
CoasterDataUnk D_80800948_sucoasterdata[6] = {{18, 1.6f, 252}, {30, 1.3f, 284}, {16, 1.3f, 270}, {20, 1.0f, 536}, {6, 1.0f, 522}, {1, 1.5f, 274}};
CoasterDataUnk D_80800990_sucoasterdata[7] = {{3, 1.8f, 42}, {30, 1.0f, 28}, {16, 1.0f, 14}, {28, 1.0f, 30}, {14, 1.0f, 16}, {20,
    0.7f, 24}, {6, 0.7f, 10}};

s32 sucoasterdata_entrypoint_0(Actor* arg0)
{
    s32 id;
    s32 i;

    id = arg0->unk0->unk24_22;
    for (i = 0; i < 9; i++) {
        if (id == D_808003C0_sucoasterdata[i].unk0) {
            return i;
        }
    }
    return 0;
}

CoasterData* sucoasterdata_entrypoint_1(s32 arg0)
{
    return &D_808003C0_sucoasterdata[arg0];
}

s32 sucoasterdata_entrypoint_2(u32 arg0)
{
    switch (arg0) {
        case 0:
            return 60;
        case 1:
            return 60;
        case 2:
            return 90;
        case 3:
            return 120;
        case 4:
            return 50;
        case 5:
            return 120;
        case 6:
            return 80;
        case 7:
            return 40;
        case 8:
            return 120;
    }
    return 0;
}

s32 sucoasterdata_entrypoint_3(u32 arg0)
{
    switch (arg0) {
        case 0:
            return 240;
        case 1:
            return 210;
        case 2:
            return 180;
        case 3:
            return 300;
        case 4:
            return 120;
        case 5:
            return 300;
        case 6:
            return 200;
        case 7:
            return 170;
        case 8:
            return 200;
    }
    return 0;
}

s32 sucoasterdata_entrypoint_4(u32 arg0)
{
    switch (arg0) {
        case 0:
            return 320;
        case 1:
            return 300;
        case 2:
            return 340;
        case 3:
            return 360;
        case 4:
            return 400;
        case 5:
            return 380;
        case 6:
            return 420;
        case 7:
            return 440;
        case 8:
            return 460;
    }
    return 0;
}

void* sucoasterdata_entrypoint_5(u32 arg0, PropId id, s32* count)
{
    switch (arg0) {
        case 0:
            *count = 7;
            return D_8080084C_sucoasterdata;
        case 1:
            *count = 7;
            return D_80800990_sucoasterdata;
        case 3:
            switch (id) {
                case PROP_327_JIPPO_JIM:
                    *count = 7;
                    return D_808006FC_sucoasterdata;
                case PROP_328_COWBOY_JIM:
                    *count = 7;
                    return D_80800750_sucoasterdata;
                case PROP_329_FRANKEN_JIM:
                    *count = 7;
                    return D_808007A4_sucoasterdata;
                case PROP_32A_ALIEN_JIM:
                    *count = 7;
                    return D_808007F8_sucoasterdata;
            }
            break;
        case 5:
            *count = 7;
            return D_808008A0_sucoasterdata;
        case 6:
            *count = 7;
            return D_808008F4_sucoasterdata;
        case 7:
            *count = 6;
            return D_80800948_sucoasterdata;
    }
    *count = 0;
    return NULL;
}
