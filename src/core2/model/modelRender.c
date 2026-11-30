#include "core2/model/modelRender.h"
#include "core2/model/volumelist.h"

typedef void (*GeoCmdFunc)(GraphicsBuffers*, GeoCmd*);

typedef struct {
    /* 0x00 */ void (*pre_draw)(void *);
    /* 0x04 */ void *pre_draw_arg;
    /* 0x08 */ void (*post_draw)(void *);
    /* 0x0C */ void *post_draw_arg;
} ModelRenderCallbacks;

typedef struct {
    /* 0x00 */ s32 prim[4];
    /* 0x10 */ s32 env[4];
} ModelRenderColors;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ MtxF unk10;
} ModelRenderTransform;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ LightSet *unk4;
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

void modelRender_geoCmd_CAMERA(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_Unk0(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_SORT(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_BONE(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_LOADDL(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_NOP(GraphicsBuffers *arg0, GeoCmd *arg1);
void modelRender_geoCmd_SKINNING(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_CALL(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_LOADDL2(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_LOD(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_REFPOINT(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_SELECTOR(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_DRAWDIST(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_UnkE(GraphicsBuffers* gfx, GeoCmd* data);
void modelRender_geoCmd_TEXWRAP(GraphicsBuffers* gfx, GeoCmd* data);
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
// D_8012C824
BoneTransformList *modelRenderBoneTransformList;
// Frustum test on the model's sphere enabled.
s32 D_8012C828;
// Draw distance (30000 by default).
f32 D_8012C82C;
// Factor on the LOD draw distance.
f32 D_8012C830;
// Fade near the draw distance.
s32 D_8012C834;
s32 D_8012C838;
// D_8012C83C
s32 modelRenderColorMode;
// D_8012C840
AnimMtxList* modelRenderAnimMtxList;
// D_8012C844
UNKfunc_800DBEB0_ARG0* modelRenderRefPoints;
u8* D_8012C848;
// Selector values (appendage visibility).
// D_8012C850
s32 sGeoSelectors[60];
s32 D_8012C940;
ModelRenderState D_8012C948;
// D_8012C988
ModelRenderColors modelRenderDynColors;
// D_8012C9A8
ModelRenderCallbacks modelRenderCallback;
ModelRenderTransform D_8012C9B8;
ModelRenderVtxMode D_8012CA08;
// D_8012CA18
ModelRenderSecondary sSecondaryModelData;
u8 D_8012CA24[0x4];
// D_8012CA28
s32 modelRenderDepthMode;
u8 D_8012CA2C[0x4];
u8 D_8012CA30[0x8];
s16 D_8012CA38[2];
// The lookat buffer.
ModelRenderLookAt D_8012CA40;
// Matrix used to push a bone.
MtxF D_8012CE58;
// D_8012CE98
f32 modelRenderCameraPosition[3];
// D_8012CEA8
f32 modelRenderCameraRotation[3];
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
// D_8012306C
GeoCmdFunc sGeoCmdList[25] = {
    modelRender_geoCmd_Unk0, modelRender_geoCmd_SORT, modelRender_geoCmd_BONE, modelRender_geoCmd_LOADDL,
    modelRender_geoCmd_NOP, modelRender_geoCmd_SKINNING, modelRender_geoCmd_CALL, modelRender_geoCmd_LOADDL2,
    modelRender_geoCmd_LOD, modelRender_geoCmd_NOP, modelRender_geoCmd_REFPOINT, modelRender_geoCmd_NOP,
    modelRender_geoCmd_SELECTOR, modelRender_geoCmd_DRAWDIST, modelRender_geoCmd_UnkE, modelRender_geoCmd_CAMERA,
    modelRender_geoCmd_TEXWRAP, func_800DD65C, func_800DD728, func_800DC628,
    func_800DC628, func_800DE0D8, func_800DDB38, func_800DE1C4,
    func_800DD998};
GeoCmdFunc D_801230D0[25] = {
    func_800DC740, func_800DCB58, func_800DC628, modelRender_geoCmd_LOADDL,
    modelRender_geoCmd_NOP, func_800DC628, modelRender_geoCmd_CALL, modelRender_geoCmd_LOADDL2,
    func_800DD2E8, modelRender_geoCmd_NOP, func_800DD4AC, modelRender_geoCmd_NOP,
    modelRender_geoCmd_SELECTOR, modelRender_geoCmd_DRAWDIST, func_800DDF14, modelRender_geoCmd_CAMERA,
    modelRender_geoCmd_TEXWRAP, func_800DD65C, func_800DC628, func_800DC628,
    func_800DC628, func_800DC628, func_800DC628, func_800DC628,
    func_800DC628};
GeoCmdFunc D_80123134[25] = {
    func_800DC84C, func_800DCD10, func_800DC628, modelRender_geoCmd_LOADDL,
    modelRender_geoCmd_NOP, func_800DC628, modelRender_geoCmd_CALL, modelRender_geoCmd_LOADDL2,
    func_800DD37C, modelRender_geoCmd_NOP, func_800DD504, modelRender_geoCmd_NOP,
    modelRender_geoCmd_SELECTOR, func_800DDD14, func_800DDFA0, func_800DC628,
    modelRender_geoCmd_TEXWRAP, func_800DD65C, func_800DC628, func_800DC628,
    func_800DC628, func_800DC628, func_800DC628, func_800DC628,
    func_800DC628};
GeoCmdFunc* D_80123198[3] = {sGeoCmdList, D_801230D0, D_80123134};

// Scales a model point by the draw scale.
void func_800DC580(f32 dst[3], f32 src[3]) {
    dst[0] = src[0] * D_8012C948.scale;
    dst[1] = src[1] * D_8012C948.scale;
    dst[2] = src[2] * D_8012C948.scale;
}

// Scales a model point and adds the model position.
void func_800DC5BC(f32 dst[3], f32 src[3]) {
    dst[0] = src[0] * D_8012C948.scale + D_8012C948.unk4[0];
    dst[1] = src[1] * D_8012C948.scale + D_8012C948.unk4[1];
    dst[2] = src[2] * D_8012C948.scale + D_8012C948.unk4[2];
}

// func_800DC61C
void modelRender_geoCmd_NOP(GraphicsBuffers *arg0, GeoCmd *arg1) {
}
// Does nothing; fills the slots a table skips.
void func_800DC628(GraphicsBuffers *arg0, GeoCmd *arg1) {
}

// func_800DC634
void modelRender_geoCmd_Unk0(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd0* cmd = (GeoCmd0*)data;
    f32 transformed_pos[3];

    if (cmd->branch_offset) {
        mlMtx_apply_vec3f_restricted(transformed_pos, cmd->position);
        mlMtx_push_translation(transformed_pos[0], transformed_pos[1], transformed_pos[2]);
        mlMtxRotYaw(modelRenderCameraRotation[1]);
        if (!cmd->do_pitch_rotate) {
            mlMtxRotPitch(modelRenderCameraRotation[0]);
        }
        mlMtxScale(D_8012C948.scale);
        mlMtxTranslate(-cmd->position[0], -cmd->position[1], -cmd->position[2]);
        mlMtxApply(gfx->mtx);
        gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        mlMtxPop();
        gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    }
}

// Unk0 for table 1: scales the point, no matrix.
void func_800DC740(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd0* cmd = (GeoCmd0*)data;
    f32 transformed_pos[3];

    if (cmd->branch_offset) {
        func_800DC580(transformed_pos, cmd->position);
        mlMtx_push_translation(transformed_pos[0], transformed_pos[1], transformed_pos[2]);
        mlMtxRotYaw(modelRenderCameraRotation[1]);
        if (!cmd->do_pitch_rotate) {
            mlMtxRotPitch(modelRenderCameraRotation[0]);
        }
        mlMtxScale(D_8012C948.scale);
        mlMtxTranslate(-cmd->position[0], -cmd->position[1], -cmd->position[2]);
        mlMtxApply(gfx->mtx);
        gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        mlMtxPop();
        gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    }
}

// Unk0 for table 2: scales the point and adds the model position.
void func_800DC84C(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd0* cmd = (GeoCmd0*)data;
    f32 transformed_pos[3];

    if (cmd->branch_offset) {
        func_800DC5BC(transformed_pos, cmd->position);
        mlMtx_push_translation(transformed_pos[0], transformed_pos[1], transformed_pos[2]);
        mlMtxRotYaw(modelRenderCameraRotation[1]);
        if (!cmd->do_pitch_rotate) {
            mlMtxRotPitch(modelRenderCameraRotation[0]);
        }
        mlMtxScale(D_8012C948.scale);
        mlMtxTranslate(-cmd->position[0], -cmd->position[1], -cmd->position[2]);
        mlMtxApply(gfx->mtx);
        gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        mlMtxPop();
        gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    }
}

// func_800DC958
void modelRender_geoCmd_SORT(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSort* cmd = (GeoCmdSort*)data;
    f32 dot_prod;
    GeoCmd* sub;

    if (cmd->flags & 2) {
        func_80019AA0(&D_8012CE58, animMtxList_get(D_8012C948.anim_mtx_list, cmd->anim_mtx_id));
    }
    mlMtx_apply_vec3f_restricted(D_8012CEE0, cmd->point_1);
    mlMtx_apply_vec3f_restricted(D_8012CEF0, cmd->point_2);
    if (cmd->flags & 2) {
        mlMtxPop();
    }
    ml_getdiff_vec3f(D_8012CED0, D_8012CEF0, D_8012CEE0);
    ml_vec3f_subtract(D_8012CEE0, modelRenderCameraPosition);
    dot_prod = D_8012CED0[0] * D_8012CEE0[0] + D_8012CED0[1] * D_8012CEE0[1] + D_8012CED0[2] * D_8012CEE0[2];
    dot_prod = -dot_prod;
    if (cmd->flags & 1) {
        if ((dot_prod >= 0.0f) && cmd->branch_offset_2) {
            sub = (GeoCmd*)((u8*)cmd + cmd->branch_offset_2);
            D_8012CEC8 = dot_prod;
            modelRender_executeGeoCmds(gfx, sub);
        } else {
            D_8012CEC8 = dot_prod;
            if ((dot_prod < 0.0f) && cmd->branch_offset_1) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    } else {
        D_8012CEC8 = dot_prod;
        if (dot_prod >= 0.0f) {
            if (cmd->branch_offset_1) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
            if (cmd->branch_offset_2) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
        } else {
            if (cmd->branch_offset_2) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
            if (cmd->branch_offset_1) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    }
}

// SORT for table 1 (scaled points).
void func_800DCB58(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSort* cmd = (GeoCmdSort*)data;
    f32 dot_prod;
    GeoCmd* sub;

    func_800DC580(D_8012CF10, cmd->point_1);
    func_800DC580(D_8012CF20, cmd->point_2);
    ml_getdiff_vec3f(D_8012CF00, D_8012CF20, D_8012CF10);
    ml_vec3f_subtract(D_8012CF10, modelRenderCameraPosition);
    dot_prod = D_8012CF00[0] * D_8012CF10[0] + D_8012CF00[1] * D_8012CF10[1] + D_8012CF00[2] * D_8012CF10[2];
    dot_prod = -dot_prod;
    if (cmd->flags & 1) {
        if ((dot_prod >= 0.0f) && cmd->branch_offset_2) {
            sub = (GeoCmd*)((u8*)cmd + cmd->branch_offset_2);
            D_8012CEFC = dot_prod;
            modelRender_executeGeoCmds(gfx, sub);
        } else {
            D_8012CEFC = dot_prod;
            if ((dot_prod < 0.0f) && cmd->branch_offset_1) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    } else {
        D_8012CEFC = dot_prod;
        if (dot_prod >= 0.0f) {
            if (cmd->branch_offset_1) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
            if (cmd->branch_offset_2) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
        } else {
            if (cmd->branch_offset_2) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
            if (cmd->branch_offset_1) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    }
}

// SORT for table 2 (scaled and offset points).
void func_800DCD10(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSort* cmd = (GeoCmdSort*)data;
    f32 dot_prod;
    GeoCmd* sub;

    func_800DC5BC(D_8012CF40, cmd->point_1);
    func_800DC5BC(D_8012CF50, cmd->point_2);
    ml_getdiff_vec3f(D_8012CF30, D_8012CF50, D_8012CF40);
    ml_vec3f_subtract(D_8012CF40, modelRenderCameraPosition);
    dot_prod = D_8012CF30[0] * D_8012CF40[0] + D_8012CF30[1] * D_8012CF40[1] + D_8012CF30[2] * D_8012CF40[2];
    dot_prod = -dot_prod;
    if (cmd->flags & 1) {
        if ((dot_prod >= 0.0f) && cmd->branch_offset_2) {
            sub = (GeoCmd*)((u8*)cmd + cmd->branch_offset_2);
            D_8012CF2C = dot_prod;
            modelRender_executeGeoCmds(gfx, sub);
        } else {
            D_8012CF2C = dot_prod;
            if ((dot_prod < 0.0f) && cmd->branch_offset_1) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    } else {
        D_8012CF2C = dot_prod;
        if (dot_prod >= 0.0f) {
            if (cmd->branch_offset_1) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
            if (cmd->branch_offset_2) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
        } else {
            if (cmd->branch_offset_2) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_2));
            }
            if (cmd->branch_offset_1) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset_1));
            }
        }
    }
}

// func_800DCEC8
void modelRender_geoCmd_TEXWRAP(GraphicsBuffers* gfx, GeoCmd* data) {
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

// func_800DCF48
void modelRender_geoCmd_BONE(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdBone* cmd = (GeoCmdBone*)data;
    if (D_8012C948.anim_mtx_list) {
        func_80019AA0(&D_8012CE58, animMtxList_get(D_8012C948.anim_mtx_list, cmd->anim_mtx_id));
        mlMtxApply(gfx->mtx);
        gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }
    if (cmd->branch_offset) {
        modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
    }
    if (D_8012C948.anim_mtx_list) {
        mlMtxPop();
        gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    }
}

// func_800DD024
void modelRender_geoCmd_LOADDL(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdLoadDL* cmd = (GeoCmdLoadDL*)data;
    Gfx* gfx_sub_list;

    gfx_sub_list = &D_8012C948.gfx_list->list[cmd->gfx_index];
    gSPDisplayList(gfx->gfx++, osVirtualToPhysical(gfx_sub_list));
}

// func_800DD07C
void modelRender_geoCmd_SKINNING(GraphicsBuffers* gfx, GeoCmd* data) {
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

// func_800DD19C
void modelRender_geoCmd_CALL(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdCall* cmd = (GeoCmdCall*)data;

    modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
}

// func_800DD1C0
void modelRender_geoCmd_LOADDL2(GraphicsBuffers* gfx, GeoCmd* data) {
    gSPDisplayList(gfx->gfx++, osVirtualToPhysical(&D_8012C948.gfx_list->list[((GeoCmdLoadDL2*)data)->gfx_index]));
}

// func_800DD214
void modelRender_geoCmd_LOD(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdLod* cmd = (GeoCmdLod*)data;
    f32 dist;

    if (cmd->branch_offset) {
        if (D_8012CA38[0] != 0) {
            D_8012CA38[1]++;
            if (D_8012CA38[0] == D_8012CA38[1]) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
            }
        } else {
            mlMtx_apply_vec3f_restricted(D_8012CF60, cmd->position);
            dist = ml_vec3f_distance_sq(D_8012CF60, modelRenderCameraPosition);
            if ((cmd->min * cmd->min < dist) && (dist <= cmd->max * cmd->max)) {
                modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
            }
        }
    }
}

// LOD for table 1 (scaled points).
void func_800DD2E8(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdLod* cmd = (GeoCmdLod*)data;
    f32 dist;

    if (cmd->branch_offset) {
        func_800DC580(D_8012CF70, cmd->position);
        dist = ml_vec3f_distance_sq(D_8012CF70, modelRenderCameraPosition);
        if ((cmd->min * cmd->min < dist) && (dist <= cmd->max * cmd->max)) {
            modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

// LOD for table 2 (scaled and offset points).
void func_800DD37C(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdLod* cmd = (GeoCmdLod*)data;
    f32 dist;

    if (cmd->branch_offset) {
        func_800DC5BC(D_8012CF80, cmd->position);
        dist = ml_vec3f_distance_sq(D_8012CF80, modelRenderCameraPosition);
        if ((cmd->min * cmd->min < dist) && (dist <= cmd->max * cmd->max)) {
            modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

// func_800DD410
void modelRender_geoCmd_REFPOINT(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdRefPoint* cmd = (GeoCmdRefPoint*)data;
    f32 transformed_point[3];

    if (modelRenderRefPoints) {
        if (D_8012C948.anim_mtx_list) {
            func_80019AA0(&D_8012CE58, animMtxList_get(D_8012C948.anim_mtx_list, cmd->anim_mtx_id));
            mlMtx_apply_vec3f_restricted(transformed_point, cmd->point);
            mlMtxPop();
        } else {
            mlMtx_apply_vec3f_restricted(transformed_point, cmd->point);
        }
        func_800DC028(modelRenderRefPoints, cmd->index, transformed_point);
    }
}

// REFPOINT for table 1 (scaled points).
void func_800DD4AC(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdRefPoint* cmd = (GeoCmdRefPoint*)data;
    f32 scaled_point[3];

    if (modelRenderRefPoints) {
        ml_getScaledVec3f(scaled_point, cmd->point, D_8012C948.scale);
        func_800DC028(modelRenderRefPoints, cmd->index, scaled_point);
    }
}

// REFPOINT for table 2 (scaled and offset points).
void func_800DD504(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdRefPoint* cmd = (GeoCmdRefPoint*)data;
    f32 scaled_point[3];

    if (modelRenderRefPoints) {
        ml_getScaledVec3f(scaled_point, cmd->point, D_8012C948.scale);
        ml_vec3f_add(scaled_point, D_8012C948.unk4);
        func_800DC028(modelRenderRefPoints, cmd->index, scaled_point);
    }
}

// func_800DD56C
void modelRender_geoCmd_SELECTOR(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdSelector* cmd = (GeoCmdSelector*)data;
    u8* sub_cmd;
    s32 selection;
    s32 i;
    s32 mask;
    s32* offset;

    selection = sGeoSelectors[cmd->index];

    if (cmd->index == 0)
        return;

    if (selection == 0)
        return;

    if (selection > 0) {
        if (selection <= cmd->branch_offset_count) {
            offset = cmd->branch_offsets;
            sub_cmd = (u8*)cmd;
            sub_cmd += *(s32*)(offset + (selection - 1));
            modelRender_executeGeoCmds(gfx, (GeoCmd*)sub_cmd);
        }
    } else {
        mask = -selection;
        offset = cmd->branch_offsets;
        for (i = 0; i < cmd->branch_offset_count; i++) {
            if (mask & 1) {
                sub_cmd = (u8*)cmd;
                sub_cmd += *offset;
                modelRender_executeGeoCmds(gfx, (GeoCmd*)sub_cmd);
            }
            mask >>= 1;
            offset++;
        }
    }
}

// Geo command 0x11: draws one display sub-list under the current matrix.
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

// Geo command 0x18, the skin seam: sub-list 0 under the bone's matrix, then G_POPMTX to the parent, loads the
// parent-side ring into vertex slots 24-31 and draws the seam. The walker pushes the bone's matrix again after.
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

// func_800DDC28
void modelRender_geoCmd_DRAWDIST(GraphicsBuffers* gfx, GeoCmd* data) {
    f32 scaled_min[3], scaled_max[3];
    s32 i;
    GeoCmdDrawDist* cmd = (GeoCmdDrawDist*)data;

    if (cmd->branch_offset) {
        for (i = 0; i < 3; i++) {
            scaled_min[i] = cmd->min[i] * D_8012C948.scale;
            scaled_max[i] = cmd->max[i] * D_8012C948.scale;
        }
        if (viewport_isBoundingBoxInFrustum(scaled_min, scaled_max)) {
            modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

// DRAWDIST for table 2 (scaled and offset bounds).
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
        if (viewport_isBoundingBoxInFrustum(scaled_min, scaled_max)) {
            modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

// func_800DDDC4
void modelRender_geoCmd_UnkE(GraphicsBuffers* gfx, GeoCmd* data) {
    f32 pos_scaled[3];
    f32 dist_scaled;
    GeoCmdE* cmd = (GeoCmdE*)data;

    if (cmd->anim_mtx_id == -1) {
        ml_vec3s_to_vec3f(pos_scaled, cmd->position);
        ml_vec3f_apply_scale(pos_scaled, D_8012C948.scale);
        dist_scaled = cmd->distance * D_8012C948.scale;
        if (func_800E3E8C(pos_scaled, dist_scaled) && cmd->branch_offset) {
            modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    } else {
        ml_vec3s_to_vec3f(pos_scaled, cmd->position);
        dist_scaled = cmd->distance * D_8012C948.scale;
        if (D_8012C948.anim_mtx_list) {
            func_80019AA0(&D_8012CE58, animMtxList_get(D_8012C948.anim_mtx_list, cmd->anim_mtx_id));
            mlMtx_apply_vec3f(pos_scaled, pos_scaled);
            mlMtxPop();
        } else {
            mlMtx_apply_vec3f(pos_scaled, pos_scaled);
        }
        if (func_800E3E8C(pos_scaled, dist_scaled) && cmd->branch_offset) {
            modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
        }
    }
}

// UnkE for table 1 (scaled points).
void func_800DDF14(GraphicsBuffers* gfx, GeoCmd* data) {
    f32 pos_scaled[3];
    f32 dist_scaled;
    GeoCmdE* cmd = (GeoCmdE*)data;

    ml_vec3s_to_vec3f(pos_scaled, cmd->position);
    ml_vec3f_apply_scale(pos_scaled, D_8012C948.scale);
    dist_scaled = cmd->distance * D_8012C948.scale;
    if (func_800E3E8C(pos_scaled, dist_scaled) && cmd->branch_offset) {
        modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
    }
}

// UnkE for table 2 (scaled and offset points).
void func_800DDFA0(GraphicsBuffers* gfx, GeoCmd* data) {
    f32 pos_scaled[3];
    f32 dist_scaled;
    GeoCmdE* cmd = (GeoCmdE*)data;

    ml_vec3s_to_vec3f(pos_scaled, cmd->position);
    ml_vec3f_apply_scale(pos_scaled, D_8012C948.scale);
    ml_vec3f_add(pos_scaled, D_8012C948.unk4);
    dist_scaled = cmd->distance * D_8012C948.scale;
    if (func_800E3E8C(pos_scaled, dist_scaled) && cmd->branch_offset) {
        modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
    }
}

// func_800DE03C
void modelRender_geoCmd_CAMERA(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmdCamera* cmd = (GeoCmdCamera*)data;
    s32 found;

    found = _dbzone_entrypoint_0(D_8012C948.cameraAreaList, cmd->id_list, cmd->count);
    if ((!found && (cmd->flags & 1)) || (found && (cmd->flags & 2))) {
        if (D_8012C848 != NULL && cmd->unkC) {
            _glzone_entrypoint_3(D_8012C848, cmd->unkC);
        }
        modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)cmd + cmd->branch_offset));
    }
}

void func_800DE0D8(GraphicsBuffers* gfx, GeoCmd* data) {
    GeoCmd15* cmd = (GeoCmd15*)data;
    s32 vtx_index;
    s32 i;

    vtx_index = cmd->unkA;
    if (D_8012CEC4 != NULL) {
        for (i = 0; i < cmd->count; i++) {
            func_80019AA0(&D_8012CE58, animMtxList_get(D_8012C948.anim_mtx_list, cmd->entries[i].anim_mtx_id));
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

// func_800DE2A4
void modelRender_executeGeoCmds(GraphicsBuffers* gfx, GeoCmd* cmd) {
    while (TRUE) {
        D_8012CF8C[cmd->cmd](gfx, cmd);
        if (cmd->next_offset == 0)
            return;
        cmd = (GeoCmd*)((u8*)cmd + cmd->next_offset);
    }
}

// func_800DE318
void modelRender_reset(void) {
    modelRenderBoneTransformList = NULL;
    D_8012C82C = 30000.0f;
    D_8012C828 = TRUE;
    D_8012C830 = 1.0f;
    D_8012C834 = FALSE;
    D_8012C838 = 0;
    modelRenderColorMode = 0;
    modelRenderRefPoints = NULL;
    D_8012C848 = NULL;
    D_8012C948.gfx_list = NULL;
    D_8012C948.anim_mtx_list = NULL;
    D_8012C948.textureList = NULL;
    D_8012C948.animatedTexturesCacheId = 0;
    D_8012C948.vertexList = NULL;
    D_8012C948.cameraAreaList = NULL;
    D_8012C948.unk30 = NULL;
    D_8012C948.unk34 = NULL;
    D_8012C948.unk2C = NULL;
    D_8012C948.unk38 = NULL;
    modelRenderCallback.pre_draw = NULL;
    modelRenderCallback.post_draw = NULL;
    D_8012C9B8.unk0 = 0;
    sSecondaryModelData.unk0 = 0;
    modelRenderDepthMode = 0;
    D_8012CA38[0] = D_8012CA38[1] = 0;
    D_8012CF8C = D_80123198[0];
    modelRender_setAppendageVisibility(1, 1);
    modelRender_setAppendageVisibility(2, 0);
    modelRenderDynColors.prim[0] = modelRenderDynColors.prim[1] = modelRenderDynColors.prim[2] = modelRenderDynColors.prim[3] = 0;
    modelRenderDynColors.env[0] = modelRenderDynColors.env[1] = modelRenderDynColors.env[2] = modelRenderDynColors.env[3] = 0xFF;
}

// modelRender_draw into the current graphics buffers.
ModelBin *func_800DE448(f32* position, f32* arg1, f32 scale, f32* arg3, ModelBin *arg4) {
    return modelRender_draw(graphics_getGraphicsBuffer(), position, arg1, scale, arg3, arg4);
}

// func_800DE498
ModelBin *modelRender_draw(GraphicsBuffers* gfx, f32* position, f32* rotation, f32 scale, f32* arg4, ModelBin* model) {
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
    viewport_getPositionAndRotation(modelRenderCameraPosition, modelRenderCameraRotation);
    if (position != NULL) {
        ml_vec3f_copy(object_position, position);
    } else {
        ml_vec3f_clear(object_position);
    }
    ml_getdiff_vec3f(camera_focus, object_position, modelRenderCameraPosition);
    if ((mlAbsF(camera_focus[0]) > 30000.0f) || (mlAbsF(camera_focus[1]) > 30000.0f) || (mlAbsF(camera_focus[2]) > 30000.0f)) {
        modelRender_reset();
        return NULL;
    }

    if (model != NULL) {
        verts = (D_8012C948.vertexList != NULL) ? D_8012C948.vertexList : (VertexList*)((u8*)model + model->unk10);
        global_norm = verts->global_norm;
        local_norm = verts->local_norm;
    } else {
        global_norm = sSecondaryModelData.unk8;
        local_norm = sSecondaryModelData.unk4;
    }
    distance = ml_vec3f_magnitude(camera_focus);
    if ((4000.0f <= distance) && (D_8012C82C == 30000.0f) && (local_norm * scale * D_8012C830 * 50.0f < D_8012C82C)) {
        D_8012C82C = local_norm * scale * D_8012C830 * 50.0f;
    }
    D_8012C82C *= func_800E42C0();
    if (D_8012C82C <= distance) {
        modelRender_reset();
        return NULL;
    }

    D_8012C940 = (D_8012C828) ? func_800E3E8C(object_position, global_norm * scale) : TRUE;
    if (!D_8012C940) {
        modelRender_reset();
        return NULL;
    }

    if (modelRenderCallback.pre_draw != NULL) {
        modelRenderCallback.pre_draw(modelRenderCallback.pre_draw_arg);
    }
    if (model == NULL) {
        model = asset_load(sSecondaryModelData.unk0);
        if (model == NULL) {
            modelRender_reset();
            return NULL;
        }
    }
    if (D_8012C948.gfx_list == NULL) {
        D_8012C948.gfx_list = (GfxList*)((u8*)model + model->unkC);
    }
    if (D_8012C948.textureList == NULL) {
        D_8012C948.textureList = (ModelRenderTexList*)((u8*)model + model->unk8);
    }
    if (D_8012C948.vertexList == NULL) {
        D_8012C948.vertexList = (VertexList*)((u8*)model + model->unk10);
    }
    D_8012C948.cameraAreaList = (model->unk20 == 0) ? NULL : (DbZone*)((u8*)model + model->unk20);
    if (D_8012C948.unk30 == NULL) {
        D_8012C948.unk30 = (model->unk38 == 0) ? NULL : (s8 (*)[4]) ((u8*)model + model->unk38);
    }

    if (D_8012C834) {
        fade_start = D_8012C82C - 700.0f;
        if (fade_start < distance) {
            alpha = (s32)((1.0f - (distance - fade_start) / 700.0f) * 256.0f);
            modelRenderDynColors.env[3] = (modelRenderDynColors.env[3] * alpha) / 256;
        }
    }

    g = gfx->gfx;
    gSPSegment(g++, 0x01, osVirtualToPhysical(&D_8012C948.vertexList->vertices));
    gSPSegment(g++, 0x02, osVirtualToPhysical(&D_8012C948.textureList->entries[D_8012C948.textureList->count]));

    if (D_8012C948.animatedTexturesCacheId != 0) {
        s32 i;
        s32 texture_offset;

        for (i = 0; i < 7; i++) {
            if (AnimTextureListCache_tryGetTextureOffset(D_8012C948.animatedTexturesCacheId, i, &texture_offset)) {
                gSPSegment(g++, 15 - i, osVirtualToPhysical(&D_8012C948.textureList->entries[D_8012C948.textureList->count][texture_offset]));
            }
        }
    }

    if (modelRenderDynColors.prim[3] != 0 && modelRenderColorMode != 3) {
        modelRenderDynColors.env[3] = modelRenderDynColors.env[3] + (modelRenderDynColors.prim[3] * (0xFF - modelRenderDynColors.env[3])) / 0xFF;
        modelRenderDynColors.prim[3] = 0;
    }
    gDPPipeSync(g++);
    gDPPipelineMode(g++, G_PM_1PRIMITIVE);
    gDPSetCycleType(g++, G_CYC_2CYCLE);
    gDPSetBlendColor(g++, 0x00, 0x00, 0x00, 0x80);
    gDPSetPrimColor(g++, 0, 0, modelRenderDynColors.prim[0], modelRenderDynColors.prim[1], modelRenderDynColors.prim[2], modelRenderDynColors.prim[3]);
    gDPSetEnvColor(g++, modelRenderDynColors.env[0], modelRenderDynColors.env[1], modelRenderDynColors.env[2], modelRenderDynColors.env[3]);

    if (modelRenderDepthMode != 0) {
        gSPSetGeometryMode(g++, G_ZBUFFER);
    } else {
        gSPClearGeometryMode(g++, G_ZBUFFER);
    }

    if (modelRenderDynColors.env[3] == 0xFF) {
        gSPSegment(g++, 0x03, osVirtualToPhysical(D_80122DC8[modelRenderDepthMode * 2]));
    } else {
        gSPSegment(g++, 0x03, osVirtualToPhysical(D_80122DC8[modelRenderDepthMode * 2 + 1]));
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
        if (modelRenderBoneTransformList == NULL) {
            animMtxList_setBoneless(&modelRenderAnimMtxList, modelbin_getSkeleton(model));
        } else {
            animMtxList_setBoned(&modelRenderAnimMtxList, modelbin_getSkeleton(model), modelRenderBoneTransformList);
        }
        D_8012C948.anim_mtx_list = modelRenderAnimMtxList;
    }

    if (D_8012C948.cameraAreaList != NULL) {
        _dbzone_entrypoint_1(D_8012C948.cameraAreaList, modelRenderCameraPosition, scale, object_position);
        if (D_8012C848 != NULL) {
            _glzone_entrypoint_2(D_8012C848);
        }
    }

    if (model->unk28 != 0 && D_8012C948.anim_mtx_list != NULL) {
        D_8012C948.unk34 = (struct DbAnim*)((u8*)model + model->unk28);
        if (D_8012C948.unk30 != NULL && D_8012C838 == 1 && D_8012CA08.unk9 != 2 && D_8012CA08.unk9 != 3) {
            _dbanim_entrypoint_1(D_8012C948.unk34, D_8012C948.vertexList, D_8012C948.anim_mtx_list, D_8012C948.unk30);
        } else {
            _dbanim_entrypoint_0(D_8012C948.unk34, D_8012C948.vertexList, D_8012C948.anim_mtx_list);
        }
    }

    mlMtxIdent();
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
        func_8010EF70(&D_8012C948, 0, 0, modelRenderCameraPosition);
    }
    if (D_8012C838 == 1) {
        if (D_80123030[D_8012CA08.unk9].unk0 != NULL) {
            D_80123030[D_8012CA08.unk9].unk0(&D_8012C948, D_8012CA08.unk0, D_8012CA08.unk4, modelRenderCameraPosition);
        }
        D_8012CEC4 = D_80123030[D_8012CA08.unk9].unk4;
    }

    modelRender_executeGeoCmds(gfx, (GeoCmd*)((u8*)model + model->unk4));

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
    if (modelRenderCallback.post_draw != NULL) {
        modelRenderCallback.post_draw(modelRenderCallback.post_draw_arg);
    }
    if (model->unkA & 4) {
        if (D_8012CA40.cur_lookat >= D_8012CA40.lookat_buffer && D_8012CA40.cur_lookat < D_8012CA40.lookat_buffer_end) {} // Matching: empty guard, needed for the match.
    }
    modelRender_reset();
    return model;
}

// func_800DF324
BoneTransformList *modelRender_getBoneTransformList(void)
{
    return modelRenderBoneTransformList;
}

AnimMtxList** func_800DF330(void) {
    return &modelRenderAnimMtxList;
}

s32 func_800DF33C(s32 arg0) {
    return sGeoSelectors[arg0];
}

s32 func_800DF350(void)
{
    return D_8012C940;
}

// func_800DF35C
void modelRender_free(void) {
    animMtxList_free(modelRenderAnimMtxList);
    modelRenderAnimMtxList = NULL;
    func_8010E390();
}

// func_800DF38C
void modelRender_init(void) {
    modelRender_reset();
    D_8012CA40.cur_lookat = D_8012CA40.lookat_buffer;
    D_8012CA40.lookat_buffer_end = D_8012CA40.cur_lookat + 32;
    ml_vec3f_clear(D_8012CA40.unk408);
    modelRenderAnimMtxList = animMtxList_new();
    func_8010E334();
}

// Clears the selector table (appendage visibility).
void func_800DF3E0(void) {
    s32 i;

    for (i = 0; i < 0x3C; i++) {
        sGeoSelectors[i] = 0;
    }
}

// func_800DF410
void modelRender_setAlpha(s32 arg0) {
    modelRenderDynColors.env[3] = arg0;
}

// func_800DF41C
void modelRender_setBoneTransformList(BoneTransformList *arg0) {
    modelRenderBoneTransformList = arg0;
}

// Sets the draw distance and returns the old one.
f32 func_800DF428(f32 arg0) {
    f32 prev = D_8012C82C;

    D_8012C82C = arg0;
    return prev;
}

// Turns the frustum test on the model's bounding sphere on or off.
void func_800DF440(s32 arg0) {
    D_8012C828 = (arg0 != 0) ? TRUE : FALSE;
}

// Sets the factor on the LOD draw distance.
void func_800DF464(f32 arg0) {
    D_8012C830 = arg0;
}

// Turns on the fade near the draw distance.
void func_800DF470(s32 arg0) {
    D_8012C834 = arg0;
}

// func_800DF47C
void modelRender_setPreDrawCallback(void (*func)(void *), void * arg) {
    modelRenderCallback.pre_draw = func;
    modelRenderCallback.pre_draw_arg = arg;
}

// func_800DF490
void modelRender_setPostDrawCallback(void (*func)(void *), void * arg) {
    modelRenderCallback.post_draw = func;
    modelRenderCallback.post_draw_arg = arg;
}

// func_800DF4A4
void modelRender_setDisplayList(GfxList* arg0) {
    D_8012C948.gfx_list = arg0;
}

// Selects geo command table 0 (matrix), 1 (map models) or 2 (positioned, unrotated).
void func_800DF4B0(s32 arg0) {
    D_8012CF8C = D_80123198[arg0];
}

// Sets an extra pitch, yaw and roll for the next draw.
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

// func_800DF580
void modelRender_setPrimAndEnvColors(s32 arg0[4], s32 arg1[4]) {
    modelRenderColorMode = 1;

    modelRenderDynColors.env[0] = arg0[0];
    modelRenderDynColors.env[1] = arg0[1];
    modelRenderDynColors.env[2] = arg0[2];
    modelRenderDynColors.env[3] = arg0[3];

    modelRenderDynColors.prim[0] = arg1[0];
    modelRenderDynColors.prim[1] = arg1[1];
    modelRenderDynColors.prim[2] = arg1[2];
    modelRenderDynColors.prim[3] = arg1[3];
}

// func_800DF5D8
void modelRender_setEnvColor(s32 r, s32 g, s32 b, s32 a) {
    modelRenderColorMode = 2;

    modelRenderDynColors.env[0] = (0xFF < r) ? 0xFF : r;
    modelRenderDynColors.env[1] = (0xFF < g) ? 0xFF : g;
    modelRenderDynColors.env[2] = (0xFF < b) ? 0xFF : b;
    modelRender_setAlpha(a);
}

void func_800DF660(s32 arg0, s32 arg1, LightSet *arg2, s32 arg3) {
    if (arg1 == 0 && arg2 == NULL) {
        D_8012C838 = 0;
        return;
    }
    D_8012C838 = 1;
    D_8012CA08.unk0 = arg1;
    D_8012CA08.unk4 = arg2;
    D_8012CA08.unk9 = arg0;
    modelRender_setAlpha(arg3);
}

void func_800DF6BC(s32 arg0, s32 arg1) {
    modelRenderColorMode = 3;
    modelRenderDynColors.prim[0] = modelRenderDynColors.prim[1] = modelRenderDynColors.prim[2] = modelRenderDynColors.prim[3] = (0xFF < arg0) ? 0xFF : arg0;
    modelRender_setAlpha(arg1);
}

void func_800DF714(Mtx *arg0) {
    D_8012C948.unk38 = arg0;
}

void func_800DF720(GlPackVtx *arg0) {
    D_8012C948.unk2C = arg0;
}

// Sets the animation matrix list for the next draw.
void func_800DF72C(AnimMtxList *arg0) {
    D_8012C948.anim_mtx_list = arg0;
}

// func_800DF738
void modelRender_setRefPoints(UNKfunc_800DBEB0_ARG0 *arg0) {
    modelRenderRefPoints = arg0;
}

// func_800DF744
void modelRender_setAppendageVisibility(s32 arg0, s32 arg1) {
    sGeoSelectors[arg0] = arg1;
}

void func_800DF758(s32* arg0) {
    s32 i;

    for (i = 1; i < 0x3C; i++) {
        sGeoSelectors[i] = arg0[i];
    }
}

// Runs every selector branch whose bit is set in the mask.
void func_800DF7C4(s32 arg0, s32 arg1) {
    sGeoSelectors[arg0] = -arg1;
}

// func_800DF7DC
void modelRender_setTextureList(DbTexList *arg0) {
    D_8012C948.textureList = (ModelRenderTexList*)arg0;
}

// func_800DF7E8
void modelRender_setAnimatedTexturesCacheId(u8 arg0) {
    D_8012C948.animatedTexturesCacheId = arg0;
}

// func_800DF7F8
void modelRender_setSecondaryModel(s32 arg0, f32 arg1, f32 arg2) {
    sSecondaryModelData.unk0 = arg0;
    sSecondaryModelData.unk4 = arg1;
    sSecondaryModelData.unk8 = arg2;
}

// func_800DF818
void modelRender_setVertexList(VertexList *arg0) {
    D_8012C948.vertexList = arg0;
}

void func_800DF824(void* arg0) {
    D_8012C948.unk30 = arg0;
}

// func_800DF830
void modelRender_setDepthMode(s32 arg0) {
    modelRenderDepthMode = arg0;
}

void func_800DF83C(void* arg0) {
    D_8012C848 = arg0;
}

void func_800DF848(void* arg0, void* arg1) {
    modelRenderDepthMode = 4;
    D_80122DC8[modelRenderDepthMode * 2] = arg0;
    D_80122DC8[modelRenderDepthMode * 2 + 1] = arg1;
}

// func_800DF874
void modelRender_defrag(void) {
    if (modelRenderAnimMtxList != NULL) {
        modelRenderAnimMtxList = animMtxList_defrag(modelRenderAnimMtxList);
    }
    func_8010E358();
}

VertexList *func_800DF8B4(ModelRenderState *arg0) {
    return arg0->vertexList;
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

// func_800DF944
ModelBin *modelRender_drawOnScreen(GraphicsBuffers* gfx, f32* coords, f32 arg2, f32 scale, f32* arg4, s32 arg5, ModelBin *model) {
    f32 position[3];
    f32 rotation[3];
    f32 sp2C[3];

    viewport_setRenderOrthoMatrix(gfx, arg5);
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
    modelRender_setDepthMode(0);
    func_800DF440(0);
    model = modelRender_draw(gfx, position, rotation, 4.0f * scale, sp2C, model);
    func_800E4640(&gfx->gfx);
    return model;
}
