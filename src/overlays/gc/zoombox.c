// Zoombox: the dialog text box with a character portrait. Types out up to 8 strings with mouth
// animation and voice blips, handles input, slide and fade, line wrapping, and draws it all.
#include "gc/zoombox.h"
#include "gc/zoomboxdata.h"

#define ZB_LIM(z) ((z)->unk1E4_5 ? 0xAA : 0xFF)
extern void _gczoomboxdata_entrypoint_4(s32, s32, s16 *, s16 *, f32 *);
extern u8 _gczoomboxdata_entrypoint_3(s32);
extern f32 _suexpression_entrypoint_0(u8);
extern void graphics_setSimpleTextColors(s32, s32, s32);
extern void graphics_setSimpleTextAlpha(s32);
extern void graphics_setSimpleTextFont(s32);
extern void func_800B7B2C(s32);
extern void graphics_addSimpleText(s32, s32, char *);
extern void _gczoomboxdata_entrypoint_2(s32, s8 *, s8 *);
void gczoombox_entrypoint_16(ZoomBox*);
void gczoombox_entrypoint_20(ZoomBox *param_0, f32 param_1, s32 param_2, s32 param_3, f32 param_4,
                             s32 param_5, s32 param_6);

void func_80800294_gczoombox(ZoomBox *zoombox);
void func_80800000_gczoombox(ZoomBox* arg0);
void func_808000C4_gczoombox(ZoomBox* arg0);
void func_808000DC_gczoombox(ZoomBox* arg0);
void func_808001D4_gczoombox(char* arg0, s32 arg1);
s32 func_808006B4_gczoombox(Unk80132ED0* arg0, s32 arg1);
void func_80800E44_gczoombox(ZoomBox* arg0, char* dst, char* arg2);
void func_80801B90_gczoombox(ZoomBox* arg0);
void func_80801BD0_gczoombox(ZoomBox* arg0, s32 arg1);
void gczoombox_entrypoint_10(ZoomBox* arg0);
void gczoombox_entrypoint_13(ZoomBox* arg0);
void gczoombox_entrypoint_14(ZoomBox* arg0);
void func_80800358_gczoombox(ZoomBox* arg0, f32 arg1);
s32 gczoombox_entrypoint_1(char* arg0);
void gczoombox_entrypoint_15(ZoomBox* arg0);
void gczoombox_entrypoint_17(ZoomBox* arg0);
void gczoombox_entrypoint_18(ZoomBox* arg0);
void gczoombox_entrypoint_30(ZoomBox* arg0, s32 arg1);
void func_8080014C_gczoombox(char *src, char *dst, s32 start, s32 end);
void func_80800228_gczoombox(ZoomBox *bounds);
void func_808002E4_gczoombox(ZoomBox *zoombox);
f32 func_80800364_gczoombox(ZoomBox *zoombox);
int func_808003D8_gczoombox(ZoomBox *zoombox, f32 progress, f32 mark);
void func_80800470_gczoombox(ZoomBox *zoombox);
void func_808004D0_gczoombox(ZoomBox *zoombox);
int func_808005F0_gczoombox(u8 ch, u8 mode);
void func_808006E0_gczoombox(ZoomBox *this, s32 count);
u8 func_808008F4_gczoombox(ZoomBox *zoombox, SfxId sound_id, s32 unk_0);
void func_80800964_gczoombox(ZoomBox *zoombox);
void func_808009E4_gczoombox(ZoomBox *zoombox, s32 unk_0);
void func_80800FE0_gczoombox(ZoomBox *zoombox);
void func_80801424_gczoombox(ZoomBox *zoombox, GraphicsBuffers *gfx);
void func_808014A8_gczoombox(ZoomBox *zoombox, GraphicsBuffers *gfx, s32 x, s32 y, s32 portrait, f32 alpha);
void func_8080156C_gczoombox(ZoomBox *zoombox, s32 input_enabled);
void gczoombox_entrypoint_2(ZoomBox *this, GraphicsBuffers *gfx);
void func_80801B30_gczoombox(ZoomBox *zoombox);
s32 func_80801C0C_gczoombox(ZoomBox *this, char *str);
void gczoombox_entrypoint_4(ZoomBox *zoombox);
void func_80802B94_gczoombox(ZoomBox *box, s32 portrait_id);
void func_80802BF4_gczoombox(ZoomBox *box);
void func_80802C80_gczoombox(ZoomBox *box, s32 portrait_id);
ZoomBox *gczoombox_entrypoint_5(s32 unk_0, s32 portrait_id, s32 unk_1, s32 unk_2, void (*unk_3)(s32, s32));
int gczoombox_entrypoint_7(ZoomBox *box, s32 num_strings, char **src);
int gczoombox_entrypoint_8(ZoomBox *box, char *str);
void gczoombox_entrypoint_24(ZoomBox *box, s32 enable);
void gczoombox_entrypoint_25(ZoomBox *box, s32 enable);
void gczoombox_entrypoint_26(ZoomBox *box, int unk_0, f32 unk_1, f32 unk_2, s32 unk_3);
s32 gczoombox_entrypoint_32(ZoomBox *box);
s32 gczoombox_entrypoint_33(ZoomBox *box);
int gczoombox_entrypoint_34(ZoomBox *box);
void gczoombox_entrypoint_36(ZoomBox *box, s16 portrait_id);
s32 gczoombox_entrypoint_37(ZoomBox *box, s16 portrait_id);
void gczoombox_entrypoint_40(ZoomBox *box, s32 enable);
void gczoombox_entrypoint_38(ZoomBox *box, s32 unk_0);

s16 D_80803E30_gczoombox[10] = {0xB58, 0xB59, 0xB5A, 0xB5D, 0xB5C, 0xB5B, 0xB5F, 0xB5E, 0xB60, 0};
Vec2f D_80803E44_gczoombox[7] = {{0.0f, 1.4e+02f}, {0.1666f, 7e+01f}, {0.3333f, 35.0f}, {0.5f, 18.0f}, {0.6666f, 9.0f}, {0.8333f, 4.0f}, {1.0f, 0.0f}};

void func_80800000_gczoombox(ZoomBox* arg0)
{
    s32 var_s1;

    if (arg0->pitch[0] == -1.0f)
    {
        if (comusic_isTrackQueued(arg0->sfx[0]) != 0)
        {
            func_800FC74C(arg0->sfx[0]);
        }
    }
    else
    {
        for (var_s1 = 0; var_s1 < 5; var_s1++)
        {
            if (arg0->sfx[var_s1] != 0)
            {
                sfxsource_freeSfxsourceByIndex(arg0->sfx[var_s1]);
                arg0->voice_count--;
            }

        }
    }
    for (var_s1 = 0; var_s1 < 5; var_s1++)
    {
        arg0->sfx[var_s1] = 0;
    }
}

void func_808000C4_gczoombox(ZoomBox* arg0)
{
    if (arg0->prev_asset != 0) {
        arg0->prev_asset = 0U;
    }
}

void func_808000DC_gczoombox(ZoomBox* arg0)
{
    if (arg0->asset != 0)
    {
        arg0->asset = 0U;
    }
    func_808000C4_gczoombox(arg0);
}

void gczoombox_entrypoint_0(ZoomBox* arg0)
{
    if (arg0 != NULL) {
        func_800D52B0();
        func_80800000_gczoombox(arg0);
        func_808000DC_gczoombox(arg0);
        heap_free(arg0);
    }
}

void func_8080014C_gczoombox(char *src, char *dst, s32 start, s32 end)
{
    s32 i;

    for (i = start; i < end; i++) {
        dst[i - start] = src[i];
    }
}

