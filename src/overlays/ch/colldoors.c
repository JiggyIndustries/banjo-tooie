#include "ch/colldoors.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ f32 unk4;
} ColldoorsData;

#define COLLDOORS_DATA(a) ((ColldoorsData *) (a)->actorData)

void func_808000B8_chcolldoors(Actor* arg0);
void func_80800000_chcolldoors(Actor* arg0);

s16 D_80800270_chcolldoors[8] = {19, SFX_4AD_MOVE_LOOP, 22, 25000, 1, 250, 2700, 0};
ActorData D_80800280_chcolldoors = {MARKER_0AC_DOOR, PROP_1A4_COLL_DOORS, ASSET_95A_MODEL_HFP_COLOSSEUM_KICKBALL_DOOR, 1, NULL, func_808000B8_chcolldoors, func_80105834, actor_draw,
    0x1388, 0, 0.0f, 0, 0, {{8, 3076}}, NULL, NULL, 0, 0, func_80800000_chcolldoors,
    actor_new, {{-32760, 2}}, NULL, NULL};

void func_80800000_chcolldoors(Actor* arg0)
{
    s32 isOpen;

    switch (arg0->unk74_7) {
        case 0x33:
            isOpen = flag_getValue(FLAG_577_HFP_COLOSSEUM_KICKBALL_QUARTERFINAL_DOOR_OPEN);
            break;

        case 0x34:
            isOpen = flag_getValue(FLAG_368_HFP_COLOSSEUM_KICKBALL_QUARTERFINAL_WON);
            break;

        case 0x35:
            isOpen = flag_getValue(FLAG_369_HFP_COLOSSEUM_KICKBALL_SEMIFINAL_WON);
            break;
    }
    if (isOpen) {
        arg0->position[1] += 250.0f;
        arg0->unk70_10 = 3;
    }
}

void func_808000B8_chcolldoors(Actor* arg0)
{
    s32 isOpen;

    switch (arg0->unk70_10) {
        case 1:
            isOpen = FALSE;
            switch (arg0->unk74_7) {
                case 0x33:
                    isOpen = flag_getValue(FLAG_577_HFP_COLOSSEUM_KICKBALL_QUARTERFINAL_DOOR_OPEN);
                    arg0->unk58 = 1.5f;
                    _gcfrontend_entrypoint_9(0x6E);
                    break;

                case 0x34:
                    isOpen = flag_getValue(FLAG_368_HFP_COLOSSEUM_KICKBALL_QUARTERFINAL_WON);
                    arg0->unk58 = 1.5f;
                    _gcfrontend_entrypoint_9(0x6F);
                    break;

                case 0x35:
                    isOpen = flag_getValue(FLAG_369_HFP_COLOSSEUM_KICKBALL_SEMIFINAL_WON);
                    arg0->unk58 = 1.5f;
                    _gcfrontend_entrypoint_9(0x70);
                    break;
            }
            if (isOpen) {
                COLLDOORS_DATA(arg0)->unk4 = arg0->position[1] + 250.0f;
                arg0->unk70_10 = 2;
            }
            break;

        case 2:
            if (arg0->unk58 <= 0.0f) {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800270_chcolldoors);
                if (arg0->position[1] < COLLDOORS_DATA(arg0)->unk4) {
                    arg0->position[1] += 150.0f * time_getDelta();
                } else {
                    arg0->unk70_10 = 3;
                }
            } else {
                arg0->unk58 -= time_getDelta();
            }
            break;
    }
}

ActorData* chcolldoors_entrypoint_0(void)
{
    return &D_80800280_chcolldoors;
}
