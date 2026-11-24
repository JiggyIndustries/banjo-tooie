#include "core1/1E38970.h"

void func_80020E40(ALLink* ln, ALLink* to) {
    ln->next = to->next;
    ln->prev = to;
    if (to->next) {
        to->next->prev = ln;
    }
    to->next = ln;
}

void func_80020E74(ALLink* ln) {
    if (ln->next) {
        ln->next->prev = ln->prev;
    }
    if (ln->prev) {
        ln->prev->next = ln->next;
    }
}