void func_808001D4_gczoombox(char* arg0, s32 arg1)
{
    s32 i;

    for (i = 0; i < arg1; i++) {
        arg0[i] = 0;
    }
}

void func_80800228_gczoombox(ZoomBox *bounds)
{
    s32 is_large;
    s32 height;

    is_large = bounds->unk1E4_19;
    height = is_large ? 15 : 12;
    bounds->unk1A4 = (f32) (bounds->unk1B0 - height / 2);
    height = is_large ? 15 : 12;
    bounds->unk1A8 = (f32) height + bounds->unk1A4;
}

void func_80800294_gczoombox(ZoomBox *zoombox)
{
    if (zoombox->unk1E4_31 &&
        !zoombox->unk1E4_26) {
        zoombox->unk1A4 = zoombox->unk1B0;
    } else {
        func_80800228_gczoombox(zoombox);
    }
}

void func_808002E4_gczoombox(ZoomBox *zoombox)
{
    if (zoombox->unk1E4_26 || zoombox->unk1E4_31) {
        zoombox->state = 3;
        zoombox->unk1C4 = (f32) (u32) zoombox->unk1CC / 60.0f;
    } else {
        zoombox->state = 4;
    }
    zoombox->unk19E = zoombox->unk19C;
    zoombox->unk1E4_23 = 0;
}

void func_80800358_gczoombox(ZoomBox* arg0, f32 arg1) {
    arg0->unk1F0 = arg1;
}

f32 func_80800364_gczoombox(ZoomBox *zoombox)
{
    f32 prev;
    f32 delta;

    prev = zoombox->unk1EC;
    if (zoombox->unk1E4_1) {
        delta = _glintrosyncDll_entrypoint_5();
    } else {
        delta = time_getDelta();
    }
    delta /= zoombox->unk1F0;
    if (!zoombox->unk1E4_2) {
        delta = -delta;
    }
    zoombox->unk1EC += delta;
    return prev;
}

int func_808003D8_gczoombox(ZoomBox *zoombox, f32 progress, f32 mark)
{
    if (zoombox->unk1E4_2)
        return progress <= mark && mark < zoombox->unk1EC;
    return mark <= progress && zoombox->unk1EC < mark;
}

void func_80800470_gczoombox(ZoomBox *zoombox)
{
    zoombox->state = 5;
    zoombox->unk1E4_2 = 1;
    zoombox->unk1E4_16 = 1;
    if (zoombox->unk1E4_4) {
        func_80800358_gczoombox(zoombox, 0.2f);
    }
    zoombox->unk170 = 0;
    gczoombox_entrypoint_17(zoombox);
}

void func_808004D0_gczoombox(ZoomBox *zoombox)
{
    s32 i;
    zoombox->state = 6;
    zoombox->unk1E4_2 = 0;
    zoombox->unk1E4_16 = 1;
    zoombox->unk1E4_23 = 0;
    func_808001D4_gczoombox(zoombox->line1, 0x30);
    func_808001D4_gczoombox(zoombox->line2, 0x30);
    zoombox->unk1E4_30 = 0;
    zoombox->unk1E4_29 = 0;
    zoombox->unk1E4_27 = 0;
    zoombox->unk1E4_26 = 0;
    zoombox->unk1E4_31 = 0;
    if (zoombox->pitch[0] == -1.0f) {
        if (comusic_isTrackQueued(zoombox->sfx[0]))
            func_800FC74C(zoombox->sfx[0]);
    } else if (zoombox->voice_count) {
        for (i = 0; i < (s32) zoombox->voice_count; i++) {
            if (func_800C3D78(zoombox->sfx[i]))
                sfxSource_triggerCallbackByIndex(zoombox->sfx[i]);
        }
    }
    zoombox->unk170 = 0;
    gczoombox_entrypoint_18(zoombox);
}

// Returns whether ch is a punctuation character.
int func_808005F0_gczoombox(u8 ch, u8 mode)
{
    if (mode == 0) {
        return ch == '.' || ch == '!' || ch == ',' || ch == '-' ||
               ch == '?';
    } else {
        return ch == '\1' || ch == '4' || ch == '@' || ch == 'B';
    }
}

s32 gczoombox_entrypoint_1(char* arg0)
{
    return string_length(arg0);
}

s32 func_808006B4_gczoombox(Unk80132ED0* arg0, s32 arg1)
{
    s32 temp = 0;
    if (arg1 == -1)
    {
        temp = 0;
    }
    else
    {
        temp = arg1 == arg0->unk12_1;
    }
    return temp;
}

// TU-NOTE: this .bss is defined in C ahead of its first use: IDO places .bss objects used before their definition
// first, the rest in definition order.
u8 D_80803E80_gczoombox[32];

// Builds the random mouth animation; twin of BK zoombox.c func_8031594C.
void func_808006E0_gczoombox(ZoomBox *this, s32 count)
{
    s32 len;
    s32 i;
    s32 k;

    len = 0;
    for (i = 0; i < count && len < 0x20; i++) {
        if (len) {
            if (rand2_f() < 0.5f) {
                if (rand2_f() < 0.8f) {
                    D_80803E80_gczoombox[len] = 1;
                } else {
                    D_80803E80_gczoombox[len] = 0;
                }
                len++;
            }
        } else {
            D_80803E80_gczoombox[len] = 1;
            len++;
        }
    }
    D_80803E80_gczoombox[len++] = 0;
    i = 0;
    for (k = 0; k < len; k++) {
        if (D_80803E80_gczoombox[k] == 1) {
            if (D_80803E80_gczoombox[k + 1] == 1) {
                if (D_80803E80_gczoombox[k + 2] == 1) {
                    if (rand2_f() < 0.3f) {
                        this->mouth[i] = 1;
                    } else {
                        this->mouth[i] = 2;
                    }
                } else {
                    if (rand2_f() < 0.5f) {
                        this->mouth[i] = 2;
                    } else {
                        this->mouth[i] = (this->frame_count - 4) / 2;
                    }
                }
            } else {
                this->mouth[i] = this->frame_count - 6;
            }
            i++;
        }
        this->mouth[i] = 0;
        i++;
    }
    this->mouth_count = i;
    this->mouth_index = 0;
}

u8 func_808008F4_gczoombox(ZoomBox *zoombox, SfxId sound_id, s32 unk_0)
{
    u8 sfx_id;
    s16 dialog_id;
    sfx_id = func_800C429C(sound_id, unk_0);
    func_800C3418(sfx_id, 0);
    func_800C34CC(sfx_id, 0);
    dialog_id = zoombox->portrait_id;
    if (dialog_id == 0x80 || dialog_id == 0xBB) {
        func_800C32C4(sfx_id, 0x40);
    }
    return sfx_id;
}

void func_80800964_gczoombox(ZoomBox *zoombox)
{
    s32 i;

    func_800D52B0();
    func_80800000_gczoombox(zoombox);
    func_808000DC_gczoombox(zoombox);
    for (i = 0; i < 8; i++) {
        zoombox->raw_str[i] = NULL;
    }
    zoombox->state = 0;
    zoombox->str_cnt = zoombox->unk1E4_20 = 0;
}

