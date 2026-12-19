#include "m2c_prelude.h"

extern u8 D_0058BBB0[];
u32 advance_pseudorandom_state(s32);

s32 roll_character_animation_response_variant(u8 *character)
{
    u8 *linked = *(u8 **)(character + 0x1354);
    u8 *row = D_0058BBB0 + *(s32 *)(character + 0x1350) * 0xC0;
    u8 *linked_row = D_0058BBB0 + *(s32 *)(linked + 0x1350) * 0xC0;
    u8 *descriptor = *(u8 **)(row + 8);
    s32 result = 0;
    s32 value;
    s32 scale;
    if (*(s8 *)(row + 0xB5))
        value = *(u16 *)(descriptor + 0x132);
    else
        value = *(u16 *)(descriptor + 0x12E);
    if (!*(s8 *)(linked_row + 0xA4))
        scale = 0x140;
    else {
        scale = (s32)(*(u16 *)(descriptor + 0x130) << 8) >> 8;
        if (!*(s8 *)(row + 0xA4))
            scale >>= 1;
    }
    if (*(s16 *)(row + 0xBE) > 0)
        scale >>= 2;
    scale = (((value * scale) >> 8) * 100) >> 8;
    if ((advance_pseudorandom_state(0x20) / 10u) % 100u < (u32)scale)
        result = ((advance_pseudorandom_state(0x20) / 10u) & 1) + 1;
    return result;
}
