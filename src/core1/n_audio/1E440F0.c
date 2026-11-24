#include "core1/1E440F0.h"

Acmd* func_8002CE70(Acmd* ptr, SndVoice* f, s32 tsam, s32 nbytes, s16 outp, s16 inp, u32 flags);

typedef struct {
    u32 w0;
    u32 w1;
} TTAcmd;
typedef struct {
    s32 base; // 0x00: sample data in ROM
    s32 len; // 0x04: length, quantised to 9-byte frames
} TTLoopH;
typedef struct {
    u8 pad0[0x14];
    u32 loop_start; // 0x14
    u32 loop_end; // 0x18
    s32 loop_count; // 0x1C
    TTLoopH *wave;
    u32 book_size; // 0x24
    u8 pad28[8];
    u32 pos; // 0x30: current sample position
    u32 phase; // 0x34: 0..15, position inside a 16-sample ADPCM frame
    s32 flags; // 0x38
    s32 rom_cursor; // 0x3C: ROM read cursor
} TTVceH;

s32 func_8002C5C0(ALADPCMloop* loop) {
    if (loop->start == loop->end) {
        return FALSE;
    } else {
        return TRUE;
    }
}

// ADPCM pull: DMAs the compressed data and emits LOADADPCM/LOADBUFF/SETLOOP/ADPCM/
// DMEMMOVE/CLEARBUF commands, handling loops that wrap inside one pull.
Acmd* func_8002C5F8(void* state, s16* dmem, s32 count, Acmd* list)
{
    TTAcmd *cmd = ((TTAcmd *)list);
    s16 unk_0;
    s32 sample_cnt;
    s32 frames;
    s32 bytes;
    s32 over;
    s32 zero_off;
    s32 skip;
    s32 chunk;
    s32 loop_dmem;
    s32 lead;
    s32 cur_dmem;
    s32 partial = 0;
    s32 wraps = 0;
    TTVceH *voice = ((TTVceH *)state);
    TTAcmd *book;
    TTAcmd *move;
    TTAcmd *clear;

    if (count == 0)
        return cmd;

    unk_0 = 0;

    book = cmd++;
    book->w0 = (voice->book_size & 0xFFFFFF) | 0x0B000000;
    book->w1 = ((u32) voice->wave + 0x38) & 0x1FFFFFFF;

    wraps = (voice->pos + count > voice->loop_end) && (voice->loop_count != 0);

    if (wraps)
        chunk = voice->loop_end - voice->pos;
    else
        chunk = count;

    if (voice->phase)
        lead = 0x10 - voice->phase;
    else
        lead = 0;

    sample_cnt = chunk - lead;
    if (sample_cnt < 0)
        sample_cnt = 0;

    frames = (sample_cnt + 0xF) >> 4;
    bytes = frames * 9;

    if (wraps) {
        cmd = func_8002CE70(cmd, voice, sample_cnt, bytes, *dmem, unk_0, voice->flags);

        if (voice->phase)
            *dmem = *dmem + voice->phase * 2;
        else
            *dmem = *dmem + 0x20;

        voice->phase = voice->loop_start & 0xF;
        voice->rom_cursor = voice->wave->base + (voice->loop_start >> 4) * 9 + 9;
        voice->pos = voice->loop_start;
        cur_dmem = *dmem;

        while (count > chunk) {
            count -= chunk;
            loop_dmem = (((frames + 1) << 5) + cur_dmem + 0x10) & ~0x1F;
            cur_dmem += chunk * 2;

            if (voice->loop_count != -1 && voice->loop_count != 0)
                voice->loop_count--;

            chunk = (count < voice->loop_end - voice->loop_start) ? count : voice->loop_end - voice->loop_start;

            sample_cnt = chunk + voice->phase - 0x10;
            if (sample_cnt < 0)
                sample_cnt = 0;

            frames = (sample_cnt + 0xF) >> 4;
            bytes = frames * 9;

            cmd = func_8002CE70(cmd, voice, sample_cnt, bytes, loop_dmem, unk_0, voice->flags | 2);

            move = cmd++;
            move->w0 = ((voice->phase * 2 + loop_dmem) & 0xFFFFFF) | 0x0A000000;
            move->w1 = ((cur_dmem & 0xFFFF) << 16) | ((chunk * 2) & 0xFFFF);
        }

        voice->phase = (voice->phase + count) & 0xF;
        voice->pos = voice->pos + count;
        voice->rom_cursor = voice->rom_cursor + frames * 9;
        return cmd;
    }

    {
        chunk = frames << 4;

        over = (voice->rom_cursor + bytes) - (voice->wave->base + voice->wave->len);
        if (over < 0)
            over = 0;

        skip = over / 9 << 4;

        if (skip > chunk + lead)
            skip = chunk + lead;

        bytes = bytes - over;

        if (skip - (skip & 0xF) < count) {
            partial = 1;

            cmd = func_8002CE70(cmd, voice, chunk - skip, bytes, *dmem, unk_0, voice->flags);

            if (voice->phase)
                *dmem = *dmem + voice->phase * 2;
            else
                *dmem = *dmem + 0x20;

            voice->phase = (voice->phase + count) & 0xF;
            voice->pos = voice->pos + count;
            voice->rom_cursor = voice->rom_cursor + frames * 9;
        } else {
            voice->phase = 0;
            voice->rom_cursor = voice->rom_cursor + frames * 9;
        }

        if (skip != 0) {
            voice->phase = 0;

            if (partial)
                zero_off = (lead + chunk - skip) * 2;
            else
                zero_off = 0;

            clear = cmd++;
            clear->w0 = ((*dmem + zero_off) & 0xFFFFFF) | 0x02000000;
            clear->w1 = skip * 2;
        }
    }

    return cmd;
}