// Plays a random voice blip.
void func_808009E4_gczoombox(ZoomBox *zoombox, s32 unk_0)
{
    s32 i;
    s32 voice;
    f32 lo;
    f32 hi;
    f32 base_pitch;
    f32 lo_delta;
    f32 hi_delta;
    // Matching: these constants held in locals are needed for the match.
    s32 vol_cut;
    f32 unk_1[3];

    voice = 0;
    if (zoombox == NULL || !zoombox->voice_count || !zoombox->unk1E4_11) {
        return;
    }
    if (zoombox->pitch[0] == -1.0f) {
        if (!comusic_isTrackQueued(zoombox->sfx[0])) {
            comusic_playTrack(zoombox->sfx[0]);
        }
        return;
    }
    for (i = 0; i < zoombox->voice_count; i++) {
        if (func_800C3D78(zoombox->sfx[i])) {
            sfxSource_triggerCallbackByIndex(zoombox->sfx[i]);
        }
    }
    if (zoombox->voice_count != 1) {
        do {
            voice = rand2_iBounded(0, zoombox->voice_count);
        } while (voice == zoombox->last_voice || zoombox->vol[voice] == 0);
    }
    zoombox->last_voice = voice;
    vol_cut = 0;
    lo_delta = 0.2f;
    hi_delta = 0.0f;
    if ((base_pitch = zoombox->pitch[voice]) < -1.0f) {
        do {
            lo = rand2_iBounded(-12, 0);
        } while (lo == -11.0f || lo == -9.0f || lo == -7.0f || lo == -6.0f || lo == -4.0f ||
                 lo == -2.0f || lo == -1.0f);
        base_pitch = zoombox->pitch[voice];
        if (base_pitch < -2.0f) {
            lo -= (base_pitch - -2.0f);
        }
        sfxsource_setPitch(zoombox->sfx[voice], n_alCents2Ratio(lo * 100.0f));
    } else {
        lo = (base_pitch - lo_delta < 0.1f) ? 0.1f : base_pitch - lo_delta;
        lo = (lo >= 2.0f) ? 1.99f : lo;
        hi = (base_pitch - hi_delta < 2.0f) ? base_pitch - hi_delta : 2.0f;
        hi = (0.1f < hi) ? hi : 0.1f;
        sfxsource_setPitch(zoombox->sfx[voice], rand2_fBounded(lo, hi));
    }
    if (zoombox->portrait_id == zoombox->unk13A) {
        if (func_808006B4_gczoombox(zoombox->marker, zoombox->unk13C)) {
            func_800EC370(zoombox->marker, zoombox->unk134);
            zoombox->unk134[1] += _suexpression_entrypoint_0(zoombox->portrait_id);
        }
        unk_1[0] = zoombox->unk134[0];
        unk_1[1] = zoombox->unk134[1];
        unk_1[2] = zoombox->unk134[2];
        sfxsource_setVolume(zoombox->sfx[voice],
                      rand2_iBounded((zoombox->vol[voice] - 6000 < 0) ? 0 : zoombox->vol[voice] - 6000,
                                    (zoombox->vol[voice] - vol_cut < 0) ? 0 : zoombox->vol[voice] - vol_cut));
    } else {
        sfxsource_setVolume(zoombox->sfx[voice],
                      rand2_iBounded((zoombox->vol[voice] - 6000 < 0) ? 0 : zoombox->vol[voice] - 6000,
                                    (zoombox->vol[voice] - vol_cut < 0) ? 0 : zoombox->vol[voice] - vol_cut));
    }
    func_800C3BDC(zoombox->sfx[voice]);
    func_800D52CC(zoombox->portrait_id);
    func_800D527C(voice);
}

int func_80800E24_gczoombox(arg0)
u8 arg0;
{
    return arg0 >= 0x7F && arg0 < 0x88;
}

void func_80800E44_gczoombox(ZoomBox* arg0, char* dst, char* arg2)
{
    char* var_s0 = dst;
    char* var_s1 = arg2;
    s32 sp34[3];
    f32 temp_f0;
    temp_f0 = arg0->unk1AC / 255.0f;
    sp34[0] = arg0->r * temp_f0;
    sp34[1] = arg0->g * temp_f0;
    sp34[2] = arg0->b * temp_f0;
    *dst = 0;
    while (*var_s1 != '\0')
    {
        //is this character between 0x7F and 0x88
        if (func_80800E24_gczoombox(*var_s1) != 0)
        {
            *var_s0 = 0;
            _fxfontstring_entrypoint_3(dst, D_80803E30_gczoombox[0x87 - *var_s1], arg0->unk1E8);
            var_s0 = dst;
            while (*var_s0 != '\0')
            {
                var_s0++;
            }
        }
        else
        {
            *var_s0 = *var_s1;
            var_s0++;
        }
        var_s1++;
    }

    *var_s0 = '\0';
}

// Draws the two text lines and updates the blinking arrow.
// Matching: the line breaks in this function are needed for the match.
void func_80800FE0_gczoombox(ZoomBox *zoombox)
{
    s32 rgb[3];
    f32 alpha;
    s32 text_x;
    s32 line_height;
    f32 dt;
    f32 step_dir;

    alpha = zoombox->unk1AC / 255.0f;
    rgb[0] = (u32) zoombox->r * alpha;
    rgb[1] = (u32) zoombox->g * alpha;
    rgb[2] = (u32) zoombox->b * alpha;
    func_800B7A98();
    graphics_setSimpleTextColors(rgb[0], rgb[1], rgb[2]);
    graphics_setSimpleTextAlpha(zoombox->unk1BC);
    if (zoombox->unk1E4_15) {
        graphics_setSimpleTextFont(1);
    } else if (zoombox->unk1E4_19) {
        graphics_setSimpleTextFont(2);
    }
    if (zoombox->portrait_id == ZOOMBOX_SPRITE_44_NONE) {
        text_x = zoombox->unk1AE + 4.0f * zoombox->unk1DC;
    } else if (zoombox->unk1E4_24) {
        if (getGameMode() == 4) {
            text_x = zoombox->unk1AE - zoombox->unk1F4 * (216.0f * zoombox->unk1DC);
        } else {
            text_x = (0x130 - zoombox->unk1AE) + 8.0f * zoombox->unk1DC;
        }
    } else if (zoombox->unk1E4_15) {
        text_x = zoombox->unk1AE + (24.0f * zoombox->unk1DC + 8.0f);
    } else {
        text_x = zoombox->unk1AE + (24.0f * zoombox->unk1DC + 4.0f);
    }
    if (zoombox->unk1E4_30) {
        if (zoombox->unk1E4_17) {
            line_height = zoombox->unk1E4_19 ? 15 : 12;
            func_800B7B2C(zoombox->unk1B0 - line_height / 2);
        }
        func_80800E44_gczoombox(zoombox, zoombox->buf60, zoombox->line1);
        graphics_addSimpleText(text_x, zoombox->unk1A4, zoombox->buf60);
    }
    if (zoombox->unk1E4_29) {
        func_800B7B2C(-0x7FFF);
        func_80800E44_gczoombox(zoombox, zoombox->buf90, zoombox->line2);
        graphics_addSimpleText(text_x, zoombox->unk1A8, zoombox->buf90);
    }
    step_dir = zoombox->unk1E4_7 ? 1.0f : -1.0f; if (zoombox->unk1E4_1) {
        dt = _glintrosyncDll_entrypoint_5();
    } else {
        dt = time_getDelta();
    }
    zoombox->unk1E8 += dt * 10.0f * step_dir;
    if (4.0f <= zoombox->unk1E8) {
        zoombox->unk1E8 = 3.999f;
        zoombox->unk1E4_7 = (zoombox->unk1E4_7 ^ 1) & 1;
    } else if (zoombox->unk1E8 < 0.0f) {
        zoombox->unk1E4_7 = (zoombox->unk1E4_7 ^ 1) & 1;
        zoombox->unk1E8 = 0;
    }
}

void func_80801424_gczoombox(ZoomBox *zoombox, GraphicsBuffers *gfx)
{
    _fxdialog_entrypoint_0();
    _fxdialog_entrypoint_1(zoombox->unk1AE, zoombox->unk1B0);
    _fxdialog_entrypoint_2(zoombox->unk1DC);
    _fxdialog_entrypoint_3(gfx,
                           zoombox->unk1EC * (216.0f * zoombox->unk1DC),
                           zoombox->unk1E4_24 ? 2 : 0, zoombox->unk1BC);
}

