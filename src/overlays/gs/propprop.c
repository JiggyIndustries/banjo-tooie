#include "gs/propprop.h"


void gspropprop_entrypoint_2(PropPropRecord *prop);
s32 _gsproplookup_entrypoint_1_raw();
s32 func_8001211C_4arg();

void gspropprop_entrypoint_0(PropPropRecord* prop, s32 pos[3])
{
    pos[0] = prop->position[0];
    pos[1] = prop->position[1];
    pos[2] = prop->position[2];
}

f32 func_8080001C_gspropprop(PropPropRecord* prop)
{
    return func_800B0CFC(func_800BFC94(_gsproplookup_entrypoint_1(prop)));
}

f32 func_80800050_gspropprop(PropPropRecord* prop)
{
    return func_800B2354((void*)func_800B2840(func_800BFC34(_gsproplookup_entrypoint_0(prop))));
}

f32 gspropprop_entrypoint_1(PropPropRecord* prop)
{
    if (prop->unkA_1) {
        return func_80800050_gspropprop(prop) * 0.5f * prop->unkA * 0.01f;
    }
    return func_8080001C_gspropprop(prop) * 0.5f * prop->unk0_2 * 0.01f;
}

// Advance the prop's sprite frame from the global timer, per the sprite's animation mode
void gspropprop_entrypoint_2(PropPropRecord *prop)
{
    ImageStruct *sprite;
    s32 time_div;
    s32 mode;
    s32 unk_0;
    s32 unk_1;
    s32 frame_count;
    s32 unk_2;
    s32 cycle_len;
    s32 start_offset;
    s32 unk_3;
    s32 frame;

    sprite = ((PropPropFlags *) prop)->unkA_0 ? func_800EC3E8(prop->marker)
                                           : func_800BFC94(_gsproplookup_entrypoint_1_raw(prop));
    if ((sprite != NULL) && (sprite->unk10_25 != 0)) {
        time_div = sprite->unk10_28;
        mode = sprite->unk10_25;
        unk_0 = sprite->unk10_23;
        unk_1 = sprite->unk10_21;
        frame_count = sprite->unk0;
        unk_2 = (mode == 1) || (mode == 2U);
        cycle_len = (mode == 3) ? frame_count : (frame_count - unk_2) * 2;

        start_offset = (s32) (((PropPropFlags *) prop)->unkA_6 * cycle_len) / 32;
        frame = (((func_8001211C_4arg(unk_2, cycle_len, prop, unk_0) % (cycle_len * time_div)) / time_div) + start_offset) % cycle_len;
        unk_3 = 0;
        switch (unk_0) {
            default:
                unk_0 = 0;
                break;
            case 1:
                unk_0 = (((PropPropFlags *) prop)->unkA_6 & 2) ? 1 : 0;
                break;
            case 2:
                unk_0 = 1;
                break;
            case 3:
                unk_0 = ((PropPropFlags *) prop)->unk2_1;
        }

        switch (mode) {
            case 4:
                unk_3 = frame_count <= frame;
            case 1:
                unk_1 = frame_count <= frame;
                break;
            case 2:
                unk_3 = frame_count <= frame;
            default:
                switch (unk_1) {
                    case 1:
                        unk_1 = (((PropPropFlags *) prop)->unkA_6 & 1) ? 1 : 0;
                        break;
                    case 2:
                        unk_1 = 1;
                        break;
                    default:
                        if (((PropPropFlags *) prop)->unkA_0) {
                            unk_1 = prop->unkA_5;
                        } else {
                            unk_1 = ((PropPropFlags *) prop)->unk2_1;
                        }
                        // Matching: empty statement needed for the match.
                        if (1)
                            ;
                        break;
                }
        }

        if ((unk_1 ^ unk_0 ^ unk_3)) {
            frame = cycle_len - frame;
        }

        frame += unk_2 ? unk_0 : -unk_0;
        frame = (frame < 0) ? frame + frame_count : frame % frame_count;
        prop->unkA_11 = frame;
        if (((PropPropFlags *) prop)->unkA_0) {
            prop->unkA_5 = unk_1;
        } else {
            prop->unk0_1 = unk_1;
        }
    }
}

void gspropprop_entrypoint_3(PropPropRecord* prop, GraphicsBuffers* gfx)
{
    f32 position[3];
    f32 rotation[3];

    ml_vec3s_to_vec3f(position, prop->position);
    if (prop->unkA_1) {
        s32 model = _gsproplookup_entrypoint_0(prop);

        rotation[0] = 0.0f;
        rotation[1] = prop->unk2 * 2.0f;
        rotation[2] = prop->unk3 * 2.0f;
        func_800BFAD0((s32)gfx, position, rotation, prop->unkA * 0.01f, model);
    } else {
        func_800BFB58(gfx, position, prop->unk0_2 * 0.01f, _gsproplookup_entrypoint_1(prop),
            prop->unk0_16, prop->unk0_13, prop->unk0_10, prop->unk0_1, prop->unkA_11);
    }
}
