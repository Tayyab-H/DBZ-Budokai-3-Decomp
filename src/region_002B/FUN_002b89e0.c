#include "m2c_prelude.h"
#include <stddef.h>

/* Both local tables are complete copies in the retail function: an 8-byte pair and
 * a 48-byte, quadword-aligned bank. The stored items are 32-bit resource numbers. */
typedef struct { s32 id[2]; } SoundPair;
typedef union { s128 quad[3]; s32 id[12]; } SoundBank;
typedef struct {
    u8 prefix[0x54];
    void *display;
    s32 route;
    u8 selected, bank, index, count;
    u8 gap60, phase, pad62[6];
    f32 timer;
} MenuAudio;
typedef char MenuAudio_check[(offsetof(MenuAudio, index)==0x5e && offsetof(MenuAudio, phase)==0x61 &&
                             offsetof(MenuAudio,timer)==0x68 && sizeof(SoundPair)==8 && sizeof(SoundBank)==48) ? 1 : -1];
typedef void (*MenuCallback)(u8 *);

extern SoundPair D_00470110;
extern SoundBank D_00455370;
extern u8 *D_0047090C;
extern s32 D_00470704, D_0047070C, D_00470708, D_00470238;
extern f32 D_004703BC, D_004E0618[];
void set_resource_translation_context(u8 *, s32);
void FUN_002b7690(u8 *);
void flush_render_queue_records(void);
void FUN_002c0490(void *, s64);
s32 request_audio_resource_on_route(s32, u32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(int, char);
void FUN_002b85f0(u8 *);

void FUN_002b89e0(u8 *task)
{
    SoundBank table;
    SoundPair small;
    f32 timer;
    MenuAudio *state = *(MenuAudio **)(task + 0x30);
    u8 *resource = *(u8 **)(D_0047090C + 0x0c);
    s32 id, offset;
    MenuCallback next;

    D_00470704 = (s32)resource;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x1000);
    D_00470238 = 0;
    FUN_002b7690((u8 *)state);
    flush_render_queue_records();

    timer = state->timer - D_004703BC;
    state->timer = timer;
    if (timer <= 0.0f) {
        state->phase = 8;
        FUN_002c0490(state->display, (s16)(state->index + 3));
        small = D_00470110;
        table = D_00455370;
        offset = 0;
        if (state->bank < 3) {
            id = small.id[state->index];
        } else {
            offset = 3;
            id = table.id[state->index];
        }
        state->route = request_audio_resource_on_route(1, (u32)id | 0x20000, 0);
        set_audio_route_gain(state->route, D_004E0618[0]);
        set_audio_route_state(state->route, 0);
        id = state->index + offset + 1;
        state->selected = id;
        if (FUN_002b85f0 == 0) {
            next = 0;
        } else {
            next = FUN_002b85f0;
        }
        *(MenuCallback *)(task + 0x1C) = next;
    }
}
