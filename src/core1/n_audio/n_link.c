#include "core1/n_audio/n_link.h"

// func_80020E40
void n_alLink(ALLink* ln, ALLink* to) {
    ln->next = to->next;
    ln->prev = to;
    if (to->next) {
        to->next->prev = ln;
    }
    to->next = ln;
}

// func_80020E74
void n_alUnlink(ALLink* ln) {
    if (ln->next) {
        ln->next->prev = ln->prev;
    }
    if (ln->prev) {
        ln->prev->next = ln->next;
    }
}