void func_808014A8_gczoombox(ZoomBox *zoombox, GraphicsBuffers *gfx, s32 x, s32 y, s32 portrait,
                             f32 alpha)
{
    // Matching: the extra temporaries here are needed for the match.
    f32 scale_copy;
    f32 scale;
    if (zoombox->portrait_id != ZOOMBOX_SPRITE_44_NONE) {
        scale = zoombox->unk1DC;
        scale_copy = zoombox->unk1DC;
        _fxdialog_entrypoint_4(
            gfx, portrait, zoombox->frame, (f32) x * scale,
            (f32) y * scale,
            (s32) (((f32) (zoombox->unk1AC * zoombox->unk1BC) *
                    alpha) /
                   255.0f),
            zoombox->unk1E4_24);
    }
}

void func_8080156C_gczoombox(ZoomBox *zoombox, s32 input_enabled)
{
    s32 unk_0[6];
    s32 unk_1[3];

    if (!zoombox->unk1E4_10) {
        controller_copyFaceButtons(0, unk_0);
        controller_copySideButtons(0, unk_1);
    } else {
        controller_copyFaceButtonsPrimary(0, unk_0);
        controller_copySideButtonsPrimary(0, unk_1);
    }
    if (zoombox->asset) {
        if (input_enabled && zoombox->unk1E4_12 && unk_0[0]) {
            if (zoombox->pitch[0] == -1.0f) {
                func_808009E4_gczoombox(zoombox, 1);
            } else {
                zoombox->frame++;
                zoombox->frame %= 4;
                if (zoombox->frame == 0) {
                    func_808009E4_gczoombox(zoombox, 1);
                }
            }
        } else if (zoombox->unk1E4_22) {
            if (zoombox->unk1E4_21) {
                zoombox->frame--;
                if (zoombox->frame <= zoombox->frame_count - 4) {
                    zoombox->frame = 0;
                    zoombox->unk1E4_21 = 0;
                    zoombox->unk1E4_22 = 0;
                }
            } else {
                zoombox->frame++;
                if (zoombox->frame >= zoombox->frame_count) {
                    zoombox->unk1E4_21 = 1;
                    zoombox->frame--;
                }
            }
        } else if (input_enabled) {
            if (!zoombox->unk1E4_12 || !unk_1[0] || !(globalTimer_getTime() & 1)) {
                if (zoombox->pitch[0] == -1.0f) {
                    func_808009E4_gczoombox(zoombox, 1);
                } else if (zoombox->voice_count && zoombox->frame == 0 &&
                           zoombox->frame < zoombox->mouth[zoombox->mouth_index]) {
                    func_808009E4_gczoombox(zoombox, 0);
                }
                zoombox->unk1E4_22 = 0;
                zoombox->unk1E4_21 = 0;
                if (zoombox->frame == zoombox->mouth[zoombox->mouth_index]) {
                    zoombox->mouth_index++;
                    if (zoombox->mouth_index >= zoombox->mouth_count) {
                        zoombox->mouth_index = 0;
                        zoombox->unk1E4_23 = 0;
                        if (rand2_f() < 0.4f) {
                            zoombox->unk1E4_22 = 1;
                            zoombox->frame = zoombox->frame_count - 4;
                        }
                    }
                } else if (zoombox->frame < zoombox->mouth[zoombox->mouth_index]) {
                    zoombox->frame++;
                } else {
                    zoombox->frame--;
                }
            } else {
                return;
            }
        } else if (!zoombox->unk1E4_22) {
            if (zoombox->frame > 0) {
                zoombox->frame--;
            } else if (rand2_f() < 0.01f) {
                zoombox->unk1E4_22 = 1;
                zoombox->frame = zoombox->frame_count - 4;
            }
        }
        if (zoombox->frame < 0) {
            zoombox->frame = 0;
        } else if (zoombox->frame >= zoombox->frame_count) {
            zoombox->frame = zoombox->frame_count - 1;
        }
    }
}

void gczoombox_entrypoint_2(ZoomBox *this, GraphicsBuffers *gfx)
{
    s32 target;

    if (this != NULL && this->unk1E4_28 && this->state != 0) {
        if (this->unk1E4_6) {
            target = 0xAA;
        } else {
            target = 0x80;
        }
        func_80800FE0_gczoombox(this);
        func_80801424_gczoombox(this, gfx);
        if (this->unk176 == 2 || (!func_800A819C() && !flag_getValue(FLAG2_650_CREDITS_STARTING))) {
            func_8080156C_gczoombox(this, 0);
        } else {
            func_8080156C_gczoombox(this, this->unk1E4_23);
        }
        if (!this->unk1E4_13) {
            func_808014A8_gczoombox(this, gfx, this->unk1B7, this->unk1B8, this->asset, 1.0f);
        } else {
            func_808014A8_gczoombox(this, gfx, this->unk1B7, this->unk1B8, this->asset,
                                    1.0f - this->unk1C0);
            func_808014A8_gczoombox(this, gfx, this->unk1B9, this->unk1BA, this->prev_asset,
                                    this->unk1C0);
        }
        if (!this->unk1E4_18 && target < this->unk1AC) {
            this->unk1AC -= 0x10;
            this->unk1AC = (target < this->unk1AC) ? this->unk1AC : target;
        }
        if (this->unk1E4_18 && this->unk1AC < ZB_LIM(this)) {
            this->unk1AC += 0x10;
            this->unk1AC = (this->unk1AC < ZB_LIM(this)) ? this->unk1AC : ZB_LIM(this);
        }
        if (this->unk1AC == 0xFF && this->unk1E4_5) {
            this->unk1AC = 0xAA;
        }
    }
}

void func_80801B30_gczoombox(ZoomBox *zoombox)
{
    zoombox->state = 8;
    gczoombox_entrypoint_15(zoombox);
    zoombox->unk1E0 = 0.0f;
    if (zoombox->unk1E4_24) {
        zoombox->unk1AE = zoombox->unk1B2 + 0x8C;
    } else {
        zoombox->unk1AE = zoombox->unk1B2 - 0x8C;
    }
}

void func_80801B90_gczoombox(ZoomBox* arg0)
{
    arg0->state = 9;
    gczoombox_entrypoint_16(arg0);
    arg0->unk1E0 = 0.0f;
}

s32 gczoombox_entrypoint_3(ZoomBox* arg0)
{
    return arg0->unk170;
}

void func_80801BD0_gczoombox(ZoomBox* arg0, s32 arg1)
{

    if (arg1 != arg0->unk170)
    {
        arg0->unk170 = arg1;
        if (arg0->unk16C != NULL)
        {
            arg0->unk16C(arg0->portrait_id, arg1);
        }
    }
}

// Returns the index at which str is wrapped to fit the box width.
s32 func_80801C0C_gczoombox(ZoomBox *this, char *str)
{
    s32 maxw;
    s32 brk;
    s32 font;
    s32 i;
    s32 w;
    s32 cw;

    maxw = this->unk1DC * 216.0f - 24.0f * this->unk1DC;
    brk = 0;
    font = this->unk1E4_19 ? 2 : this->unk1E4_15 ? 1 : 0;
    for (i = 0, w = 0; str[i] != 0; i++) {
        if (str[i] == 0xFD) {
            i++;
        } else {
            if (func_80800E24_gczoombox(str[i])) {
                cw = 0x18;
            } else {
                cw = func_800D36C4(font, str[i]);
            }
            w += cw;
            if (maxw < w) {
                if (brk == 0) {
                    brk = i;
                }
                if (str[i] == ' ') {
                    w -= cw;
                    break;
                }
            }
        }
    }
    if (brk != 0 && !((f32) (w - maxw) < 6.0f * this->unk1DC)) {
        for (i--; i > 0 && str[i] != ' '; i--)
            ;
        if (i == 0) {
            i = gczoombox_entrypoint_1(str);
        }
    }
    return i;
}

