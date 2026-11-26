#include "core2/1EB5E70.h"
#include "core2/1E8A670.h"

typedef void (*GeoCmdFunc)(GraphicsBuffers*, GeoCmd*);

typedef struct {
    /* 0x00 */ void (*pre_draw)(void *);
    /* 0x04 */ void *pre_draw_arg;
    /* 0x08 */ void (*post_draw)(void *);
    /* 0x0C */ void *post_draw_arg;
} ModelRenderCallbacks;

typedef struct {
    /* 0x00 */ s32 unk0[4];
    /* 0x10 */ s32 unk10[4];
} ModelRenderColors;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ MtxF unk10;
} ModelRenderTransform;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Unk800B3310 *unk4;
    /* 0x08 */ u8 pad8[1];
    /* 0x09 */ u8 unk9;
} ModelRenderVtxMode;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
} ModelRenderSecondary;

typedef struct {
    /* 0x000 */ LookAt lookat_buffer[32];
    /* 0x400 */ LookAt* cur_lookat;
    /* 0x404 */ LookAt* lookat_buffer_end;
    /* 0x408 */ f32 unk408[3];
} ModelRenderLookAt;

typedef struct {
    /* 0x00 */ void (*unk0)(ModelRenderState*, s32, void*, f32[3]);
    /* 0x04 */ void (*unk4)(MtxF*, s32*, s32);
    /* 0x08 */ void (*unk8)(void);
} VtxModeEntry;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 branch_offset;
    /* 0x0A */ s16 do_pitch_rotate;
    /* 0x0C */ f32 position[3];
} GeoCmd0;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ f32 point_1[3];
    /* 0x14 */ f32 point_2[3];
    /* 0x20 */ s8 anim_mtx_id;
    /* 0x21 */ u8 flags;
    /* 0x22 */ s16 branch_offset_1;
    /* 0x24 */ s32 branch_offset_2;
} GeoCmdSort;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ u8 branch_offset;
    /* 0x09 */ s8 anim_mtx_id;
} GeoCmdBone;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 gfx_index;
} GeoCmdLoadDL;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 gfx_index[];
} GeoCmdSkinning;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s32 branch_offset;
} GeoCmdCall;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 pad8;
    /* 0x0A */ s16 gfx_index;
} GeoCmdLoadDL2;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ f32 max;
    /* 0x0C */ f32 min;
    /* 0x10 */ f32 position[3];
    /* 0x1C */ s32 branch_offset;
} GeoCmdLod;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 index;
    /* 0x0A */ s16 anim_mtx_id;
    /* 0x0C */ f32 point[3];
} GeoCmdRefPoint;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 branch_offset_count;
    /* 0x0A */ s16 index;
    /* 0x0C */ s32 branch_offsets[];
} GeoCmdSelector;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 min[3];
    /* 0x0E */ s16 max[3];
    /* 0x14 */ s16 branch_offset;
} GeoCmdDrawDist;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 position[3];
    /* 0x0E */ s16 distance;
    /* 0x10 */ s16 branch_offset;
    /* 0x12 */ s16 anim_mtx_id;
} GeoCmdE;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 branch_offset;
    /* 0x0A */ u8 count;
    /* 0x0B */ u8 flags;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 id_list[];
} GeoCmdCamera;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s32 mode;
} GeoCmdTexWrap;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 gfx_index;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} GeoCmd11;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 gfx_index[6];
    /* 0x14 */ s16 unk14[6];
    /* 0x20 */ s16 unk20[6];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
} GeoCmd12;

typedef struct {
    /* 0x00 */ s16 anim_mtx_id;
    /* 0x02 */ s16 unk2;
} GeoCmd15Entry;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 count;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ GeoCmd15Entry entries[];
} GeoCmd15;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} GeoCmd17;


extern void func_8010EECC(ModelRenderState *, s32, void *, f32 *);
extern void func_8010F950(ModelRenderState *, s32, void *, f32 *);
extern void _trangler_entrypoint_0(ModelRenderState *, s32, void *, f32 *);

