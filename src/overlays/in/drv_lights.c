#include "in/drv_lights.h"

void indrv_lights_entrypoint_0(s32 arg0, s32 arg1, s32 arg2)
{
    s32 pad[2];
    s32 rgb[3];
    s32 color[3];
    f32 sp40[2];
    f32 sp38[2];
    Actor* actor;
    s32 pad2;
    f32 pos[3];

    switch (arg0 & 0xFFFF) {
        case 0:
            rgb[0] = (arg1 & 0xFF000000) >> 24;
            rgb[1] = (arg1 & 0xFF0000) >> 16;
            rgb[2] = (arg1 & 0xFF00) >> 8;
            _sulights_entrypoint_1((arg0 & 0xFFFF0000) >> 16, rgb, arg2 * 0.00390625f);
            break;
        case 5:
            color[0] = (arg1 & 0xFF000000) >> 24;
            color[1] = (arg1 & 0xFF0000) >> 16;
            color[2] = (arg1 & 0xFF00) >> 8;
            light_setColors((arg0 & 0xFFFF0000) >> 16, color);
            break;
        case 1:
            func_800C8FE0((arg0 & 0xFFFF0000) >> 16, 1);
            break;
        case 2:
            func_800C8FE0((arg0 & 0xFFFF0000) >> 16, 0);
            break;
        case 3:
            sp40[0] = (u32)(arg2 & 0xFFFF);
            sp40[1] = (u32)(arg1 & 0xFFFF);
            _sulights_entrypoint_3((arg0 & 0xFFFF0000) >> 16, sp40, arg2 * 0.00390625f);
            break;
        case 4:
            sp38[0] = (u32)(arg2 & 0xFFFF);
            sp38[1] = (u32)(arg1 & 0xFFFF);
            func_800C8D4C((arg0 & 0xFFFF0000) >> 16, sp38);
            break;
        case 6:
            actor = actorList_getFromMarker((Unk80132ED0*)arg1);
            if (!actor->unk7C_12 || arg2 == -1) {
                light_setPosition((arg0 & 0xFFFF0000) >> 16, actor->position);
            } else {
                func_800DBEFC(((Unk80132ED0*)arg1)->unk4, arg2, pos);
                light_setPosition((arg0 & 0xFFFF0000) >> 16, pos);
            }
            break;
    }
}
