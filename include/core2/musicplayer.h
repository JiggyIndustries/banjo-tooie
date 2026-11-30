#ifndef __CORE2_MUSICPLAYER_H__
#define __CORE2_MUSICPLAYER_H__

#include "common.h"
#include "freelist.h"
#include "core2/theme.h"
#include "core2/theme.h"

typedef struct {
    /* 0x0 */ s32 volume;
    /* 0x4 */ s32 step;
} MusicRequest;

typedef struct MusicTrack {
    /* 0x00 */ f32 delay;
    /* 0x04 */ f32 elapsed;
    /* 0x08 */ f32 normal_0;
    /* 0x0C */ f32 normal_1;
    /* 0x10 */ f32 paused_0;
    /* 0x14 */ f32 paused_1;
    /* 0x18 */ f32 current_0;
    /* 0x1C */ f32 current_1;
    /* 0x20 */ s32 volume;
    /* 0x24 */ s32 target;
    /* 0x28 */ s16 track;
    /* 0x2A */ s16 step;
    /* 0x2C */ u32 mask;
    union {
        struct {
            /* 0x30 */ u8 unk30_4 : 4; // Keep flag: stop-all and fade-all skip the track.
            /* 0x30 */ u8 unk30_0 : 4;
            /* 0x31 */ u8 stop_at_zero;
            /* 0x32 */ u8 unk32;
            /* 0x33 */ u8 heard;
        };
        struct {
            /* 0x30 */ u32 unk30_28 : 4; // The keep flag, unk30_4, read as a word.
            /* 0x30 */ u32 pad30_0 : 28;
        };
    };
    /* 0x34 */ u8 muted;
    /* 0x35 */ u8 pad35[3];
    /* 0x38 */ FreeList *requests; // of MusicRequest
    /* 0x3C */ s32 request_index[5];
} MusicTrack;

void func_800FB650(MusicTrack *, s32, s32);
void coMusicPlayer_init(void);
void coMusicPlayer_free(void);
void coMusicPlayer_update(void);
void func_800FC124(u32);
void func_800FC1A8(void);
void func_800FC1CC(s32, s32);
void func_800FC240(s32, s32);
void func_800FC2C4(s32, s32);
void func_800FC348(u32, u32, u32);
void coMusicPlayer_playMusicWeak(s32, s32);
void coMusicPlayer_playMusic(u32, u32);
void func_800FC660(s32);
void comusic_playTrack(s32);
void func_800FC74C(s32);
void func_800FC788(s32, s32);
void func_800FC7C4(void);
void func_800FC81C(void);
void func_800FC884(void);
void func_800FC8EC(s32);
void func_800FC9B4(s32, f32);
void func_800FCA90(s32);
void func_800FCAE0(s32, u32, u32);
void func_800FCB54(s32, s32, s32, f32);
s32 comusic_isTrackQueued(s32);
void func_800FCD14(s32, s32);
void comusic_defrag(void);
s32 func_800FCDB4(s32);
s32 func_800FCDE0(s32, s32, f32);
s32 func_800FCED0(s32, s32, f32);
s32 func_800FCF50(s32);

#endif // __CORE2_MUSICPLAYER_H__