s32 func_8002CC9C(void* arg0, s32 paramID, void* param) {
    SndVoice* f = (SndVoice*)arg0;

    switch (paramID) {
        case 5:
            f->dc_table = (SndWaveTable*)param;
            f->dc_memin = (s32)f->dc_table->base;
            f->dc_sample = 0;
            f->dc_table->len = 9 * ((s32)(f->dc_table->len / 9));
            f->dc_bookSize = 2 * f->dc_table->order * f->dc_table->npredictors * 8;
            if (func_8002C5C0(&f->dc_table->loop)) {
                f->dc_loop.start = f->dc_table->loop.start;
                f->dc_loop.end = f->dc_table->loop.end;
                f->dc_loop.count = f->dc_table->loop.count;
                bcopy(f->dc_table->loop.state, f->dc_lstate, sizeof(ADPCM_STATE));
            } else {
                f->dc_loop.start = f->dc_loop.end = f->dc_loop.count = 0;
            }
            break;
        case 4:
            f->dc_lastsam = 0;
            f->dc_first = 1;
            f->dc_sample = 0;
            if (f->dc_table) {
                f->dc_memin = (s32)f->dc_table->base;
                if (func_8002C5C0(&f->dc_table->loop)) {
                    f->dc_loop.count = f->dc_table->loop.count;
                }
            }
            break;
        default:
            break;
    }
    return 0;
}

Acmd* func_8002CE70(Acmd* ptr, SndVoice* f, s32 tsam, s32 nbytes, s16 outp, s16 inp, u32 flags) {
    s32 dramAlign;
    s32 dramLoc;

    if (nbytes > 0) {
        dramLoc = f->dc_dma(f->dc_memin, nbytes, f->dc_dmaState);
        dramAlign = dramLoc & 0x7;
        nbytes += dramAlign;
        {
            Acmd* _a = ptr++;
            _a->words.w0 = _SHIFTL(A_LOADBUFF, 24, 8) | _SHIFTL(nbytes + 8 - (nbytes & 0x7), 12, 12) | _SHIFTL(inp, 0, 12);
            _a->words.w1 = dramLoc - dramAlign;
        }
    } else {
        dramAlign = 0;
    }

    if (flags & A_LOOP) {
        aSetLoop(ptr++, K0_TO_PHYS(f->dc_lstate));
    }

    {
        Acmd* _a = ptr++;
        _a->words.w0 = _SHIFTL(A_ADPCM, 24, 8) | _SHIFTL(K0_TO_PHYS(f->dc_state), 0, 24);
        _a->words.w1 = _SHIFTL(flags, 28, 4) | _SHIFTL(tsam << 1, 16, 12) | _SHIFTL(dramAlign, 12, 4) | _SHIFTL(outp, 0, 12);
    }
    f->dc_first = 0;

    return ptr;
}
