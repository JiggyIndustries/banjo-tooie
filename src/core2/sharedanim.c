#include "core2/sharedanim.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ u16 unk4_2 : 14;
    /* 0x04 */ u16 unk4_0 : 2;
    /* 0x06 */ u16 unk6;
} Unk80124740;

Unk80124740 D_80124740[12] = {{2.0f, ASSET_114_ANIM_NEST_EGGS_IDLE, 0, 9}, {1.0f, ASSET_1CC_ANIM_NEST_FEATHERS_IDLE, 0, 9}, {1.0f, ASSET_20C_ANIM_HONEYCOMB_UNKNOWN, 0, 9}, {3.93f, ASSET_1FC_ANIM_COLLECTABLE_IDLE, 0,
    9}, {1.0f, ASSET_207_ANIM_BALLOON_IDLE, 2, 9}, {1.0f, ASSET_3C9_ANIM_UNKNOWN, 1, 9}, {0.75f, ASSET_3CA_ANIM_UNKNOWN, 1, 9}, {4.0f, ASSET_362_ANIM_GERM_MOVE,
    1, 9}, {4.0f, ASSET_362_ANIM_GERM_MOVE, 1, 9}, {4.0f, ASSET_362_ANIM_GERM_MOVE, 1, 9}, {0.35f, ASSET_3CC_ANIM_ZUBBA_ATTACK, 2, 9}, {0.0f,
    0, 0, 0}};

void func_8010DAE0(AnimCtrl* arg0, s32 arg1)
{
    s32 flags;

    flags = D_80124740[arg1].unk6;
    anctrl_reset(arg0);
    anctrl_setIndex(arg0, D_80124740[arg1].unk4_2);
    anctrl_setDuration(arg0, D_80124740[arg1].unk0);
    if (flags & 1)
    {
        anctrl_setPlaybackType(arg0, 2);
        func_8008B4A8(arg0, (flags & 0x100) ? 0 : 1);
    }
    if (flags & 2)
    {
        anctrl_setPlaybackType(arg0, 1);
    }
    if (flags & 4)
    {
        anctrl_setPlaybackType(arg0, 3);
    }
    if (flags & 8)
    {
        func_8008B188(arg0, 1);
    }
    if (flags & 0x10)
    {
        func_8008B188(arg0, 0);
    }
    if (flags & 0x800)
    {
        func_8008B188(arg0, rand_percentChance(0.5f) ? 1 : 0);
    }
    if (flags & 0x40)
    {
        func_8008B10C(arg0, 0.0f);
    }
    if (flags & 0x80)
    {
        func_8008B10C(arg0, 0.999f);
    }
    if (flags & 0x400)
    {
        func_8008B10C(arg0, rand_f());
    }
    anctrl_start(arg0);
}

void func_8010DC50(s32 arg0)
{
    Unk80136D88* rec;

    rec = func_80104148(arg0);
    if (rec->unk4 == 0)
    {
        func_8010DAE0(func_80104268(&rec->unk2), arg0);
        rec->unk0 = func_800AE020();
    }
    rec->unk4++;
}

void func_8010DCB4(s32 arg0)
{
    Unk80136D88* rec;

    rec = func_80104148(arg0);
    if (rec->unk4 > 0)
    {
        if (--rec->unk4 == 0)
        {
            func_801042D8(&rec->unk2);
            func_800ADFE0(rec->unk0);
            rec->unk0 = 0;
            if (rec->unk8 != 0)
            {
                func_80100E18(rec->unk8);
                rec->unk8 = 0;
            }
        }
    }
}

void func_8010DD20(Actor* arg0, s32 arg1, ModelBin *arg2)
{
    Unk80136D88* rec;
    AnimCtrl* anctrl;
    GraphicsBuffers* gfx;

    rec = func_80104148(arg1);
    actor_predrawMethod(arg0);
    if (!arg0->unk74_27)
    {
        return;
    }
    anctrl = func_80104200(rec->unk2);
    if (anctrl != NULL && rec->unk0 != 0)
    {
        if (!rec->unk5)
        {
            func_8008B304(anctrl);
            func_8008C200(rec->unk0, modelbin_getSkeleton(arg2), func_8008AEDC(anctrl));
            if (D_80124740[arg1].unk4_0 == 2)
            {
                gfx = graphics_getGraphicsBuffer();
                rec->unk10 = gfx->mtx + 1;
                func_800AE598(func_800AE080(rec->unk0), &gfx->mtx);
            }
        }
        func_800DF72C(func_800AE080(rec->unk0));
        switch (D_80124740[arg1].unk4_0)
        {
            case 1:
                if (rec->unk8 == 0)
                {
                    rec->unk8 = func_80100D24(arg2, arg0->unk0->unk14, 2, 0, arg0->unk0->unk16, 0);
                    rec->unkC = arg2->unk28;
                }
                modelRender_setVertexList(func_80100A74(rec->unk8, rec->unk6));
                arg2->unk28 = rec->unk5 ? 0 : rec->unkC;
                break;
            case 2:
                func_800DF714(rec->unk10);
                break;
        }
    }
    rec->unk5 = 1;
}

void func_8010DEFC(void)
{
    s32 i;

    for (i = 0; i < 11; i++)
    {
        func_80104148(i)->unk5 = 0;
    }
}

void func_8010DF3C(void)
{
    s32 i;
    Unk80136D88* rec;

    for (i = 0; i < 11; i++)
    {
        rec = func_80104148(i);
        if (rec->unk2 != 0)
        {
            func_8008ADE4(func_80104200(rec->unk2));
        }
    }
}

void func_8010DF98(void)
{
    s32 i;
    Unk80136D88* rec;

    for (i = 0; i < 11; i++)
    {
        rec = func_80104148(i);
        if (rec->unk4 != 0 || rec->unk2 != 0 || rec->unk8 != 0)
        {
            rec->unk4 = 0;
            rec->unk2 = 0;
            rec->unk8 = 0;
        }
        if (rec->unk0 != 0)
        {
            func_800ADFE0(rec->unk0);
            rec->unk0 = 0;
        }
    }
}
