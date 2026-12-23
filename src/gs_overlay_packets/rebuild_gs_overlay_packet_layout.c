#include "m2c_prelude.h"

extern u8 D_004593E0[], D_00459400[];
extern f32 D_004703D0;
extern u32 D_00470414, D_00470418, D_0047041C, D_00470424, D_00470428;

#define PACKET16(offset) (*(u16 *)(packet + (offset)))
#define PACKET32(offset) (*(u32 *)(packet + (offset)))
#define PACKET64(offset) (*(u64 *)(packet + (offset)))

void rebuild_gs_overlay_packet_layout(void)
{
    u8 *packet;
    u32 i, tiles, destination_left, destination_right;
    u32 destination_top, destination_bottom;
    s32 left, right;
    u32 top, bottom, inverse_top, inverse_bottom;

    top = (u16)(s32)(8.0f * (1.0f - D_004703D0));
    inverse_top = (u16)(16 - top);
    bottom = (u16)((D_00470418 << 4) + top);
    inverse_bottom = (u16)((D_00470418 << 4) + inverse_top);
    destination_top = (0x800U - (D_00470428 >> 1)) << 4;
    destination_bottom = (0x800U + (D_00470428 >> 1)) << 4;
    destination_left = (0x800U - (D_00470424 >> 1)) << 4;
    left = 8;
    tiles = D_00470424 >> 6;
    {
        f32 level = D_004703D0;
        f32 zero = 0.0f;
        if (level != zero) {
            u64 primary_color, secondary_color;
            packet = (u8 *)((u32)D_004593E0 | 0x20000000U);
            PACKET16(0x00) = (D_0047041C >> 6) * 12 + 12;
            PACKET16(0x10) = ((D_0047041C >> 6) * 12 + 11) | 0x8000;
            packet = (u8 *)((u32)D_00459400 | 0x20000000U);
            packet += 0xB0;
            primary_color = 0x3F80000080FFFFFFULL;
            secondary_color = 0x3F80000040FFFFFFULL;
            for (i = 0; i < tiles; i++, packet += 0xC0) {
                right = (s32)(8.0f + (f32)((D_00470414 * (i + 1)) << 4) / (f32)tiles);
                destination_right = destination_left + 0x400;
                PACKET32(0x00) = 0x116;
                PACKET64(0x08) = 0;
                PACKET16(0x10) = left;
                PACKET16(0x12) = top;
                PACKET64(0x18) = 3;
                PACKET16(0x20) = destination_left;
                PACKET16(0x22) = destination_top;
                PACKET32(0x24) = 0;
                PACKET64(0x28) = 0xD;
                PACKET16(0x30) = right;
                PACKET16(0x32) = bottom;
                PACKET64(0x38) = 3;
                PACKET64(0x40) = primary_color;
                PACKET64(0x48) = 1;
                PACKET16(0x50) = destination_right;
                PACKET16(0x52) = destination_bottom;
                PACKET32(0x54) = 0;
                PACKET64(0x58) = 5;
                PACKET32(0x60) = 0x156;
                PACKET64(0x68) = 0;
                PACKET16(0x70) = left;
                PACKET16(0x72) = inverse_top;
                PACKET64(0x78) = 3;
                PACKET16(0x80) = destination_left;
                PACKET16(0x82) = destination_top;
                PACKET32(0x84) = 0;
                PACKET64(0x88) = 0xD;
                PACKET16(0x90) = right;
                PACKET16(0x92) = inverse_bottom;
                PACKET64(0x98) = 3;
                PACKET64(0xA0) = secondary_color;
                PACKET64(0xA8) = 1;
                PACKET16(0xB0) = destination_right;
                PACKET16(0xB2) = destination_bottom;
                PACKET32(0xB4) = 0;
                PACKET64(0xB8) = 5;
                left = right;
                destination_left = destination_right;
            }
        } else {
            u64 primary_color;
            packet = (u8 *)((u32)D_004593E0 | 0x20000000U);
            PACKET16(0x00) = (D_0047041C >> 6) * 4 + 14;
            PACKET16(0x10) = ((D_0047041C >> 6) * 4 + 13) | 0x8000;
            packet = (u8 *)((u32)D_00459400 | 0x20000000U);
            packet += 0xB0;
            primary_color = 0x3F80000080FFFFFFULL;
            PACKET32(0x00) = 0x116;
            PACKET64(0x08) = 0;
            PACKET64(0x10) = primary_color;
            PACKET64(0x18) = 1;
            packet += 0x20;
            for (i = 0; i < tiles; i++, packet += 0x40) {
                PACKET16(0x00) = left;
                PACKET16(0x02) = top;
                PACKET64(0x08) = 3;
                PACKET16(0x10) = destination_left;
                PACKET16(0x12) = destination_top;
                PACKET32(0x14) = 0;
                PACKET64(0x18) = 0xD;
                left = (s32)(8.0f + (f32)((D_00470414 * (i + 1)) << 4) / (f32)tiles);
                destination_left += 0x400;
                PACKET16(0x20) = left;
                PACKET16(0x22) = bottom;
                PACKET64(0x28) = 3;
                PACKET16(0x30) = destination_left;
                PACKET16(0x32) = destination_bottom;
                PACKET32(0x34) = 0;
                PACKET64(0x38) = 5;
            }
        }
    }
}
