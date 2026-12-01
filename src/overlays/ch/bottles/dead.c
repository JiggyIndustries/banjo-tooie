#include "ch/bottles/dead.h"

void func_80800034_chbottlesdead(Actor* arg0);
void func_80800054_chbottlesdead(Actor* arg0, GraphicsBuffers *arg1);
void func_80800000_chbottlesdead(Actor* arg0);

ActorAnimation D_808000B0_chbottlesdead[2] = {{0.0f, 0, 0}, {2.0f, ASSET_460_ANIM_CS_CHARRED_BOTTLES_IDLE, 132}};
ActorData D_808000C0_chbottlesdead = {MARKER_158_GENERIC, PROP_4BC_BOTTLES_DEAD, ASSET_8C3_MODEL_CS_CHARRED_BOTTLES, 1, D_808000B0_chbottlesdead, func_80800034_chbottlesdead, func_80105834,
    func_80800054_chbottlesdead, 0x12C, 0, 9.333333f, FLAG_03B_KING_JINGALING_REVIVED, 0, {{0, 0}}, NULL, NULL,
    0, 0, func_80800000_chbottlesdead, actor_new, {{-32768, 13318}}, NULL, NULL};

void func_80800000_chbottlesdead(Actor* arg0) 
{
    func_80102FDC(arg0, arg0->scale * 0.15f);
}
void func_80800034_chbottlesdead(Actor* arg0)
{
    func_8010C964(arg0);
}

void func_80800054_chbottlesdead(Actor* arg0, GraphicsBuffers *arg1) 
{
    modelRender_setAppendageVisibility(3, 0);
    actor_draw(arg0, arg1);
}

ActorData* chbottlesdead_entrypoint_0(void)
{
    return &D_808000C0_chbottlesdead;
}
