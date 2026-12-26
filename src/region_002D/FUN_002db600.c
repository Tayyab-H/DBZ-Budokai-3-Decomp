#include "m2c_prelude.h"
typedef struct { s32 ids[34]; } AudioTable;
typedef union { struct { s16 first; u8 third; } fields; s8 choices[4]; } Selection;
typedef void (*SceneFn)(void);
extern const AudioTable D_00456C80;
extern u16 D_00492FCE[], D_00493086[], D_00492FD2[], D_00493032[], D_0049308A[], D_004930EA[];
extern u16 D_00492FCC[], D_0049302C[], D_00493084[], D_004930E4[];
extern s16 D_00470184;
extern u8 D_00470186;
extern s8 D_004703F4;
extern u8 *D_00470934;
extern f32 D_004E0614[], D_004E0618[];
extern void FUN_002b5fd0(u64, u8);
extern s32 FUN_00143f20(s32, s32, f32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern void FUN_002c0470(s32, const f32 *);
extern void FUN_002c0490(s32, s32);
extern void FUN_002d33b0(s32, s32 *, s32, s32, s32);
extern void FUN_002d2e50(s32);
extern void set_render_record_value(s32, s32, f32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern void request_audio_resource_on_route(s32, s32, s32);
extern void FUN_002da030(void), FUN_002d9a50(void), FUN_002d95f0(void);
extern void FUN_002d9de0(void), FUN_002ddc30(void), FUN_002ddf00(void);

void FUN_002db600(void)
{
    u8 *selection_bytes;
    u8 *third_byte_address;
    Selection selection, *choice;
    f32 position[4];
    AudioTable audio;
    u8 *state = D_00470934;
    u8 *current;
    u32 pressed, repeated, held_or_selection_pair;
    s32 chord;
    f32 advance;
    u8 third;

    pressed = *D_00492FCE | *D_00493086;
    repeated = (*D_00492FD2 | *D_00493032) | (*D_0049308A | *D_004930EA);
    if (pressed & 1) {
        FUN_002b5fd0(0x0080004000040000ULL, 3);
        return;
    }

    held_or_selection_pair = (*D_00492FCC | *D_0049302C) | (*D_00493084 | *D_004930E4);
    if ((held_or_selection_pair & 0x100) && (held_or_selection_pair & 0x200) && (held_or_selection_pair & 0x400) && (held_or_selection_pair & 0x800))
        chord = 1;
    else
        chord = 0;
    if (chord == 1)
        *(s32 *)(state + 0x40C) = 1;
    else
        *(s32 *)(state + 0x40C) = 0;

    if (pressed & 0x4000) {
        FUN_00143f20(0, 0, *D_004E0614);
        if (!(*D_004E0614 <= 0.0f))
            FUN_00143d60(0, 0, 3, 0);
        current = D_00470934;
        position[0] = 415.0f;
        position[1] = 380.0f;
        position[2] = 0.0f;
        position[3] = 1.0f;
        FUN_002c0470(*(s32 *)(current + 0x33C), position);
        FUN_002c0490(*(s32 *)(current + 0x33C), -1);
        *(f32 *)(state + 0x388) = 0.0f;
        *(SceneFn *)(state + 0x350) = FUN_002d9a50;
        *(SceneFn *)(state + 0x348) = FUN_002da030;
        *(s32 *)(state + 0x36C) = 0;
        *(s32 *)(state + 0x35C) = 0;
        *(s32 *)(state + 0x364) = 0;
        *(s32 *)(state + 0x360) = 0;
        set_render_record_value(*(s32 *)(state + 0x38), 1, 0.0f);
        *(s32 *)(state + 0x35C) = 0;
        *(SceneFn *)(state + 0x354) = FUN_002d95f0;
        *(SceneFn *)(state + 0x34C) = FUN_002d9de0;
        *(SceneFn *)(state + 0x344) = FUN_002ddc30;
        return;
    }

    FUN_002d33b0(repeated, (s32 *)(state + 0x37C), 0, 2, 1);
    held_or_selection_pair = D_00470184;
    third = D_00470186;
    *(s16 *)(choice = &selection) = held_or_selection_pair;
    selection_bytes = (u8 *)choice;
    third_byte_address = &third;
    selection_bytes[2] = *third_byte_address;
    if (D_004703F4 != 3)
        advance = 1.0f;
    else
        advance = 1.2f;
    *(f32 *)(state + 0x39C) += advance;
    if (!(*(f32 *)(state + 0x39C) <= 60.0f))
        FUN_002d2e50(selection.choices[*(s32 *)(state + 0x37C)]);
    if (pressed & 0x1000) {
        FUN_00143f20(0, 0, *D_004E0614);
        if (!(*D_004E0614 <= 0.0f))
            FUN_00143d60(0, 0, 5, 0);
        audio = D_00456C80;
        set_audio_route_gain(1, *D_004E0618);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, audio.ids[5] | 0x20000, 0);
        current = D_00470934;
        *(s32 *)(current + 0x360) = 0;
        *(s32 *)(current + 0x368) = 0;
        *(s32 *)(current + 0x388) = 0;
        *(s32 *)(current + 0x37C) = 0;
        *(SceneFn *)(current + 0x344) = FUN_002ddf00;
    }
}
