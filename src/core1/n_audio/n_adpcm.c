#include "core1/n_audio/n_adpcm.h"

Acmd* _n_decodeChunk(Acmd* ptr, SndVoice* f, s32 tsam, s32 nbytes, s16 outp, s16 inp, u32 flags);

s32 func_8002C5C0(ALADPCMloop* loop) {
    if (loop->start == loop->end) {
        return FALSE;
    } else {
        return TRUE;
    }
}

// ADPCM pull: DMAs the compressed data and emits LOADADPCM/LOADBUFF/SETLOOP/ADPCM/
// DMEMMOVE/CLEARBUF commands, handling loops that wrap inside one pull.
// func_8002C5F8
Acmd* n_alAdpcmPull(SndVoice *state, s16* dmem, s32 count, Acmd* list)
{
    Acmd *cmd = list;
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
    SndVoice *voice = state;
    Acmd *book;
    Acmd *move;
    Acmd *clear;

    if (count == 0)
        return cmd;

    unk_0 = 0;

    book = cmd++;
    book->words.w0 = (voice->dc_bookSize & 0xFFFFFF) | 0x0B000000;
    book->words.w1 = K0_TO_PHYS(voice->dc_table->book);

    wraps = (voice->dc_sample + count > voice->dc_loop.end) && (voice->dc_loop.count != 0);

    if (wraps)
        chunk = voice->dc_loop.end - voice->dc_sample;
    else
        chunk = count;

    if (voice->dc_lastsam)
        lead = 0x10 - voice->dc_lastsam;
    else
        lead = 0;

    sample_cnt = chunk - lead;
    if (sample_cnt < 0)
        sample_cnt = 0;

    frames = (sample_cnt + 0xF) >> 4;
    bytes = frames * 9;

    if (wraps) {
        cmd = _n_decodeChunk(cmd, voice, sample_cnt, bytes, *dmem, unk_0, voice->dc_first);

        if (voice->dc_lastsam)
            *dmem = *dmem + voice->dc_lastsam * 2;
        else
            *dmem = *dmem + 0x20;

        voice->dc_lastsam = voice->dc_loop.start & 0xF;
        voice->dc_memin = (s32) voice->dc_table->base + (voice->dc_loop.start >> 4) * 9 + 9;
        voice->dc_sample = voice->dc_loop.start;
        cur_dmem = *dmem;

        while (count > chunk) {
            count -= chunk;
            loop_dmem = (((frames + 1) << 5) + cur_dmem + 0x10) & ~0x1F;
            cur_dmem += chunk * 2;

            if (voice->dc_loop.count != -1 && voice->dc_loop.count != 0)
                voice->dc_loop.count--;

            chunk = (count < voice->dc_loop.end - voice->dc_loop.start) ? count : voice->dc_loop.end - voice->dc_loop.start;

            sample_cnt = chunk - 0x10 + voice->dc_lastsam;
            if (sample_cnt < 0)
                sample_cnt = 0;

            frames = (sample_cnt + 0xF) >> 4;
            bytes = frames * 9;

            cmd = _n_decodeChunk(cmd, voice, sample_cnt, bytes, loop_dmem, unk_0, voice->dc_first | 2);

            move = cmd++;
            move->words.w0 = ((voice->dc_lastsam * 2 + loop_dmem) & 0xFFFFFF) | 0x0A000000;
            move->words.w1 = ((cur_dmem & 0xFFFF) << 16) | ((chunk * 2) & 0xFFFF);
        }

        voice->dc_lastsam = (voice->dc_lastsam + count) & 0xF;
        voice->dc_sample = voice->dc_sample + count;
        voice->dc_memin = voice->dc_memin + frames * 9;
        return cmd;
    }

    chunk = frames << 4;

    over = (voice->dc_memin + bytes) - ((s32) voice->dc_table->base + voice->dc_table->len);
    if (over < 0)
        over = 0;

    skip = over / 9 << 4;

    if (skip > chunk + lead)
        skip = chunk + lead;

    bytes = bytes - over;

    if (skip - (skip & 0xF) < count) {
        partial = 1;

        cmd = _n_decodeChunk(cmd, voice, chunk - skip, bytes, *dmem, unk_0, voice->dc_first);

        if (voice->dc_lastsam)
            *dmem = *dmem + voice->dc_lastsam * 2;
        else
            *dmem = *dmem + 0x20;

        voice->dc_lastsam = (voice->dc_lastsam + count) & 0xF;
        voice->dc_sample = voice->dc_sample + count;
        voice->dc_memin = voice->dc_memin + frames * 9;
    } else {
        voice->dc_lastsam = 0;
        voice->dc_memin = voice->dc_memin + frames * 9;
    }

    if (skip != 0) {
        voice->dc_lastsam = 0;

        if (partial)
            zero_off = (lead + chunk - skip) * 2;
        else
            zero_off = 0;

        clear = cmd++;
        clear->words.w0 = ((*dmem + zero_off) & 0xFFFFFF) | 0x02000000;
        clear->words.w1 = skip * 2;
    }

    return cmd;
}

// func_8002CC9C
s32 n_alLoadParam(SndVoice *arg0, s32 paramID, void *param) {
    SndVoice* f = arg0;

    switch (paramID) {
        case 5:
            f->dc_table = param;
            f->dc_memin = (s32)f->dc_table->base;
            f->dc_sample = 0;
            f->dc_table->len = 9 * (f->dc_table->len / 9);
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

// func_8002CE70
Acmd* _n_decodeChunk(Acmd* ptr, SndVoice* f, s32 tsam, s32 nbytes, s16 outp, s16 inp, u32 flags) {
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