void func_800DE03C(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DC634(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DC958(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DCF48(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD024(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DC61C(GraphicsBuffers *arg0, GeoCmd *arg1);
void func_800DD07C(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD19C(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD1C0(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD214(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD410(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD56C(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DDC28(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DDDC4(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DCEC8(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD65C(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD728(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DC628(GraphicsBuffers *arg0, GeoCmd *arg1);
void func_800DE0D8(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DDB38(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DE1C4(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD998(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DC740(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DCB58(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD2E8(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD4AC(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DDF14(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DC84C(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DCD10(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD37C(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DD504(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DDD14(GraphicsBuffers* gfx, GeoCmd* data);
void func_800DDFA0(GraphicsBuffers* gfx, GeoCmd* data);

Gfx* D_8012C820;
BoneTransformList *D_8012C824;
s32 D_8012C828;
f32 D_8012C82C;
f32 D_8012C830;
s32 D_8012C834;
s32 D_8012C838;
s32 D_8012C83C;
AnimMtxList* D_8012C840;
UNKfunc_800DBEB0_ARG0* D_8012C844;
u8* D_8012C848;
s32 D_8012C850[60];
s32 D_8012C940;
ModelRenderState D_8012C948;
ModelRenderColors D_8012C988;
ModelRenderCallbacks D_8012C9A8;
ModelRenderTransform D_8012C9B8;
ModelRenderVtxMode D_8012CA08;
ModelRenderSecondary D_8012CA18;
u8 D_8012CA24[0x4];
s32 D_8012CA28;
u8 D_8012CA2C[0x4];
u8 D_8012CA30[0x8];
s16 D_8012CA38[2];
ModelRenderLookAt D_8012CA40;
MtxF D_8012CE58;
f32 D_8012CE98[3];
f32 D_8012CEA8[3];
f32 D_8012CEB8[3];
void (*D_8012CEC4)(MtxF*, s32*, s32);
f32 D_8012CEC8;
f32 D_8012CED0[3];
f32 D_8012CEE0[3];
f32 D_8012CEF0[3];
f32 D_8012CEFC;
f32 D_8012CF00[3];
f32 D_8012CF10[3];
f32 D_8012CF20[3];
f32 D_8012CF2C;
f32 D_8012CF30[3];
f32 D_8012CF40[3];
f32 D_8012CF50[3];
f32 D_8012CF60[3];
f32 D_8012CF70[3];
f32 D_8012CF80[3];
GeoCmdFunc* D_8012CF8C;

Gfx D_8011B9B0[464] = {
    {{0xE200001C, 0xF0A4000}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC192048}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xF0A4000}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC192048}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xCB024000}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8112048}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xCB024000}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8112048}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC1843C8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
};
Gfx D_8011C830[464] = {
    {{0xE200001C, 0xF0A4030}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC192078}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xF0A4010}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC192058}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xCB024030}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8112078}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xCB024010}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8112058}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC1843D8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
};
Gfx D_8011D6B0[464] = {
    {{0xE200001C, 0xF0A4010}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC192058}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xF0A4010}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC192058}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xCB024010}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8112058}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xCB024010}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8112058}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC1843D8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
};
Gfx D_8011E530[464] = {
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104240}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041C8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC1843C8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
};
Gfx D_8011F3B0[464] = {
    {{0xE200001C, 0xC184270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104270}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041F8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC1843D8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
};
Gfx D_80120230[464] = {
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC1841D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104250}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC81041D8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC1843D8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
};
Gfx D_801210B0[464] = {
    {{0xE200001C, 0xC192E10}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC192D58}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC192E10}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC192D58}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8112E10}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8112D58}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8112E10}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8112D58}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC1843D8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
};
Gfx D_80121F30[464] = {
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC1843D8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC184E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC184DD8}}, {{0xDF000000, 0}}, {{0xE200001C, 0xC8104E50}}, {{0xDF000000, 0}},
    {{0xE200001C, 0xC8104DD8}}, {{0xDF000000, 0}},
};
Gfx D_80122DB0[3] = {{{0xE7000000, 0}}, {{0xE3000F00, 0}}, {{0xDF000000, 0}}};
Gfx *D_80122DC8[10] = {D_8011B9B0, D_8011E530, D_8011C830, D_8011F3B0, D_8011D6B0,
    D_80120230, D_801210B0, D_80121F30, D_8011B9B0, D_8011E530};
Gfx D_80122DF0[24] = {{{0xF5101000, 0x2014050}}, {{0xF2000000, 0x207C07C}}, {{0xF5101100, 0x3010441}},
    {{0xF2000000, 0x303C03C}}, {{0xF5101104, 0x400C832}}, {{0xF2000000, 0x401C01C}},
    {{0xF5101106, 0x5008C23}}, {{0xF2000000, 0x500C00C}}, {{0xF5101107, 0x6005014}},
    {{0xF2000000, 0x6004004}}, {{0xE3000D01, 0}}, {{0xE3000F00, 0x10000}}, {{0xDF000000,
    0}}, {{0xF5101000, 0x2000000}}, {{0xF2000000, 0x207C07C}}, {{0xF5101100, 0x3000401}},
    {{0xF2000000, 0x303C03C}}, {{0xF5101104, 0x4000802}}, {{0xF2000000, 0x401C01C}},
    {{0xF5101106, 0x5000C03}}, {{0xF2000000, 0x500C00C}}, {{0xF5101107, 0x6001004}},
    {{0xF2000000, 0x6004004}}, {{0xDF000000, 0}}};
Gfx D_80122EB0[24] = {{{0xF5480800, 0x2014050}}, {{0xF2000000, 0x207C07C}}, {{0xF5480880, 0x3010441}},
    {{0xF2000000, 0x303C03C}}, {{0xF5480882, 0x400C832}}, {{0xF2000000, 0x401C01C}},
    {{0xF54808A2, 0x5008C23}}, {{0xF2000000, 0x500C00C}}, {{0xF54808B2, 0x6005014}},
    {{0xF2000000, 0x6004004}}, {{0xE3000D01, 0}}, {{0xE3000F00, 0x10000}}, {{0xDF000000,
    0}}, {{0xF5480800, 0x2000000}}, {{0xF2000000, 0x207C07C}}, {{0xF5480880, 0x3000401}},
    {{0xF2000000, 0x303C03C}}, {{0xF5480882, 0x4000802}}, {{0xF2000000, 0x401C01C}},
    {{0xF54808A2, 0x5000C03}}, {{0xF2000000, 0x500C00C}}, {{0xF54808B2, 0x6001004}},
    {{0xF2000000, 0x6004004}}, {{0xDF000000, 0}}};
Gfx D_80122F70[24] = {{{0xF5400400, 0x2014050}}, {{0xF2000000, 0x207C07C}}, {{0xF5400440, 0x3010441}},
    {{0xF2000000, 0x303C03C}}, {{0xF5400441, 0x400C832}}, {{0xF2000000, 0x401C01C}},
    {{0xF5400451, 0x5008C23}}, {{0xF2000000, 0x500C00C}}, {{0xF5400459, 0x6005014}},
    {{0xF2000000, 0x6004004}}, {{0xE3000D01, 0}}, {{0xE3000F00, 0x10000}}, {{0xDF000000,
    0}}, {{0xF5400400, 0x2000000}}, {{0xF2000000, 0x207C07C}}, {{0xF5400440, 0x3000401}},
    {{0xF2000000, 0x303C03C}}, {{0xF5400441, 0x4000802}}, {{0xF2000000, 0x401C01C}},
    {{0xF5400451, 0x5000C03}}, {{0xF2000000, 0x500C00C}}, {{0xF5400459, 0x6001004}},
    {{0xF2000000, 0x6004004}}, {{0xDF000000, 0}}};
VtxModeEntry D_80123030[5] = {
    {func_8010EF70, func_8010F070, func_8010F270},
    {(void (*)(ModelRenderState *, s32, void *, f32 *)) func_8010E2C4, func_8010E4C4, func_8010E7F4},
    {func_8010EECC, NULL, NULL},
    {func_8010F950, NULL, NULL},
    {_trangler_entrypoint_0, NULL, NULL},
};
GeoCmdFunc D_8012306C[25] = {
    func_800DC634, func_800DC958, func_800DCF48, func_800DD024,
    func_800DC61C, func_800DD07C, func_800DD19C, func_800DD1C0,
    func_800DD214, func_800DC61C, func_800DD410, func_800DC61C,
    func_800DD56C, func_800DDC28, func_800DDDC4, func_800DE03C,
    func_800DCEC8, func_800DD65C, func_800DD728, func_800DC628,
    func_800DC628, func_800DE0D8, func_800DDB38, func_800DE1C4,
    func_800DD998};
GeoCmdFunc D_801230D0[25] = {
    func_800DC740, func_800DCB58, func_800DC628, func_800DD024,
    func_800DC61C, func_800DC628, func_800DD19C, func_800DD1C0,
    func_800DD2E8, func_800DC61C, func_800DD4AC, func_800DC61C,
    func_800DD56C, func_800DDC28, func_800DDF14, func_800DE03C,
    func_800DCEC8, func_800DD65C, func_800DC628, func_800DC628,
    func_800DC628, func_800DC628, func_800DC628, func_800DC628,
    func_800DC628};
GeoCmdFunc D_80123134[25] = {
    func_800DC84C, func_800DCD10, func_800DC628, func_800DD024,
    func_800DC61C, func_800DC628, func_800DD19C, func_800DD1C0,
    func_800DD37C, func_800DC61C, func_800DD504, func_800DC61C,
    func_800DD56C, func_800DDD14, func_800DDFA0, func_800DC628,
    func_800DCEC8, func_800DD65C, func_800DC628, func_800DC628,
    func_800DC628, func_800DC628, func_800DC628, func_800DC628,
    func_800DC628};
GeoCmdFunc* D_80123198[3] = {D_8012306C, D_801230D0, D_80123134};

void func_800DC580(f32 dst[3], f32 src[3]) {
    dst[0] = src[0] * D_8012C948.scale;
    dst[1] = src[1] * D_8012C948.scale;
    dst[2] = src[2] * D_8012C948.scale;
}

void func_800DC5BC(f32 dst[3], f32 src[3]) {
    dst[0] = src[0] * D_8012C948.scale + D_8012C948.unk4[0];
    dst[1] = src[1] * D_8012C948.scale + D_8012C948.unk4[1];
    dst[2] = src[2] * D_8012C948.scale + D_8012C948.unk4[2];
}

void func_800DC61C(GraphicsBuffers *arg0, GeoCmd *arg1) {
}
void func_800DC628(GraphicsBuffers *arg0, GeoCmd *arg1) {
}

void func_800DC634(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd0* cmd = (GeoCmd0*)data;
    f32 transformed_pos[3];

    if (cmd->branch_offset) {
        mlMtx_apply_vec3f_restricted(transformed_pos, cmd->position);
        mlMtx_push_translation(transformed_pos[0], transformed_pos[1], transformed_pos[2]);
        mlMtxRotYaw(D_8012CEA8[1]);
        if (!cmd->do_pitch_rotate) {
            mlMtxRotPitch(D_8012CEA8[0]);
        }
        mlMtxScale(D_8012C948.scale);
        mlMtxTranslate(-cmd->position[0], -cmd->position[1], -cmd->position[2]);
        mlMtxApply(gfx->mtx);
        gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        mlMtxPop();
        gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    }
}

void func_800DC740(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd0* cmd = (GeoCmd0*)data;
    f32 transformed_pos[3];

    if (cmd->branch_offset) {
        func_800DC580(transformed_pos, cmd->position);
        mlMtx_push_translation(transformed_pos[0], transformed_pos[1], transformed_pos[2]);
        mlMtxRotYaw(D_8012CEA8[1]);
        if (!cmd->do_pitch_rotate) {
            mlMtxRotPitch(D_8012CEA8[0]);
        }
        mlMtxScale(D_8012C948.scale);
        mlMtxTranslate(-cmd->position[0], -cmd->position[1], -cmd->position[2]);
        mlMtxApply(gfx->mtx);
        gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        mlMtxPop();
        gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    }
}

void func_800DC84C(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd0* cmd = (GeoCmd0*)data;
    f32 transformed_pos[3];

    if (cmd->branch_offset) {
        func_800DC5BC(transformed_pos, cmd->position);
        mlMtx_push_translation(transformed_pos[0], transformed_pos[1], transformed_pos[2]);
        mlMtxRotYaw(D_8012CEA8[1]);
        if (!cmd->do_pitch_rotate) {
            mlMtxRotPitch(D_8012CEA8[0]);
        }
        mlMtxScale(D_8012C948.scale);
        mlMtxTranslate(-cmd->position[0], -cmd->position[1], -cmd->position[2]);
        mlMtxApply(gfx->mtx);
        gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        mlMtxPop();
        gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    }
}

void func_800DC958(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSort* cmd = (GeoCmdSort*)data;
    f32 dot_prod;
    GeoCmd* sub;

    if (cmd->flags & 2) {
        func_80019AA0(&D_8012CE58, func_800ADE2C(D_8012C948.anim_mtx_list, cmd->anim_mtx_id));
    }
    mlMtx_apply_vec3f_restricted(D_8012CEE0, cmd->point_1);
    mlMtx_apply_vec3f_restricted(D_8012CEF0, cmd->point_2);
    if (cmd->flags & 2) {
        mlMtxPop();
    }
    ml_getdiff_vec3f(D_8012CED0, D_8012CEF0, D_8012CEE0);
    ml_vec3f_subtract(D_8012CEE0, D_8012CE98);
    dot_prod = D_8012CED0[0] * D_8012CEE0[0] + D_8012CED0[1] * D_8012CEE0[1] + D_8012CED0[2] * D_8012CEE0[2];
    dot_prod = -dot_prod;
    if (cmd->flags & 1) {
        if ((dot_prod >= 0.0f) && cmd->branch_offset_2) {
            sub = (GeoCmd*)((u8*)cmd + cmd->branch_offset_2);
            D_8012CEC8 = dot_prod;
            func_800DE2A4(gfx, sub);
        } else {
            D_8012CEC8 = dot_prod;
            if ((dot_prod < 0.0f) && cmd->branch_offset_1) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    } else {
        D_8012CEC8 = dot_prod;
        if (dot_prod >= 0.0f) {
            if (cmd->branch_offset_1) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
            if (cmd->branch_offset_2) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
        } else {
            if (cmd->branch_offset_2) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
            if (cmd->branch_offset_1) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    }
}

void func_800DCB58(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSort* cmd = (GeoCmdSort*)data;
    f32 dot_prod;
    GeoCmd* sub;

    func_800DC580(D_8012CF10, cmd->point_1);
    func_800DC580(D_8012CF20, cmd->point_2);
    ml_getdiff_vec3f(D_8012CF00, D_8012CF20, D_8012CF10);
    ml_vec3f_subtract(D_8012CF10, D_8012CE98);
    dot_prod = D_8012CF00[0] * D_8012CF10[0] + D_8012CF00[1] * D_8012CF10[1] + D_8012CF00[2] * D_8012CF10[2];
    dot_prod = -dot_prod;
    if (cmd->flags & 1) {
        if ((dot_prod >= 0.0f) && cmd->branch_offset_2) {
            sub = (GeoCmd*)((u8*)cmd + cmd->branch_offset_2);
            D_8012CEFC = dot_prod;
            func_800DE2A4(gfx, sub);
        } else {
            D_8012CEFC = dot_prod;
            if ((dot_prod < 0.0f) && cmd->branch_offset_1) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    } else {
        D_8012CEFC = dot_prod;
        if (dot_prod >= 0.0f) {
            if (cmd->branch_offset_1) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
            if (cmd->branch_offset_2) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
        } else {
            if (cmd->branch_offset_2) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
            if (cmd->branch_offset_1) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    }
}

void func_800DCD10(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSort* cmd = (GeoCmdSort*)data;
    f32 dot_prod;
    GeoCmd* sub;

    func_800DC5BC(D_8012CF40, cmd->point_1);
    func_800DC5BC(D_8012CF50, cmd->point_2);
    ml_getdiff_vec3f(D_8012CF30, D_8012CF50, D_8012CF40);
    ml_vec3f_subtract(D_8012CF40, D_8012CE98);
    dot_prod = D_8012CF30[0] * D_8012CF40[0] + D_8012CF30[1] * D_8012CF40[1] + D_8012CF30[2] * D_8012CF40[2];
    dot_prod = -dot_prod;
    if (cmd->flags & 1) {
        if ((dot_prod >= 0.0f) && cmd->branch_offset_2) {
            sub = (GeoCmd*)((u8*)cmd + cmd->branch_offset_2);
            D_8012CF2C = dot_prod;
            func_800DE2A4(gfx, sub);
        } else {
            D_8012CF2C = dot_prod;
            if ((dot_prod < 0.0f) && cmd->branch_offset_1) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    } else {
        D_8012CF2C = dot_prod;
        if (dot_prod >= 0.0f) {
            if (cmd->branch_offset_1) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
            if (cmd->branch_offset_2) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
        } else {
            if (cmd->branch_offset_2) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
            if (cmd->branch_offset_1) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    }
}

void func_800DCEC8(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdTexWrap* cmd = (GeoCmdTexWrap*)data;

    switch (cmd->mode) {
        case 1:
            gSPDisplayList(gfx->gfx++, OS_K0_TO_PHYSICAL(D_8012C820 + 13));
            break;
        case 2:
            gSPDisplayList(gfx->gfx++, OS_K0_TO_PHYSICAL(D_8012C820));
            break;
    }
}

void func_800DCF48(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdBone* cmd = (GeoCmdBone*)data;
    if (D_8012C948.anim_mtx_list) {
        func_80019AA0(&D_8012CE58, func_800ADE2C(D_8012C948.anim_mtx_list, cmd->anim_mtx_id));
        mlMtxApply(gfx->mtx);
        gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }
    if (cmd->branch_offset) {
        func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
    }
    if (D_8012C948.anim_mtx_list) {
        mlMtxPop();
        gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    }
}

void func_800DD024(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdLoadDL* cmd = (GeoCmdLoadDL*)data;
    Gfx* gfx_sub_list;

    gfx_sub_list = &D_8012C948.gfx_list->list[cmd->gfx_index];
    gSPDisplayList(gfx->gfx++, osVirtualToPhysical(gfx_sub_list));
}

void func_800DD07C(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSkinning* cmd = (GeoCmdSkinning*)data;
    s32 i;
    Gfx* g;

    g = gfx->gfx;
    gSPDisplayList(g++, osVirtualToPhysical(D_8012C948.gfx_list->list + cmd->gfx_index[0]));
    mlMtxApply(gfx->mtx);
    for (i = 1; cmd->gfx_index[i] != 0; i++) {
        gSPMatrix(g++, gfx->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(g++, osVirtualToPhysical(D_8012C948.gfx_list->list + cmd->gfx_index[i]));
    }
    gfx->gfx = g;
    gfx->mtx++;
}

void func_800DD19C(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdCall* cmd = (GeoCmdCall*)data;

    func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
}

void func_800DD1C0(GraphicsBuffers* gfx, GeoCmd* data) {
    gSPDisplayList(gfx->gfx++, osVirtualToPhysical(&D_8012C948.gfx_list->list[((GeoCmdLoadDL2*)data)->gfx_index]));
}

void func_800DD214(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdLod* cmd = (GeoCmdLod*)data;
    f32 dist;

    if (cmd->branch_offset) {
        if (D_8012CA38[0] != 0) {
            D_8012CA38[1]++;
            if (D_8012CA38[0] == D_8012CA38[1]) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
            }
        } else {
            mlMtx_apply_vec3f_restricted(D_8012CF60, cmd->position);
            dist = ml_vec3f_distance_sq(D_8012CF60, D_8012CE98);
            if ((cmd->min * cmd->min < dist) && (dist <= cmd->max * cmd->max)) {
                func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
            }
        }
    }
}

void func_800DD2E8(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdLod* cmd = (GeoCmdLod*)data;
    f32 dist;

    if (cmd->branch_offset) {
        func_800DC580(D_8012CF70, cmd->position);
        dist = ml_vec3f_distance_sq(D_8012CF70, D_8012CE98);
        if ((cmd->min * cmd->min < dist) && (dist <= cmd->max * cmd->max)) {
            func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

void func_800DD37C(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdLod* cmd = (GeoCmdLod*)data;
    f32 dist;

    if (cmd->branch_offset) {
        func_800DC5BC(D_8012CF80, cmd->position);
        dist = ml_vec3f_distance_sq(D_8012CF80, D_8012CE98);
        if ((cmd->min * cmd->min < dist) && (dist <= cmd->max * cmd->max)) {
            func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

void func_800DD410(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdRefPoint* cmd = (GeoCmdRefPoint*)data;
    f32 transformed_point[3];

    if (D_8012C844) {
        if (D_8012C948.anim_mtx_list) {
            func_80019AA0(&D_8012CE58, func_800ADE2C(D_8012C948.anim_mtx_list, cmd->anim_mtx_id));
            mlMtx_apply_vec3f_restricted(transformed_point, cmd->point);
            mlMtxPop();
        } else {
            mlMtx_apply_vec3f_restricted(transformed_point, cmd->point);
        }
        func_800DC028(D_8012C844, cmd->index, transformed_point);
    }
}

void func_800DD4AC(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdRefPoint* cmd = (GeoCmdRefPoint*)data;
    f32 scaled_point[3];

    if (D_8012C844) {
        ml_getScaledVec3f(scaled_point, cmd->point, D_8012C948.scale);
        func_800DC028(D_8012C844, cmd->index, scaled_point);
    }
}

void func_800DD504(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdRefPoint* cmd = (GeoCmdRefPoint*)data;
    f32 scaled_point[3];

    if (D_8012C844) {
        ml_getScaledVec3f(scaled_point, cmd->point, D_8012C948.scale);
        ml_vec3f_add(scaled_point, D_8012C948.unk4);
        func_800DC028(D_8012C844, cmd->index, scaled_point);
    }
}

void func_800DD56C(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSelector* cmd = (GeoCmdSelector*)data;
    u8* sub_cmd;
    s32 selection;
    s32 i;
    s32 mask;
    s32* offset;

    selection = D_8012C850[cmd->index];

    if (cmd->index == 0)
        return;

    if (selection == 0)
        return;

    if (selection > 0) {
        if (selection <= cmd->branch_offset_count) {
            offset = cmd->branch_offsets;
            sub_cmd = (u8*)cmd;
            sub_cmd += *(s32*)(offset + (selection - 1));
            func_800DE2A4(gfx, (GeoCmd*)sub_cmd);
        }
    } else {
        mask = -selection;
        offset = cmd->branch_offsets;
        for (i = 0; i < cmd->branch_offset_count; i++) {
            if (mask & 1) {
                sub_cmd = (u8*)cmd;
                sub_cmd += *offset;
                func_800DE2A4(gfx, (GeoCmd*)sub_cmd);
            }
            mask >>= 1;
            offset++;
        }
    }
}

void func_800DD65C(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd11* cmd = (GeoCmd11*)data;
    s32 vtx_index;
    MtxF* mtx;
    Gfx* gfx_sub_list;
    s32 index;

    vtx_index = cmd->unkA;
    mtx = mlMtx_get_stack_pointer();
    if (cmd->unkE != 0) {
        index = vtx_index;
        if (cmd->unkE & 1) {
            func_8010F070(mtx, &index, cmd->unkC);
        }
    }
    if (D_8012CEC4 != NULL) {
        D_8012CEC4(mtx, &vtx_index, cmd->unkC);
    }
    gfx_sub_list = &D_8012C948.gfx_list->list[cmd->gfx_index];
    gSPDisplayList(gfx->gfx++, osVirtualToPhysical(gfx_sub_list));
}

void func_800DD728(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd12* cmd = (GeoCmd12*)data;
    s32 i;
    s32 vtx_index;
    s32 index;
    MtxF* mtx;
    MtxF* prev_mtx;

    index = vtx_index = cmd->unk2C;
    mtx = mlMtx_get_stack_pointer();
    prev_mtx = func_80018BB4();
    mlMtxApply(gfx->mtx);
    if (cmd->unk2E != 0 && (cmd->unk2E & 1)) {
        if (cmd->unk20[0] != 0) {
            func_8010F070(mtx, &index, cmd->unk20[0]);
        }
        if (cmd->unk14[0] != 0) {
            func_8010F070(prev_mtx, &index, cmd->unk14[0]);
        }
    }
    if (D_8012CEC4 != NULL) {
        if (cmd->unk20[0] != 0) {
            D_8012CEC4(mtx, &vtx_index, cmd->unk20[0]);
        }
        if (cmd->unk14[0] != 0) {
            D_8012CEC4(prev_mtx, &vtx_index, cmd->unk14[0]);
        }
    }
    gSPDisplayList(gfx->gfx++, osVirtualToPhysical(D_8012C948.gfx_list->list + cmd->gfx_index[0]));
    for (i = 1; cmd->gfx_index[i] != 0; i++) {
        if (cmd->unk2E != 0 && (cmd->unk2E & 1)) {
            if (cmd->unk20[i] != 0) {
                func_8010F070(mtx, &index, cmd->unk20[i]);
            }
            if (cmd->unk14[i] != 0) {
                func_8010F070(prev_mtx, &index, cmd->unk14[i]);
            }
        }
        if (D_8012CEC4 != NULL) {
            if (cmd->unk20[i] != 0) {
                D_8012CEC4(mtx, &vtx_index, cmd->unk20[i]);
            }
            if (cmd->unk14[i] != 0) {
                D_8012CEC4(prev_mtx, &vtx_index, cmd->unk14[i]);
            }
        }
        gSPMatrix(gfx->gfx++, gfx->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(gfx->gfx++, osVirtualToPhysical(D_8012C948.gfx_list->list + cmd->gfx_index[i]));
    }
    gfx->mtx++;
}

void func_800DD998(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd12* cmd = (GeoCmd12*)data;
    s32 i;
    s32 vtx_index;
    s32 index;
    MtxF* mtx;
    MtxF* prev_mtx;

    index = vtx_index = cmd->unk2C;
    mtx = mlMtx_get_stack_pointer();
    prev_mtx = func_80018BB4();
    mlMtxApply(gfx->mtx);
    i = 0;
    do {
        if (cmd->unk2E != 0 && (cmd->unk2E & 1)) {
            if (cmd->unk20[i] != 0) {
                func_8010F070(mtx, &index, cmd->unk20[i]);
            }
            if (cmd->unk14[i] != 0) {
                func_8010F070(prev_mtx, &index, cmd->unk14[i]);
            }
        }
        if (D_8012CEC4 != NULL) {
            if (cmd->unk20[i] != 0) {
                D_8012CEC4(mtx, &vtx_index, cmd->unk20[i]);
            }
            if (cmd->unk14[i] != 0) {
                D_8012CEC4(prev_mtx, &vtx_index, cmd->unk14[i]);
            }
        }
        gSPDisplayList(gfx->gfx++, osVirtualToPhysical(D_8012C948.gfx_list->list + cmd->gfx_index[i]));
        gSPMatrix(gfx->gfx++, gfx->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        i++;
    } while (cmd->gfx_index[i] != 0);
    gfx->mtx++;
}

void func_800DDB38(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSkinning* cmd = (GeoCmdSkinning*)data;
    s32 i;

    mlMtxApply(gfx->mtx);
    i = 0;
    do {
        gSPDisplayList(gfx->gfx++, osVirtualToPhysical(D_8012C948.gfx_list->list + cmd->gfx_index[i]));
        gSPMatrix(gfx->gfx++, gfx->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        i++;
    } while (cmd->gfx_index[i] != 0);
    gfx->mtx++;
}

void func_800DDC28(GraphicsBuffers* gfx, GeoCmd* data) {
    f32 scaled_min[3], scaled_max[3];
    s32 i;
    GeoCmdDrawDist* cmd = (GeoCmdDrawDist*)data;

    if (cmd->branch_offset) {
        for (i = 0; i < 3; i++) {
            scaled_min[i] = cmd->min[i] * D_8012C948.scale;
            scaled_max[i] = cmd->max[i] * D_8012C948.scale;
        }
        if (func_800E3D0C(scaled_min, scaled_max)) {
            func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

void func_800DDD14(GraphicsBuffers* gfx, GeoCmd* data) {
    f32 scaled_min[3], scaled_max[3];
    GeoCmdDrawDist* cmd = (GeoCmdDrawDist*)data;

    if (cmd->branch_offset) {
        ml_vec3s_to_vec3f(scaled_min, cmd->min);
        ml_vec3s_to_vec3f(scaled_max, cmd->max);
        ml_vec3f_apply_scale(scaled_min, D_8012C948.scale);
        ml_vec3f_apply_scale(scaled_max, D_8012C948.scale);
        ml_vec3f_add(scaled_min, D_8012C948.unk4);
        ml_vec3f_add(scaled_max, D_8012C948.unk4);
        if (func_800E3D0C(scaled_min, scaled_max)) {
            func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

void func_800DDDC4(GraphicsBuffers* gfx, GeoCmd* data) {
    f32 pos_scaled[3];
    f32 dist_scaled;
    GeoCmdE* cmd = (GeoCmdE*)data;

    if (cmd->anim_mtx_id == -1) {
        ml_vec3s_to_vec3f(pos_scaled, cmd->position);
        ml_vec3f_apply_scale(pos_scaled, D_8012C948.scale);
        dist_scaled = cmd->distance * D_8012C948.scale;
        if (func_800E3E8C(pos_scaled, dist_scaled) && cmd->branch_offset) {
            func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    } else {
        ml_vec3s_to_vec3f(pos_scaled, cmd->position);
        dist_scaled = cmd->distance * D_8012C948.scale;
        if (D_8012C948.anim_mtx_list) {
            func_80019AA0(&D_8012CE58, func_800ADE2C(D_8012C948.anim_mtx_list, cmd->anim_mtx_id));
            func_80019224(pos_scaled, pos_scaled);
            mlMtxPop();
        } else {
            func_80019224(pos_scaled, pos_scaled);
        }
        if (func_800E3E8C(pos_scaled, dist_scaled) && cmd->branch_offset) {
            func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

void func_800DDF14(GraphicsBuffers* gfx, GeoCmd* data) {
    f32 pos_scaled[3];
    f32 dist_scaled;
    GeoCmdE* cmd = (GeoCmdE*)data;

    ml_vec3s_to_vec3f(pos_scaled, cmd->position);
    ml_vec3f_apply_scale(pos_scaled, D_8012C948.scale);
    dist_scaled = cmd->distance * D_8012C948.scale;
    if (func_800E3E8C(pos_scaled, dist_scaled) && cmd->branch_offset) {
        func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
    }
}

void func_800DDFA0(GraphicsBuffers* gfx, GeoCmd* data) {
    f32 pos_scaled[3];
    f32 dist_scaled;
    GeoCmdE* cmd = (GeoCmdE*)data;

    ml_vec3s_to_vec3f(pos_scaled, cmd->position);
    ml_vec3f_apply_scale(pos_scaled, D_8012C948.scale);
    ml_vec3f_add(pos_scaled, D_8012C948.unk4);
    dist_scaled = cmd->distance * D_8012C948.scale;
    if (func_800E3E8C(pos_scaled, dist_scaled) && cmd->branch_offset) {
        func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
    }
}

void func_800DE03C(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdCamera* cmd = (GeoCmdCamera*)data;
    s32 found;

    found = _dbzone_entrypoint_0(D_8012C948.unk28, cmd->id_list, cmd->count);
    if ((!found && (cmd->flags & 1)) || (found && (cmd->flags & 2))) {
        if (D_8012C848 != NULL && cmd->unkC) {
            _glzone_entrypoint_3(D_8012C848, cmd->unkC);
        }
        func_800DE2A4(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
    }
}

void func_800DE0D8(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd15* cmd = (GeoCmd15*)data;
    s32 vtx_index;
    s32 i;

    vtx_index = cmd->unkA;
    if (D_8012CEC4 != NULL) {
        for (i = 0; i < cmd->count; i++) {
            func_80019AA0(&D_8012CE58, func_800ADE2C(D_8012C948.anim_mtx_list, cmd->entries[i].anim_mtx_id));
            D_8012CEC4(mlMtx_get_stack_pointer(), &vtx_index, cmd->entries[i].unk2);
            mlMtxPop();
        }
    }
}

void func_800DE1C4(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd17* cmd = (GeoCmd17*)data;
    s32 vtx_index;
    MtxF* mtx;
    MtxF* prev_mtx;
    s32 index;

    vtx_index = cmd->unk8;
    mtx = mlMtx_get_stack_pointer();
    prev_mtx = func_80018BB4();
    if (cmd->unkE != 0) {
        index = vtx_index;
        if (cmd->unkE & 1) {
            if (cmd->unkA != 0) {
                func_8010F070(mtx, &index, cmd->unkA);
            }
            if (cmd->unkC != 0) {
                func_8010F070(prev_mtx, &index, cmd->unkC);
            }
        }
    }
    if (D_8012CEC4 != NULL) {
        if (cmd->unkA != 0) {
            D_8012CEC4(mtx, &vtx_index, cmd->unkA);
        }
        if (cmd->unkC != 0) {
            D_8012CEC4(prev_mtx, &vtx_index, cmd->unkC);
        }
    }
}

void func_800DE2A4(GraphicsBuffers* gfx, GeoCmd* cmd) {
    while (TRUE) {
        D_8012CF8C[cmd->cmd](gfx, cmd);
        if (cmd->next_offset == 0)
            return;
        cmd = (GeoCmd*)((u8*)cmd + cmd->next_offset);
    }
}

void func_800DE318(void) {
    D_8012C824 = NULL;
    D_8012C82C = 30000.0f;
    D_8012C828 = TRUE;
    D_8012C830 = 1.0f;
    D_8012C834 = FALSE;
    D_8012C838 = 0;
    D_8012C83C = 0;
    D_8012C844 = NULL;
    D_8012C848 = NULL;
    D_8012C948.gfx_list = NULL;
    D_8012C948.anim_mtx_list = NULL;
    D_8012C948.unk14 = NULL;
    D_8012C948.unk24 = 0;
    D_8012C948.unk1C = NULL;
    D_8012C948.unk28 = NULL;
    D_8012C948.unk30 = NULL;
    D_8012C948.unk34 = NULL;
    D_8012C948.unk2C = NULL;
    D_8012C948.unk38 = NULL;
    D_8012C9A8.pre_draw = NULL;
    D_8012C9A8.post_draw = NULL;
    D_8012C9B8.unk0 = 0;
    D_8012CA18.unk0 = 0;
    D_8012CA28 = 0;
    D_8012CA38[0] = D_8012CA38[1] = 0;
    D_8012CF8C = D_80123198[0];
    func_800DF744(1, 1);
    func_800DF744(2, 0);
    D_8012C988.unk0[0] = D_8012C988.unk0[1] = D_8012C988.unk0[2] = D_8012C988.unk0[3] = 0;
    D_8012C988.unk10[0] = D_8012C988.unk10[1] = D_8012C988.unk10[2] = D_8012C988.unk10[3] = 0xFF;
}

// modelRender_draw?
ModelBin *func_800DE448(f32* position, f32* arg1, f32 scale, f32* arg3, ModelBin *arg4) {
    return func_800DE498(graphics_getGraphicsBuffer(), position, arg1, scale, arg3, arg4);
}

// the real modelRender_draw?
ModelBin *func_800DE498(GraphicsBuffers* gfx, f32* position, f32* rotation, f32 scale, f32* arg4, ModelBin* model) {
    f32 camera_focus[3];
    f32 object_position[3];
    f32 distance;
    f32 local_norm;
    f32 global_norm;
    VertexList* verts;
    Gfx* g;
    f32 fade_start;
    s32 alpha;
    s32 pad[2];

    D_8012C940 = 0;
    func_800E39A8(D_8012CE98, D_8012CEA8);
    if (position != NULL) {
        ml_vec3f_copy(object_position, position);
    } else {
        ml_vec3f_clear(object_position);
    }
    ml_getdiff_vec3f(camera_focus, object_position, D_8012CE98);
    if ((mlAbsF(camera_focus[0]) > 30000.0f) || (mlAbsF(camera_focus[1]) > 30000.0f) || (mlAbsF(camera_focus[2]) > 30000.0f)) {
        func_800DE318();
        return NULL;
    }

    if (model != NULL) {
        verts = (D_8012C948.unk1C != NULL) ? D_8012C948.unk1C : (VertexList*)((u8*)model + model->unk10);
        global_norm = verts->global_norm;
        local_norm = verts->local_norm;
    } else {
        global_norm = D_8012CA18.unk8;
        local_norm = D_8012CA18.unk4;
    }
    distance = ml_vec3f_magnitude(camera_focus);
    if ((4000.0f <= distance) && (D_8012C82C == 30000.0f) && (local_norm * scale * D_8012C830 * 50.0f < D_8012C82C)) {
        D_8012C82C = local_norm * scale * D_8012C830 * 50.0f;
    }
    D_8012C82C *= func_800E42C0();
    if (D_8012C82C <= distance) {
        func_800DE318();
        return NULL;
    }

    D_8012C940 = (D_8012C828) ? func_800E3E8C(object_position, global_norm * scale) : TRUE;
    if (!D_8012C940) {
        func_800DE318();
        return NULL;
    }

    if (D_8012C9A8.pre_draw != NULL) {
        D_8012C9A8.pre_draw(D_8012C9A8.pre_draw_arg);
    }
    if (model == NULL) {
        model = asset_load(D_8012CA18.unk0);
        if (model == NULL) {
            func_800DE318();
            return NULL;
        }
    }
    if (D_8012C948.gfx_list == NULL) {
        D_8012C948.gfx_list = (GfxList*)((u8*)model + model->unkC);
    }
    if (D_8012C948.unk14 == NULL) {
        D_8012C948.unk14 = (ModelRenderTexList*)((u8*)model + model->unk8);
    }
    if (D_8012C948.unk1C == NULL) {
        D_8012C948.unk1C = (VertexList*)((u8*)model + model->unk10);
    }
    D_8012C948.unk28 = (model->unk20 == 0) ? NULL : (DbZone*)((u8*)model + model->unk20);
    if (D_8012C948.unk30 == NULL) {
        D_8012C948.unk30 = (model->unk38 == 0) ? NULL : (s8 (*)[4]) ((u8*)model + model->unk38);
    }

    if (D_8012C834) {
        fade_start = D_8012C82C - 700.0f;
        if (fade_start < distance) {
            alpha = (s32)((1.0f - (distance - fade_start) / 700.0f) * 256.0f);
            D_8012C988.unk10[3] = (D_8012C988.unk10[3] * alpha) / 256;
        }
    }

    g = gfx->gfx;
    gSPSegment(g++, 0x01, osVirtualToPhysical(&D_8012C948.unk1C->vertices));
    gSPSegment(g++, 0x02, osVirtualToPhysical(&D_8012C948.unk14->entries[D_8012C948.unk14->count]));

    if (D_8012C948.unk24 != 0) {
        s32 i;
        s32 texture_offset;

        for (i = 0; i < 7; i++) {
            if (func_800DB9FC(D_8012C948.unk24, i, &texture_offset)) {
                gSPSegment(g++, 15 - i, osVirtualToPhysical(&D_8012C948.unk14->entries[D_8012C948.unk14->count][texture_offset]));
            }
        }
    }

    if (D_8012C988.unk0[3] != 0 && D_8012C83C != 3) {
        D_8012C988.unk10[3] = D_8012C988.unk10[3] + (D_8012C988.unk0[3] * (0xFF - D_8012C988.unk10[3])) / 0xFF;
        D_8012C988.unk0[3] = 0;
    }
    gDPPipeSync(g++);
    gDPPipelineMode(g++, G_PM_1PRIMITIVE);
    gDPSetCycleType(g++, G_CYC_2CYCLE);
    gDPSetBlendColor(g++, 0x00, 0x00, 0x00, 0x80);
    gDPSetPrimColor(g++, 0, 0, D_8012C988.unk0[0], D_8012C988.unk0[1], D_8012C988.unk0[2], D_8012C988.unk0[3]);
    gDPSetEnvColor(g++, D_8012C988.unk10[0], D_8012C988.unk10[1], D_8012C988.unk10[2], D_8012C988.unk10[3]);

    if (D_8012CA28 != 0) {
        gSPSetGeometryMode(g++, G_ZBUFFER);
    } else {
        gSPClearGeometryMode(g++, G_ZBUFFER);
    }

    if (D_8012C988.unk10[3] == 0xFF) {
        gSPSegment(g++, 0x03, osVirtualToPhysical(D_80122DC8[D_8012CA28 * 2]));
    } else {
        gSPSegment(g++, 0x03, osVirtualToPhysical(D_80122DC8[D_8012CA28 * 2 + 1]));
    }

    if (model->unkA & 2) {
        D_8012C820 = D_80122DF0;
    } else if (model->unkA & 0x80) {
        D_8012C820 = D_80122EB0;
    } else if (model->unkA & 0x100) {
        D_8012C820 = D_80122F70;
    } else {
        D_8012C820 = NULL;
    }
    if (D_8012C820 != NULL) {
        gSPDisplayList(g++, OS_K0_TO_PHYSICAL(D_8012C820));
    }

    if (model->unkA & 4) {
        if (0.0f == camera_focus[2]) {
            camera_focus[2] = -0.1f;
        }
        func_80013C80(gfx->mtx, D_8012CA40.cur_lookat,
            D_8012CA40.unk408[0], D_8012CA40.unk408[1], D_8012CA40.unk408[2],
            camera_focus[0], camera_focus[1], camera_focus[2],
            0.0f, 1.0f, 0.0f);
        gSPLookAt(g++, D_8012CA40.cur_lookat);
        osWritebackDCache(D_8012CA40.cur_lookat, sizeof(LookAt));
        if (++D_8012CA40.cur_lookat == D_8012CA40.lookat_buffer_end) {
            D_8012CA40.cur_lookat = D_8012CA40.lookat_buffer;
        }
    }

    if (model->unkA & 0x20) {
        func_800D2C54(&g);
    }

    if (D_8012C948.anim_mtx_list != NULL && model->unk18 == 0) {
        D_8012C948.anim_mtx_list = NULL;
    } else if (D_8012C948.anim_mtx_list == NULL && model->unk18 != 0) {
        if (D_8012C824 == NULL) {
            func_800ADCD0(&D_8012C840, func_800B27E0(model));
        } else {
            func_800AE160(&D_8012C840, func_800B27E0(model), D_8012C824);
        }
        D_8012C948.anim_mtx_list = D_8012C840;
    }

    if (D_8012C948.unk28 != NULL) {
        _dbzone_entrypoint_1(D_8012C948.unk28, D_8012CE98, scale, object_position);
        if (D_8012C848 != NULL) {
            _glzone_entrypoint_2(D_8012C848);
        }
    }

    if (model->unk28 != 0 && D_8012C948.anim_mtx_list != NULL) {
        D_8012C948.unk34 = (struct DbAnim*)((u8*)model + model->unk28);
        if (D_8012C948.unk30 != NULL && D_8012C838 == 1 && D_8012CA08.unk9 != 2 && D_8012CA08.unk9 != 3) {
            _dbanim_entrypoint_1(D_8012C948.unk34, D_8012C948.unk1C, D_8012C948.anim_mtx_list, D_8012C948.unk30);
        } else {
            _dbanim_entrypoint_0(D_8012C948.unk34, D_8012C948.unk1C, D_8012C948.anim_mtx_list);
        }
    }

    func_80019CD4();
    func_80019750(object_position, rotation, scale, arg4);
    switch (D_8012C9B8.unk0) {
        case 1:
            mlMtxRotatePYR(D_8012C9B8.unk4[0], D_8012C9B8.unk4[1], D_8012C9B8.unk4[2]);
            break;
        case 2:
            mlMtxScale_xyz(D_8012C9B8.unk4[0], D_8012C9B8.unk4[1], D_8012C9B8.unk4[2]);
            break;
        case 3:
            func_80018C50(&D_8012C9B8.unk10);
            break;
    }
    mlMtxGet(&D_8012CE58);
    mlMtxApply(gfx->mtx);

    if (model->unkA & 0x40) {
        gSPMatrix(g++, OS_K0_TO_PHYSICAL(gfx->mtx++), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
        if (D_8012C948.unk38 == NULL) {
            Mtx* mtx = gfx->mtx;

            func_800AE598(D_8012C948.anim_mtx_list, &gfx->mtx);
            D_8012C948.unk38 = mtx + 1;
        }
        gSPSegment(g++, 0x05, osVirtualToPhysical(D_8012C948.unk38));
        if (D_8012C820 != NULL) {
            gSPSegment(g++, 0x06, osVirtualToPhysical(D_8012C820));
        }
    } else {
        gSPMatrix(g++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }

    D_8012C948.unk4 = object_position;
    D_8012C948.unk8 = rotation;
    D_8012C948.scale = scale;
    D_8012C948.unkC = arg4;
    if (D_8012C9B8.unk0 == 1) {
        D_8012C948.unk10 = D_8012C9B8.unk4;
    } else {
        D_8012C948.unk10 = NULL;
    }
    if (rotation != NULL) {
        ml_vec3f_copy(D_8012CEB8, rotation);
    } else {
        ml_vec3f_clear(D_8012CEB8);
    }
    gfx->gfx = g;

    if (model->unkA & 0x10) {
        func_8010EF70(&D_8012C948, 0, 0, D_8012CE98);
    }
    if (D_8012C838 == 1) {
        if (D_80123030[D_8012CA08.unk9].unk0 != NULL) {
            D_80123030[D_8012CA08.unk9].unk0(&D_8012C948, D_8012CA08.unk0, D_8012CA08.unk4, D_8012CE98);
        }
        D_8012CEC4 = D_80123030[D_8012CA08.unk9].unk4;
    }

    func_800DE2A4(gfx, (GeoCmd*)((u8*)model + model->unk4));

    if (model->unkA & 0x40) {
        func_800E4640(&gfx->gfx);
    } else {
        gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    }
    if (model->unkA & 0x182) {
        gSPDisplayList(gfx->gfx++, OS_K0_TO_PHYSICAL(D_80122DB0));
    }
    if (D_8012C838 == 1) {
        if (D_80123030[D_8012CA08.unk9].unk8 != NULL) {
            D_80123030[D_8012CA08.unk9].unk8();
        }
        D_8012CEC4 = NULL;
    }
    if (model->unkA & 0x10) {
        func_8010F270();
    }
    if (D_8012C9A8.post_draw != NULL) {
        D_8012C9A8.post_draw(D_8012C9A8.post_draw_arg);
    }
    if (model->unkA & 4) {
        if (D_8012CA40.cur_lookat >= D_8012CA40.lookat_buffer && D_8012CA40.cur_lookat < D_8012CA40.lookat_buffer_end) {} // Matching: empty guard, needed for the match.
    }
    func_800DE318();
    return model;
}

BoneTransformList *func_800DF324(void)
{
    return D_8012C824;
}

AnimMtxList** func_800DF330(void) {
    return &D_8012C840;
}

s32 func_800DF33C(s32 arg0) {
    return D_8012C850[arg0];
}

s32 func_800DF350(void)
{
    return D_8012C940;
}

void func_800DF35C(void) {
    func_800ADF5C(D_8012C840);
    D_8012C840 = NULL;
    func_8010E390();
}

void func_800DF38C(void) {
    func_800DE318();
    D_8012CA40.cur_lookat = D_8012CA40.lookat_buffer;
    D_8012CA40.lookat_buffer_end = D_8012CA40.cur_lookat + 32;
    ml_vec3f_clear(D_8012CA40.unk408);
    D_8012C840 = func_800ADF98();
    func_8010E334();
}

void func_800DF3E0(void) {
    s32 i;

    for (i = 0; i < 0x3C; i++) {
        D_8012C850[i] = 0;
    }
}

void func_800DF410(s32 arg0) {
    D_8012C988.unk10[3] = arg0;
}

void func_800DF41C(BoneTransformList *arg0) {
    D_8012C824 = arg0;
}

f32 func_800DF428(f32 arg0) {
    f32 prev = D_8012C82C;

    D_8012C82C = arg0;
    return prev;
}

void func_800DF440(s32 arg0) {
    D_8012C828 = (arg0 != 0) ? TRUE : FALSE;
}

void func_800DF464(f32 arg0) {
    D_8012C830 = arg0;
}

void func_800DF470(s32 arg0) {
    D_8012C834 = arg0;
}

void func_800DF47C(void (*func)(void *), void * arg) {
    D_8012C9A8.pre_draw = func;
    D_8012C9A8.pre_draw_arg = arg;
}

void func_800DF490(void (*func)(void *), void * arg) {
    D_8012C9A8.post_draw = func;
    D_8012C9A8.post_draw_arg = arg;
}

void func_800DF4A4(GfxList* arg0) {
    D_8012C948.gfx_list = arg0;
}

void func_800DF4B0(s32 arg0) {
    D_8012CF8C = D_80123198[arg0];
}

void func_800DF4CC(f32* arg0) {
    D_8012C9B8.unk0 = 1;
    ml_vec3f_copy(D_8012C9B8.unk4, arg0);
}

void func_800DF500(f32 x, f32 y, f32 z) {
    D_8012C9B8.unk0 = 2;
    ml_vec3f_assign_value(D_8012C9B8.unk4, x, y, z);
}

void func_800DF540(MtxF* arg0) {
    D_8012C9B8.unk0 = 3;
    func_800F293C(&D_8012C9B8.unk10, arg0);
}

void func_800DF574(s32 arg0) {
    D_8012CA38[0] = arg0;
}

void func_800DF580(s32 arg0[4], s32 arg1[4]) {
    D_8012C83C = 1;

    D_8012C988.unk10[0] = arg0[0];
    D_8012C988.unk10[1] = arg0[1];
    D_8012C988.unk10[2] = arg0[2];
    D_8012C988.unk10[3] = arg0[3];

    D_8012C988.unk0[0] = arg1[0];
    D_8012C988.unk0[1] = arg1[1];
    D_8012C988.unk0[2] = arg1[2];
    D_8012C988.unk0[3] = arg1[3];
}

void func_800DF5D8(s32 r, s32 g, s32 b, s32 a) {
    D_8012C83C = 2;

    D_8012C988.unk10[0] = (0xFF < r) ? 0xFF : r;
    D_8012C988.unk10[1] = (0xFF < g) ? 0xFF : g;
    D_8012C988.unk10[2] = (0xFF < b) ? 0xFF : b;
    func_800DF410(a);
}

void func_800DF660(s32 arg0, s32 arg1, Unk800B3310 *arg2, s32 arg3) {
    if (arg1 == 0 && arg2 == NULL) {
        D_8012C838 = 0;
        return;
    }
    D_8012C838 = 1;
    D_8012CA08.unk0 = arg1;
    D_8012CA08.unk4 = arg2;
    D_8012CA08.unk9 = arg0;
    func_800DF410(arg3);
}

void func_800DF6BC(s32 arg0, s32 arg1) {
    D_8012C83C = 3;
    D_8012C988.unk0[0] = D_8012C988.unk0[1] = D_8012C988.unk0[2] = D_8012C988.unk0[3] = (0xFF < arg0) ? 0xFF : arg0;
    func_800DF410(arg1);
}

void func_800DF714(Mtx *arg0) {
    D_8012C948.unk38 = arg0;
}

void func_800DF720(GlPackVtx *arg0) {
    D_8012C948.unk2C = arg0;
}

void func_800DF72C(AnimMtxList *arg0) {
    D_8012C948.anim_mtx_list = arg0;
}

void func_800DF738(UNKfunc_800DBEB0_ARG0 *arg0) {
    D_8012C844 = arg0;
}

void func_800DF744(s32 arg0, s32 arg1) {
    D_8012C850[arg0] = arg1;
}

void func_800DF758(s32* arg0) {
    s32 i;

    for (i = 1; i < 0x3C; i++) {
        D_8012C850[i] = arg0[i];
    }
}

void func_800DF7C4(s32 arg0, s32 arg1) {
    D_8012C850[arg0] = -arg1;
}

void func_800DF7DC(DbTexList *arg0) {
    D_8012C948.unk14 = (ModelRenderTexList*)arg0;
}

void func_800DF7E8(u8 arg0) {
    D_8012C948.unk24 = arg0;
}

void func_800DF7F8(s32 arg0, f32 arg1, f32 arg2) {
    D_8012CA18.unk0 = arg0;
    D_8012CA18.unk4 = arg1;
    D_8012CA18.unk8 = arg2;
}

void func_800DF818(VertexList *arg0) {
    D_8012C948.unk1C = arg0;
}

void func_800DF824(void* arg0) {
    D_8012C948.unk30 = arg0;
}

void func_800DF830(s32 arg0) {
    D_8012CA28 = arg0;
}

void func_800DF83C(void* arg0) {
    D_8012C848 = arg0;
}

void func_800DF848(void* arg0, void* arg1) {
    D_8012CA28 = 4;
    D_80122DC8[D_8012CA28 * 2] = arg0;
    D_80122DC8[D_8012CA28 * 2 + 1] = arg1;
}

void func_800DF874(void) {
    if (D_8012C840 != NULL) {
        D_8012C840 = func_800AE5F0(D_8012C840);
    }
    func_8010E358();
}

VertexList *func_800DF8B4(ModelRenderState *arg0) {
    return arg0->unk1C;
}

GlPackVtx *func_800DF8BC(ModelRenderState *arg0) {
    return arg0->unk2C;
}

f32 func_800DF8C4(ModelRenderState *arg0) {
    return arg0->scale;
}

void *func_800DF8CC(ModelRenderState *arg0) {
    return arg0->unk30;
}

int func_800DF8D4(ModelRenderState *state) {

    return state->anim_mtx_list != NULL && state->unk34 == NULL;
}

f32* func_800DF8F8(ModelRenderState *arg0) {
    return arg0->unk4;
}

void func_800DF900(ModelRenderState *state) {

    mlMtx_push_translation(0.0f, 0.0f, 0.0f);
    mlMtxInverseTranslateRotatePYRScaleRevTranslate(state->unk4, state->unk8, state->scale, state->unkC);
}

ModelBin *func_800DF944(GraphicsBuffers* gfx, f32* coords, f32 arg2, f32 scale, f32* arg4, s32 arg5, ModelBin *model) {
    f32 position[3];
    f32 rotation[3];
    f32 sp2C[3];

    func_800E42F0(gfx, arg5);
    if (coords != NULL) {
        ml_vec3f_assign_value(position, coords[0] * 4.0f - 608.0f, 456.0f - coords[1] * 4.0f, -10.0f);
    } else {
        ml_vec3f_assign_value(position, 0.0f, 0.0f, -10.0f);
    }
    if (arg5 && widescreen_enabled) {
        position[0] *= func_800A8AF0(func_800A89F8()) / 1.3333334f;
    }
    ml_vec3f_assign_value(rotation, 0.0f, 0.0f, arg2);
    if (arg4 != NULL) {
        ml_vec3f_assign_value(sp2C, arg4[0], arg4[1], 0.0f);
    } else {
        ml_vec3f_clear(sp2C);
    }
    func_800DF830(0);
    func_800DF440(0);
    model = func_800DE498(gfx, position, rotation, 4.0f * scale, sp2C, model);
    func_800E4640(&gfx->gfx);
    return model;
}