// Per-frame update.
void gczoombox_entrypoint_4(ZoomBox *zoombox)
{
    s32 unk_0[6];
    s32 unk_1[3];
    f32 char_time;
    f32 dt;
    f32 open_progress;
    f32 close_progress;

    if (!zoombox) {
        return;
    }
    if (!zoombox->unk1E4_10) {
        controller_copyFaceButtons(0, unk_0);
        controller_copySideButtons(0, unk_1);
        if (zoombox->unk1E4_1) {
            dt = _glintrosyncDll_entrypoint_5();
        } else {
            dt = time_getDelta();
        }
    } else {
        controller_copyFaceButtonsPrimary(0, unk_0);
        controller_copySideButtonsPrimary(0, unk_1);
        dt = func_800D9004();
    }

    switch (zoombox->state) {
        case 1:
            if (zoombox->unk19D) {
                zoombox->unk1A0 += zoombox->unk19C + 1;
            } else {
                zoombox->unk1A0 = zoombox->raw_str[zoombox->current_str_index];
                zoombox->unk1E4_19 = _gldialog_entrypoint_1(zoombox->unk1A0);
            }
            zoombox->unk19C = func_80801C0C_gczoombox(zoombox, zoombox->unk1A0);
            if (zoombox->unk1A0[zoombox->unk19C]) {
                zoombox->unk19D = 1;
            } else {
                zoombox->unk19D = 0;
            }
            func_8080014C_gczoombox(zoombox->unk1A0, zoombox->unkC0, 0, zoombox->unk19C);
            zoombox->unkC0[zoombox->unk19C] = 0;
            if (!zoombox->unk19D) {
                zoombox->current_str_index++;
            }
            if (zoombox->unk19D || zoombox->current_str_index < zoombox->str_cnt) {
                zoombox->unk1E4_25 = 0;
                zoombox->unk1E4_31 = 0;
            } else {
                zoombox->unk1E4_25 = 1;
                zoombox->unk1E4_31 = 1;
            }
            if (zoombox->unk1E4_27) {
                zoombox->unk1E4_26 = 1;
                zoombox->unk1E4_30 = 1;
                zoombox->unk1E4_29 = 0;
            } else {
                zoombox->unk1E4_26 = 0;
            }
            func_808006E0_gczoombox(zoombox, zoombox->unk19C);
            zoombox->state = 2;
            zoombox->unk1CE = zoombox->unk19E = 0;
            zoombox->unk1D4 = 0.0f;
            if (zoombox->unk1E4_19) {
                zoombox->unk19E += 2;
            }
            zoombox->unk1E4_23 = 1;
            func_80800294_gczoombox(zoombox);
            break;
        case 2:
            char_time = zoombox->unk1D8;
            if (zoombox->unk1E4_19) {
                char_time *= 1.5f;
            }
            if (zoombox->unk1E4_4) {
                char_time *= 0.01998901367f;
                zoombox->unk1E4_4 = 0;
            } else if (unk_0[0] && zoombox->unk1E4_12) {
                char_time *= 0.4499969482f;
            } else if (unk_1[0] && zoombox->unk1E4_12) {
                // Matching: the (f32) cast is needed for the match.
                char_time *= (f32) 2.0;
            }
            zoombox->unk1D4 += dt;
            while (char_time < zoombox->unk1D4 && zoombox->unk19C >= zoombox->unk19E) {
                zoombox->unk19E++;
                if (func_808005F0_gczoombox(zoombox->unkC0[zoombox->unk19E], zoombox->unk1E4_19)) {
                    zoombox->unk1D4 -=
                        (unk_0[0] && zoombox->unk1E4_12) ? 0.04999542236f : 0.09999084473f;
                }
                zoombox->unk1D4 -= char_time;
            }
            if (zoombox->unk1E4_26) {
                if (zoombox->unk1E4_3) {
                    zoombox->line2[0] = 0xFD;
                    zoombox->line2[1] = 0x68;
                    func_8080014C_gczoombox(zoombox->unkC0, zoombox->line2 + 2, 0, zoombox->unk19E);
                    zoombox->line2[zoombox->unk19E + 2] = 0;
                } else {
                    func_8080014C_gczoombox(zoombox->unkC0, zoombox->line2, 0, zoombox->unk19E);
                }
                zoombox->unk1E4_29 = 1;
            } else {
                if (zoombox->unk1E4_3) {
                    zoombox->line1[0] = 0xFD;
                    zoombox->line1[1] = 0x68;
                    func_8080014C_gczoombox(zoombox->unkC0, zoombox->line1 + 2, 0, zoombox->unk19E);
                    zoombox->line1[zoombox->unk19E + 2] = 0;
                } else {
                    func_8080014C_gczoombox(zoombox->unkC0, zoombox->line1, 0, zoombox->unk19E);
                }
                zoombox->unk1E4_27 = 1;
                zoombox->unk1E4_30 = 1;
            }
            if (zoombox->unk19C < zoombox->unk19E) {
                func_808002E4_gczoombox(zoombox);
            }
            break;
        case 3:
            if ((unk_0[0] && zoombox->unk1E4_12) || zoombox->unk1C4 < 0.0f) {
                zoombox->state = 4;
                zoombox->unk1C8 = 60.0f * dt * zoombox->unk1CD;
            } else {
                zoombox->unk1C4 -= dt;
            }
            break;
        case 4:
            if (unk_0[0] && zoombox->unk1E4_12) {
                zoombox->unk1C8 = 60.0f * dt * (zoombox->unk1CD + 2);
                zoombox->unk1E4_23 = 0;
            } else if (zoombox->unk1E4_12 && unk_1[0]) {
                zoombox->unk1C8 = 60.0f * dt * (zoombox->unk1CD - 1);
            }
            zoombox->unk1E4_17 = 0;
            if (zoombox->unk1E4_26 || zoombox->unk1E4_31) {
                if (zoombox->unk1E4_25) {
                    if (zoombox->unk1E4_6 && zoombox->state != 10 && zoombox->unk1E4_26) {
                        event_sendToAllActors(EVENT_6D_ZOOMBOX_TEXT_ENDED, 0);
                    }
                    gczoombox_entrypoint_14(zoombox);
                    zoombox->state = 10;
                }
                if (!zoombox->unk1E4_23 && !zoombox->unk1E4_25) {
                    zoombox->unk1E4_17 = 1;
                    zoombox->unk1A4 -= zoombox->unk1C8;
                    zoombox->unk1A8 -= zoombox->unk1C8;
                }
                if (!zoombox->unk1E4_25) {
                    if (zoombox->unk1B0 - (zoombox->unk1E4_19 ? 15 : 12) * 3 / 2 >=
                        zoombox->unk1A4) {
                        func_8080014C_gczoombox(zoombox->line2, zoombox->line1, 0, 0x30);
                        func_808001D4_gczoombox(zoombox->line2, 0x30);
                        func_80800228_gczoombox(zoombox);
                        zoombox->unk1E4_30 = 1;
                        zoombox->unk1E4_29 = 0;
                        zoombox->state = 1;
                    }
                }
            } else if (!zoombox->unk1E4_23) {
                zoombox->state = 1;
            }
            break;
        case 10:
            func_80801BD0_gczoombox(zoombox, 3);
            if (zoombox->unk177 & 8) {
                zoombox->unk1E4_27 = 0;
                func_808004D0_gczoombox(zoombox);
            } else if (zoombox->unk177 & 4) {
                zoombox->unk170 = 0;
                zoombox->unk1E4_25 = 0;
                zoombox->state = 4;
            }
            break;
        case 5:
            open_progress = -1.0f;
            if (zoombox->unk1E4_16) {
                open_progress = func_80800364_gczoombox(zoombox);
                if (zoombox->unk1E4_14) {
                    zoombox->unk1C0 = 1.0f - zoombox->unk1EC / zoombox->unk1F4;
                }
            }
            if (zoombox->unk1E4_11 && zoombox->unk1E4_16 &&
                func_808003D8_gczoombox(zoombox, open_progress, zoombox->unk1F4 * 0.1f)) {
                if (func_800C710C(0)) {
                    _gcaudiolist_entrypoint_1(2, zoombox->unk16A);
                }
            }
            if (zoombox->unk1E4_16 && func_808003D8_gczoombox(zoombox, open_progress, zoombox->unk1F4)) {
                zoombox->unk1EC = zoombox->unk1F4;
                if (zoombox->unk1E4_14) {
                    func_808000C4_gczoombox(zoombox);
                }
                zoombox->unk1E4_14 = zoombox->unk1E4_13 = 0;
                zoombox->unk1E4_16 = 0;
            }
            if (!zoombox->unk1E4_16) {
                func_80801BD0_gczoombox(zoombox, 2);
                if (zoombox->unk177 & 4) {
                    zoombox->state = 1;
                } else if (zoombox->unk177 & 8) {
                    func_808004D0_gczoombox(zoombox);
                }
            }
            break;
        case 6:
            close_progress = -1.0f;
            if (zoombox->unk1E4_16) {
                close_progress = func_80800364_gczoombox(zoombox);
                if (zoombox->unk1E4_14) {
                    zoombox->unk1C0 = zoombox->unk1EC / zoombox->unk1F4;
                }
            }
            if (zoombox->unk1E4_11 && zoombox->unk1E4_16 &&
                func_808003D8_gczoombox(zoombox, close_progress, zoombox->unk1F4 * 0.9f)) {
                if (func_800C710C(1)) {
                    _gcaudiolist_entrypoint_1(3, zoombox->unk16A);
                }
            }
            if (zoombox->unk1E4_16 && zoombox->unk1EC <= 0) {
                zoombox->unk1EC = 0;
                if (zoombox->unk1E4_14) {
                    func_808000C4_gczoombox(zoombox);
                }
                zoombox->unk1E4_14 = zoombox->unk1E4_13 = 0;
                zoombox->unk1E4_16 = 0;
            }
            if (!zoombox->unk1E4_16) {
                func_80801BD0_gczoombox(zoombox, 4);
                if (zoombox->unk177 & 0x10) {
                    func_80801B90_gczoombox(zoombox);
                } else if (zoombox->unk177 & 2) {
                    func_80800470_gczoombox(zoombox);
                }
            }
            break;
        case 7:
            func_80800964_gczoombox(zoombox);
            func_80801BD0_gczoombox(zoombox, 6);
            break;
        case 8:
            if (zoombox->unk1E0 == 0.0f) {
                zoombox->unk1E4_28 = 1;
            }
            if (zoombox->unk1E4_11 && zoombox->unk1E0 == 0) {
                if (func_800C710C(2)) {
                    _gcaudiolist_entrypoint_1(4, zoombox->unk16A);
                }
            }
            if (zoombox->unk1E4_24) {
                zoombox->unk1AE =
                    func_800F3780(zoombox->unk1E0, D_80803E44_gczoombox, 7) + zoombox->unk1B2;
            } else {
                zoombox->unk1AE =
                    zoombox->unk1B2 - func_800F3780(zoombox->unk1E0, D_80803E44_gczoombox, 7);
            }
            if (zoombox->unk1E0 >= 1.0f) {
                zoombox->unk1AE = zoombox->unk1B2;
                func_80801BD0_gczoombox(zoombox, 1);
                if (zoombox->unk177 & 2) {
                    func_80800470_gczoombox(zoombox);
                } else if (zoombox->unk177 & 0x10) {
                    func_80801B90_gczoombox(zoombox);
                }
            } else {
                zoombox->unk1E0 += 5.0f * dt;
            }
            break;
        case 9:
            if (zoombox->unk1E4_11 && zoombox->unk1E0 == 0) {
                if (func_800C710C(3)) {
                    _gcaudiolist_entrypoint_1(5, zoombox->unk16A);
                }
            }
            if (zoombox->unk1E4_24) {
                zoombox->unk1AE = func_800F3780(1.0f - zoombox->unk1E0, D_80803E44_gczoombox, 7) +
                                  zoombox->unk1B2;
            } else {
                zoombox->unk1AE = zoombox->unk1B2 -
                                  func_800F3780(1.0f - zoombox->unk1E0, D_80803E44_gczoombox, 7);
            }
            if (zoombox->unk1E0 >= 1.0f) {
                zoombox->unk1E4_28 = 0;
                func_80801BD0_gczoombox(zoombox, 5);
                if (zoombox->unk177 & 0x20) {
                    zoombox->state = 7;
                } else if (zoombox->unk177 & 1) {
                    func_80801B30_gczoombox(zoombox);
                }
            } else {
                zoombox->unk1E0 += 5.0f * dt;
            }
            break;
        case 11:
            if (zoombox->unk177 & 1) {
                func_80801B30_gczoombox(zoombox);
            }
    }
}

