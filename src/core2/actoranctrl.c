#include "core2/actoranctrl.h"

FreeList* D_80136E70;

void func_80104170(void)
{
	D_80136E70 = freelist_new(func_8008B4F4(), 0x20);
}

void func_801041A0(void)
{
    freelist_free(D_80136E70);
    D_80136E70 = NULL;
}

void func_801041C8(void)
{
    if(D_80136E70)
    {
       D_80136E70 = freelist_defrag(D_80136E70);
    }
}


AnimCtrl* func_80104200(s16 index)
{
    AnimCtrl* anctrl;

    if (index != 0) {
        anctrl = freelist_at(D_80136E70, index);
    } else {
        anctrl = NULL;
    }
    return anctrl;
}

AnimCtrl* func_80104248(Actor* arg0)
{
    return func_80104200(arg0->unk8C);
}

AnimCtrl* func_80104268(s16* index)
{
    s32 next = 0;
    AnimCtrl* anctrl;

    anctrl = freelist_next(&D_80136E70, &next);
    func_8008B518(anctrl, 0);
    *index = next;
    return anctrl;
}

AnimCtrl* func_801042B8(Actor* arg0)
{
    return func_80104268(&arg0->unk8C);
}

void func_801042D8(s16* index)
{
    AnimCtrl* anctrl = func_80104200(*index);

    if (anctrl != NULL) {
        func_8008B5E8(anctrl);
        freelist_erase(D_80136E70, *index);
        *index = 0;
    }
}

void func_80104328(Actor* arg0)
{
    func_801042D8(&arg0->unk8C);
}
