#include "su/baddieitem.h"

typedef struct {
    u8 state;
    u8 flags;
    u8 cost;
    u8 unk3;
    s16 item;
    s16 range;
    s32 link[2];
    f32 timer;
} BaddieItem;

void func_80800224_subaddieitem(Actor* arg0, BaddieItem* item, Actor* arg2);

void subaddieitem_entrypoint_0(BaddieItem* arg0, s32 item, s32 range, s32 flags)
{
    arg0->state = 0;
    arg0->item = item;
    arg0->range = range;
    arg0->flags = flags;
    arg0->cost = 0;
    arg0->unk3 = FALSE;
    arg0->timer = 0.0f;
    _subaddielink_entrypoint_0(arg0->link);
}

void subaddieitem_entrypoint_1(BaddieItem* arg0, s32 cost)
{
    arg0->cost = cost;
}

void subaddieitem_entrypoint_2(BaddieItem* arg0)
{
    func_80090658(1);
    arg0->unk3 = TRUE;
    arg0->state = 1;
    arg0->timer = 0.0f;
    _subaddielink_entrypoint_0(arg0->link);
}

s32 subaddieitem_entrypoint_3(Actor* arg0, f32* arg1, BaddieItem* arg2)
{
    s32 result = FALSE;
    f32 position[3];
    Actor* actor;

    arg2->timer += time_getDelta();
    switch (arg2->state) {
        case 1:
            if (func_800902E4(arg0->position, arg2->range, arg2->item, &arg0) && func_8008FE14() == arg2->item && func_80090818()) {
                if (arg1 == NULL) {
                    arg1 = position;
                    func_80103DFC(arg0, arg1);
                }
                _subaddielink_entrypoint_1(arg2->link, (s32)func_8008FDEC());
                func_80090768(arg1);
                arg2->state = 2;
            }
            break;
        case 2:
            if (!_subaddielink_entrypoint_2(arg2->link)) {
                func_80800224_subaddieitem(arg0, arg2, NULL);
            } else {
                actor = (Actor*)_subaddielink_entrypoint_4(arg2->link);
                if (!actor->unk64_22 && !actor->unk64_23) {
                    func_80800224_subaddieitem(arg0, arg2, actor);
                }
            }
            break;
        case 3:
            if (arg2->unk3) {
                func_80090658(0);
                arg2->unk3 = FALSE;
            }
            _subaddielink_entrypoint_0(arg2->link);
            arg2->state = 0;
            result = TRUE;
            break;
    }
    return result;
}

void func_80800224_subaddieitem(Actor* arg0, BaddieItem* item, Actor* arg2)
{
    if (item->flags & 2) {
        func_800FC660(0xE);
    }
    if ((item->flags & 1) && arg2 != NULL) {
        actor_mark_delete(arg2);
    }
    _subaddielink_entrypoint_0(item->link);
    if (item->cost) {
        inventory_addValue(func_800D1B34(item->item), -item->cost);
    }
    event_sendToActor(arg0, 0x2D, item->item);
    item->state = 3;
}