// Load the portrait asset; 0x44 means no portrait.
void func_80802B94_gczoombox(ZoomBox *box, s32 portrait_id)
{
    if (portrait_id != ZOOMBOX_SPRITE_44_NONE) {
        box->asset = _gczoomboxdata_entrypoint_1(portrait_id);
        box->frame_count = func_800AF5A0(asset_load(box->asset));
        box->frame = 0;
    } else {
        box->asset = 0;
        box->frame_count = 0;
    }
}

void func_80802BF4_gczoombox(ZoomBox *box)
{
    s32 i;

    for (i = 0; i < box->voice_count; i++) {
        if (box->unk1E4_8) {
            func_800C431C(box->sfx[i], 0);
        }
        if (box->unk1E4_0) {
            func_800C3528(box->sfx[i], 1);
        }
    }
}

// Load the voice sfx points for the portrait.
void func_80802C80_gczoombox(ZoomBox *box, s32 portrait_id)
{
    s32 point_count;
    s16 first_sfx;
    s32 i;
    s16 sfx;

    box->voice_count = 0;
    for (i = 0; i < 5; i++) {
        box->sfx[i] = 0;
        box->vol[i] = 0;
        box->pitch[i] = 0.0f;
    }
    if (box->unk176 != 2) {
        _gczoomboxdata_entrypoint_4(portrait_id, 0, &first_sfx, &box->vol[0], &box->pitch[0]);
        if (box->pitch[0] == -1.0f) {
            box->sfx[0] = first_sfx;
        } else {
            point_count = _gczoomboxdata_entrypoint_3(portrait_id);
            for (i = 0; i < point_count; i++) {
                _gczoomboxdata_entrypoint_4(portrait_id, i, &sfx, &box->vol[i],
                                            &box->pitch[i]);
                if (box->vol[i] != 0) {
                    box->sfx[i] = func_808008F4_gczoombox(box, sfx, 3);
                    box->voice_count++;
                }
            }
            box->last_voice = rand2_iBounded(0, box->voice_count);
        }
    }
    func_80802BF4_gczoombox(box);
}

