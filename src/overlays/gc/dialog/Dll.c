#include "gc/dialogDll.h"

void gcdialogDll_entrypoint_0(DialogExec* arg0) {
    s32 i;

    arg0->asset = 0;
    for (i = 0; i < 2; i++) {
        arg0->lines[i] = 0;
        arg0->count[i] = 0;
        arg0->box[i] = 0;
        arg0->index[i] = 0;
        arg0->command[i] = -1;
        arg0->text[i] = 0;
        arg0->box_flags[i].available = 0;
        arg0->box_flags[i].busy = 0;
    }
    for (i = 0; i < 4; i++) {
        arg0->queue[i].text_id = -1;
        arg0->queue[i].flags = 0;
        arg0->queue[i].caller = 0;
        arg0->queue[i].unk14 = 0;
        arg0->queue[i].caller_id = 0;
        arg0->queue[i].end_callback = 0;
        arg0->queue[i].event_callback = 0;
        arg0->queue[i].value_callback = 0;
        ml_vec3f_clear(arg0->queue[i].position);
    }
    arg0->state = 0;
    arg0->flags = arg0->queueZoomboxYPositionModify = 0;
    arg0->opened = arg0->kept = arg0->closed = arg0->pending = 0;
    arg0->total = arg0->selected = 0;
    arg0->opening = 1;
    arg0->confirmed = -1;
    arg0->queue_count = arg0->queue_first = 0;
    arg0->text_id = -1;
    arg0->last_text_id = -1;
    arg0->caller = 0;
    arg0->end_callback = 0;
    arg0->event_callback = 0;
    arg0->value_callback = 0;
    arg0->yPositionModifierIndex = 0xC;
    arg0->unk159 = 0;
    arg0->unk158 = -1;
    arg0->unk15E_3 = 1;
    arg0->unk180 = 1;
}
