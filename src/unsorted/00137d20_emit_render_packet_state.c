#include "m2c_prelude.h"

extern u8 *D_00470228;
extern s32 D_00470270, D_00470290, D_00470294, D_00470298, D_0047029C;
extern u8 *D_0047027C;
extern u64 D_0047CA10[];
extern u128 D_0047CA20[];

void emit_render_packet_state(s32 mode)
{
    u8 *packet;
    u64 tag;

    packet = D_00470228;
    if (mode == -1)
        mode = D_0047029C;
    else
        D_0047029C = mode;

    switch (D_00470270) {
    case 0:
        break;
    case 2:
        tag = D_0047CA10[0] & ~(u64)7;
        if (mode != 0)
            tag |= 2;
        else
            tag |= 1;
        goto emit_tag;
    case 6:
        tag = D_0047CA10[0] & ~(u64)7;
        switch (mode) {
        case 1: tag |= 4; break;
        case 2: tag |= 5; break;
        case 0:
        default: tag |= 3; break;
        }
        emit_tag:
        *(u64 *)(packet + 0x00) = tag;
        *(u64 *)(packet + 0x08) = 0;
        *(u128 *)(packet + 0x10) = D_0047CA20[0];
        D_00470228 = packet + 0x20;
        D_00470290 = (s32)((u32)D_00470290 + 2);
        D_00470294 = (s32)((u32)D_00470294 + 2);
        D_00470298 = (s32)((u32)D_00470298 + 2);
        break;
    default: {
        u8 *previous = D_0047027C;
        *(s8 *)(previous + 0x0E) = (s8)D_00470294;
        *(s32 *)(previous + 0x14) = D_00470298;
        *(u32 *)(packet + 0x00) = 0;
        *(u32 *)(packet + 0x04) = 0;
        *(u64 *)(packet + 0x08) = 0x6C01C00000000000ULL;
        *(s32 *)(packet + 0x10) = mode;
        *(u32 *)(packet + 0x14) = 0;
        *(u32 *)(packet + 0x20) = 0x14000008;
        *(u32 *)(packet + 0x24) = 0;
        *(u32 *)(packet + 0x28) = 0;
        *(u32 *)(packet + 0x2C) = 0;
        D_00470228 = packet + 0x30;
        D_00470290 = (s32)((u32)D_00470290 + 3);
        D_00470294 = 1;
        D_00470298 = 0;
        D_0047027C = packet;
        break;
    }
    }
}