// Constructor: allocates and initializes a zoombox.
ZoomBox *gczoombox_entrypoint_5(s32 unk_0, s32 portrait_id, s32 unk_1, s32 unk_2, void (*unk_3)(s32, s32))
{
    ZoomBox *box;
    s32 i;
    s32 unk_4;

    box = heap_alloc(sizeof(ZoomBox));
    box->unk16C = unk_3;
    box->state = 11;
    box->portrait_id = portrait_id;
    box->unk170 = box->str_cnt = box->current_str_index = 0;
    box->unk176 = unk_1;
    box->unk177 = 0x20;
    box->marker = NULL;
    box->unk13A = 0;
    box->unk13C = -1;
    for (i = 0; i < 8; i++) {
        box->raw_str[i] = NULL;
    }
    box->unk19E = 0;
    box->unk19D = 0;
    box->unk19C = 0;
    box->unk1E4_19 = 0;
    box->unk1A0 = NULL;
    box->unk1AC = 0xFF;
    box->unk1BC = 0xFF;
    box->r = 0xFF;
    box->g = 0xFF;
    box->b = 0xFF;
    box->unk1E4_24 = unk_2;
    box->unk1E4_9 = 0;
    box->unk179 = 0;
    box->unk1E4_8 = 1;
    box->unk1E4_7 = 1;
    box->unk1E8 = 0.0f;
    if (box->unk1E4_24) {
        box->unk1B2 = 0x104;
        box->unk1AE = 0x190;
    } else {
        box->unk1B2 = 0x2C;
        box->unk1AE = -0x60;
    }
    box->unk1B0 = unk_0;
    box->unk1A4 = 0.0f;
    box->unk1A8 = 0.0f;
    box->unk1C4 = box->frame = box->mouth_index = box->mouth_count = 0;
    box->unk1E0 = 0.0f;
    box->unk1D4 = 0.0f;
    box->unk1CE = (s32) box->unk1C4;
    box->unk1DC = 1.0f;
    unk_4 = func_800E6A00();
    box->unk1E4_1 = unk_4;
    box->unk1E4_31 = box->unk1E4_30 = box->unk1E4_29 = box->unk1E4_28 = box->unk1E4_27 = box->unk1E4_26 =
        box->unk1E4_25 = box->unk1E4_23 = box->unk1E4_22 = box->unk1E4_21 = box->unk1E4_20 = box->unk1E4_17 =
            box->unk1E4_16 = box->unk1E4_15 = box->unk1E4_14 = (u16) (box->unk1E4_13 = 0);
    box->unk1E4_0 = 0;
    box->unk1E4_11 = box->unk1E4_18 = 1;
    box->unk1E4_6 = 0;
    box->unk1E4_5 = 0;
    box->unk1E4_4 = 0;
    box->unk1E4_3 = 0;
    func_80802B94_gczoombox(box, portrait_id);
    box->unk1E4_2 = 1;
    box->unk1EC = 0.0f;
    box->unk1F4 = 1.0f;
    gczoombox_entrypoint_20(box, 15.0f, 5, 2, 0.4f, 0, 0);
    _gczoomboxdata_entrypoint_2(portrait_id, &box->unk1B7, &box->unk1B8);
    box->unk1BA = 0;
    box->unk1B9 = box->unk1BA;
    box->unk1C0 = 1.0f;
    box->prev_asset = 0;
    func_80802C80_gczoombox(box, portrait_id);
    gczoombox_entrypoint_30(box, 0x4650);
    func_808001D4_gczoombox(box->line1, 0x30);
    func_808001D4_gczoombox(box->line2, 0x30);
    func_808001D4_gczoombox(box->unkC0, 0x30);
    func_808001D4_gczoombox((char *) box->mouth, 0x40);
    return box;
}

s32 gczoombox_entrypoint_6(ZoomBox* arg0) {
    return arg0->voice_count;
}

// Set the strings to show (up to 8); fails if strings are already set.
int gczoombox_entrypoint_7(ZoomBox *box, s32 num_strings, char **src)
{
    s32 i;

    if ((box->unk177 & 4) || src == NULL || num_strings == 0) {
        return 0;
    }
    box->current_str_index = 0;
    box->str_cnt = num_strings;
    for (i = 0; i < num_strings; i++) {
        box->raw_str[i] = src[i];
    }
    for (i = num_strings; i < 8; i++) {
        box->raw_str[i] = NULL;
    }
    box->unk177 |= 4;
    return 1;
}

// Set a single string to show.
int gczoombox_entrypoint_8(ZoomBox *box, char *str)
{
    char *single;
    if ((box->unk177 & 4) || !str) {
        return 0;
    }
    single = str;
    return gczoombox_entrypoint_7(box, 1, &single);
}

void gczoombox_entrypoint_9(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 1);
}

void gczoombox_entrypoint_10(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 0x10);
}

void gczoombox_entrypoint_11(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 2);
}

void gczoombox_entrypoint_12(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 8);
}

void gczoombox_entrypoint_13(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 0x20);
}

void gczoombox_entrypoint_14(ZoomBox* arg0) {
    s32 var_v0;
    var_v0 = 0;
    for (var_v0 = 0; var_v0 < 8; var_v0++)
    {
        arg0->raw_str[var_v0] = NULL;
    }
    arg0->str_cnt = 0;
    arg0->current_str_index = 0;
    arg0->unk177 = (u8)(arg0->unk177 & 0xFB);
}

void gczoombox_entrypoint_15(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xFE);
}

void gczoombox_entrypoint_16(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xEF);
}
void gczoombox_entrypoint_17(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xFD);
}

void gczoombox_entrypoint_18(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xF7);
}

void gczoombox_entrypoint_19(ZoomBox* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xDF);
}

void gczoombox_entrypoint_20(ZoomBox *box, f32 unk_0, s32 unk_1, s32 unk_2, f32 unk_3,
                             s32 unk_4, s32 unk_5)
{
    if (box) {
        box->unk1CC = unk_1;
        box->unk1CD = unk_2;
        box->unk1D8 = 1.0f / unk_0;
        func_80800358_gczoombox(box, unk_3);
        if (unk_4) {
            box->unk1E4_12 = 1;
        } else {
            box->unk1E4_12 = 0;
        }
        if (unk_5) {
            box->unk1E4_10 = 1;
        } else {
            box->unk1E4_10 = 0;
        }
    }
}

void gczoombox_entrypoint_21(ZoomBox* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_18 = 1;
        return;
    }
    arg0->unk1E4_18 = 0;
}

u32 gczoombox_entrypoint_22(ZoomBox* arg0) {
    return arg0->unk1E4_18;
}

void gczoombox_entrypoint_23(ZoomBox* arg0, s32 arg1) {
    if (arg0 != NULL) {
        if (arg1 != 0) {
            arg0->unk1E4_11 = 1;
            return;
        }
        arg0->unk1E4_11 = 0;
    }
}

void gczoombox_entrypoint_24(ZoomBox *box, s32 enable)
{
    if (enable != 0) {
        box->unk1E4_8 = 1;
    } else {
        box->unk1E4_8 = 0;
    }
    func_80802BF4_gczoombox(box);
}

void gczoombox_entrypoint_25(ZoomBox *box, s32 enable)
{
    if (enable != 0) {
        box->unk1E4_0 = 1;
    } else {
        box->unk1E4_0 = 0;
    }
    func_80802BF4_gczoombox(box);
}

void gczoombox_entrypoint_26(ZoomBox *box, int unk_0, f32 unk_1, f32 unk_2,
                             s32 unk_3)
{
    if (box) {
        if (box->unk1E4_24) {
            box->unk1B2 = 0x130 - unk_0;
            box->unk1AE = 0x1BC - unk_0;
        } else {
            box->unk1B2 = unk_0;
            box->unk1AE = unk_0 - 0x8C;
        }
        box->unk1DC = unk_1;
        box->unk1F4 = unk_2;
        if (unk_3) {
            box->unk1E4_15 = 1;
        } else {
            box->unk1E4_15 = 0;
        }
    }
}

