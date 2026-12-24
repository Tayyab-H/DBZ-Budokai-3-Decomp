#include "m2c_prelude.h"

typedef struct RenderCallbackDescriptor {
    s16 kind;
    s16 value;
} RenderCallbackDescriptor;
typedef union RenderCallbackVector {
    u128 aligned;
    f32 f[4];
} RenderCallbackVector;

extern u8 *D_00470570;
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern s32 has_adjacent_minus_one_zero_minus_one_descriptor_pattern(void *);
extern s32 has_adjacent_one_zero_one_descriptor_pattern(void *);
extern s32 has_positive_one_zero_one_descriptor_pattern(void *);
extern s32 has_nonpositive_count_one_zero_one_descriptor_pattern(void *);
extern s32 has_nonpositive_count_minus_one_zero_minus_one_descriptor_pattern(void *);
extern s32 update_character_animation_descriptor_latch(void *);
extern s32 passes_character_render_state_gate(void *);
extern f32 squared_length_xyz(const f32 *);

static inline s32 signed_descriptor_magnitude(s32 value)
{
    s32 result;
    if (value < 0)
        result = -value;
    else
        result = value;
    return result;
}

static inline s32 match_render_callback_descriptor(u8 *animation, s32 kind)
{
    s32 count = *(s32 *)(animation + 0x50);
    RenderCallbackDescriptor *base = (RenderCallbackDescriptor *)(animation + 0xE4);
    RenderCallbackDescriptor *desc;
    s32 value;
    if (count <= 0)
        return 0;
    if (count > 6)
        return 0;
    desc = &base[(u32)*(s32 *)(animation + 0x5C)];
    if (desc->kind != kind)
        return 0;
    value = signed_descriptor_magnitude(desc->value);
    if (value > 6)
        return 0;
    return 1;
}

static inline s32 render_state_below_pair(const u8 *actor)
{
    return *(const s8 *)(actor + 0x1FF8) < 2;
}

static inline s32 current_render_callback_descriptor(u8 *animation)
{
    u32 offset = (u32)*(s32 *)(animation + 0x58);
    offset *= 4u;
    offset += (u32)animation;
    return *(s16 *)(offset + 0x64u);
}

s32 select_character_render_action_callback(u8 *record)
{
    RenderCallbackVector delta;
    u8 *animation = record + 0x1360;
    f32 squared;
    s32 value;
    if (*(s8 *)(record + 0x1FF8) <= 0)
        return 0;
    if (*(s8 *)(record + 0x2013) == 1)
        return 0x29;
    if (*(s8 *)(record + 0x200F) == 1)
        return 0x33;
    if (*(s8 *)(record + 0x2010) == 0) {
        f32 phase;
        if (!(*(f32 *)(record + 0x1A40) <= 0.0f))
            phase = *(f32 *)(record + 0x17D4);
        else
            phase = *(f32 *)(record + 0x17D0);
        if (phase < *(f32 *)(record + 0x17D4) && !render_state_below_pair(record) &&
            has_adjacent_minus_one_zero_minus_one_descriptor_pattern(animation))
            return 4;
    }
    if (!render_state_below_pair(record) &&
        has_adjacent_one_zero_one_descriptor_pattern(animation)) {
        u32 flags;
        u8 *scene = D_00470570;
        if (scene != 0)
            flags = *(u32 *)(scene + 0x8AA8) & 0x800u;
        else
            flags = 0;
        if (flags == 0 && *(s16 *)(record + 0x1FEC) != 0)
            return 0x30;
        scene = D_00470570;
        if (scene != 0)
            flags = *(u32 *)(scene + 0x8AA8) & 0x400u;
        else
            flags = 0;
        if (flags == 0)
            return 0x31;
    }
    if (is_phase_in_window_centered_at_180(*(s32 *)(record + 0x17AC), 120.0f)) {
        if (match_render_callback_descriptor(animation, -1))
            return 8;
        if (match_render_callback_descriptor(animation, 1))
            return 7;
    } else {
        if (match_render_callback_descriptor(animation, -1))
            return 7;
        if (match_render_callback_descriptor(animation, 1))
            return 8;
    }
    if (is_phase_in_window_centered_at_180(*(s32 *)(record + 0x17AC), 145.0f)) {
        if (*(s32 *)(animation + 0x50) > 0 ||
            current_render_callback_descriptor(animation) != 0)
            return 0xD;
    }
    if (passes_character_render_state_gate(record) && *(s32 *)(animation + 0x50) > 0) {
        if (is_phase_in_window_centered_at_180(*(s32 *)(record + 0x17AC), 200.0f))
            return 3;
        return 1;
    }
    {
        u8 *linked = *(u8 **)(record + 0x1354);
        RenderCallbackVector *out = &delta;
        const RenderCallbackVector *a = (const RenderCallbackVector *)(record + 0x680);
        const RenderCallbackVector *b = (const RenderCallbackVector *)(linked + 0x650);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
    }
    delta.f[1] = 0.0f;
    squared = squared_length_xyz(delta.f);
    value = *(s16 *)(*(u8 **)(record + 0x1354) + 0xCAC);
    if (value == 6 || value == 0xB || !(squared < 225.0f)) {
        if (has_positive_one_zero_one_descriptor_pattern(animation))
            return 9;
    }
    if (*(s16 *)(record + 0xCAC) != 0xB) {
        if (squared < 19600.0f && update_character_animation_descriptor_latch(animation))
            return 0xB;
    } else {
        if (squared < 22500.0f && update_character_animation_descriptor_latch(animation))
            return 0xB;
    }
    if (has_nonpositive_count_one_zero_one_descriptor_pattern(animation))
        return 5;
    if (has_nonpositive_count_minus_one_zero_minus_one_descriptor_pattern(animation))
        return 6;
    {
        u32 row_offset;
        u32 row_address;
        row_offset = (u32)*(s32 *)(animation + 0x58) * sizeof(RenderCallbackDescriptor);
        row_address = row_offset + (u32)animation;
        value = *(s16 *)(row_address + 0x64u);
    }
    if (value > 0)
        return 2;
    if (value < 0)
        return 3;
    return 0;
}