void gczoombox_entrypoint_27(ZoomBox* arg0, s16* arg1)
{
    if (arg0 != NULL)
    {
        arg0->r = (s8)arg1[0];
        arg0->g = (s8)arg1[1];
        arg0->b = (s8)arg1[2];
    }
}

void gczoombox_entrypoint_28(ZoomBox* arg0, s16 arg1) {
    if (arg0 != NULL) {
        arg0->unk1BC = arg1;
    }
}

s16 gczoombox_entrypoint_29(ZoomBox* arg0) {
    if (arg0 == NULL) {
        return 0xFF;
    }
    return arg0->unk1BC;
}

void gczoombox_entrypoint_30(ZoomBox* arg0, s32 arg1) {
    if (arg0 != NULL) {
        arg0->unk16A = arg1;
    }
}

void gczoombox_entrypoint_31(ZoomBox* arg0) {
    arg0->unk177 = 0;
}

s32 gczoombox_entrypoint_32(ZoomBox *box)
{
    if (!box || box->state == 0 || box->state == 11 || box->state == 9) {
        return 0;
    }
    func_808001D4_gczoombox(box->unkC0, 0x30);
    func_808001D4_gczoombox(box->line1, 0x30);
    func_808001D4_gczoombox(box->line2, 0x30);
    box->unk1E4_30 = box->unk1E4_29 =
        box->unk1E4_27 = box->unk1E4_26 =
            box->unk1E4_31 =
                box->unk1E4_23 = box->unk19D = 0;
    box->unk1A0 = NULL;
    if (box->state == 10 || box->state == 1 || box->state == 2 || box->state == 3 ||
        box->state == 4) {
        box->state = 10;
        box->unk170 = 3;
    }
    gczoombox_entrypoint_14(box);
    return 1;
}

s32 gczoombox_entrypoint_33(ZoomBox *box)
{
    s32 state;
    // Matching: the constant local is needed for the match.
    const s32 state_6 = 6;

    if (!box || !(state = box->state) || state == 7 || state == 9) {
        return 0;
    }
    if (state_6 == state && box->unk170 == 4) {
        return 0;
    }
    if (state == 8) {
        box->unk1E4_16 = 0;
        box->state = 6;
    } else if (state_6 != state) {
        func_808004D0_gczoombox(box);
    }
    gczoombox_entrypoint_14(box);
    gczoombox_entrypoint_17(box);
    return 1;
}

int gczoombox_entrypoint_34(ZoomBox *box)
{
    if (!box || box->state == 0 || box->state == 7 || box->state == 9) {
        return 0;
    }
    gczoombox_entrypoint_10(box);
    gczoombox_entrypoint_13(box);
    func_808004D0_gczoombox(box);
    return 1;
}

void gczoombox_entrypoint_35(ZoomBox* arg0, Unk80132ED0* arg1, s16 arg2, s32 arg3) {
    arg0->marker = arg1;
    arg0->unk13A = arg2;
    arg0->unk13C = arg3;
    func_800EC370(arg1, arg0->unk134);
}

void gczoombox_entrypoint_36(ZoomBox *box, s16 portrait_id)
{
    if (portrait_id != box->portrait_id) {
        box->asset = 0;
        func_808000C4_gczoombox(box);
        func_80802B94_gczoombox(box, portrait_id);
        _gczoomboxdata_entrypoint_2(portrait_id, &box->unk1B7, &box->unk1B8);
        func_80800000_gczoombox(box);
        func_80802C80_gczoombox(box, portrait_id);
        box->unk1E4_14 = 0;
        box->portrait_id = portrait_id;
        box->unk1E4_13 = 0;
        box->unk1C0 = 1.0f;
    }
}

s32 gczoombox_entrypoint_37(ZoomBox *box, s16 portrait_id)
{
    if (!box || portrait_id == box->portrait_id ||
        (box->state != 6 && box->state != 0xA && box->state != 0xB &&
         box->state != 9)) {
        return 0;
    }
    if (box->state == 0xB || box->state == 9) {
        gczoombox_entrypoint_36(box, portrait_id);
    } else {
        if (box->prev_asset) {
            box->prev_asset = 0;
        }
        if (box->asset) {
            box->prev_asset = box->asset;
        }
        box->unk1B9 = box->unk1B7;
        box->unk1BA = box->unk1B8;
        func_80802B94_gczoombox(box, portrait_id);
        _gczoomboxdata_entrypoint_2(portrait_id, &box->unk1B7, &box->unk1B8);
        func_80800000_gczoombox(box);
        func_80802C80_gczoombox(box, portrait_id);
        box->portrait_id = portrait_id;
        box->unk1C0 = 1.0f;
        box->unk1E4_14 = 1;
        box->unk1E4_13 = 1;
    }
    return 1;
}

void gczoombox_entrypoint_38(ZoomBox *box, s32 unk_0)
{
    if (box != 0) {
        box->unk1B0 = unk_0;
        func_80800294_gczoombox(box);
    }
}

int gczoombox_entrypoint_39(ZoomBox* arg0) {
    return arg0 != NULL && arg0->state == 0;
}

// Set the 0xFD control code (0x68 on, 0x6C off) at the start of the text lines.
void gczoombox_entrypoint_40(ZoomBox *box, s32 enable)
{
    char line1_copy[0x30];
    char line2_copy[0x30];
    if (box) {
        if (box->unk1E4_30) {
            if (enable && !box->unk1E4_3) {
                if (box->line1[0] == 0xFD)
                    box->line1[1] = 0x68;
                else {
                    func_8080014C_gczoombox(box->line1, line1_copy, 0, 0x30);
                    box->line1[0] = 0xFD;
                    box->line1[1] = 0x68;
                    func_8080014C_gczoombox(line1_copy, box->line1 + 2, 0, 0x2E);
                }
                box->unk1E4_3 = 1;
            } else if (!enable && box->unk1E4_3) {
                if (box->line1[0] == 0xFD)
                    box->line1[1] = 0x6C;
                box->unk1E4_3 = 0;
            }
        }
        if (box->unk1E4_29) {
            if (enable) {
                if (box->line2[0] == 0xFD)
                    box->line2[1] = 0x68;
                else {
                    func_8080014C_gczoombox(box->line2, line2_copy, 0, 0x30);
                    box->line2[0] = 0xFD;
                    box->line2[1] = 0x68;
                    func_8080014C_gczoombox(line2_copy, box->line2 + 2, 0, 0x2E);
                }
                box->unk1E4_3 = 1;
            } else {
                if (box->line2[0] == 0xFD)
                    box->line2[1] = 0x6C;
                box->unk1E4_3 = 0;
            }
        }
    }
}

void gczoombox_entrypoint_41(ZoomBox* arg0, f32 arg1) {
    arg0->unk1D8 = 1.0f / arg1;
}

void gczoombox_entrypoint_42(ZoomBox* arg0, f32 arg1) {
    func_80800358_gczoombox(arg0, arg1);
}

void gczoombox_entrypoint_43(ZoomBox* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_6 = 1;
        return;
    }
    arg0->unk1E4_6 = 0;
}

void gczoombox_entrypoint_44(ZoomBox* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_5 = 1;
        return;
    }
    arg0->unk1E4_5 = 0;
}

void gczoombox_entrypoint_45(ZoomBox* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_4 = 1;
        return;
    }
    arg0->unk1E4_4 = 0;
}
