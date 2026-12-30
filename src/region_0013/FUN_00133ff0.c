#include "m2c_prelude.h"

extern void flush_render_packet_batch(void);
extern s32 append_cached_render_state_packet(u8 **, u32, u32);
extern u8 D_00459200[], D_00459210[];
extern f32 D_003F01E0[], D_003F01E4[], D_003F01E8[], D_003F01EC[];
extern f32 D_0046FD28, D_0046FD2C, D_0046FD30, D_00470258;
extern u32 D_0046FD18, D_0046FD20, D_00470250, D_00470254;
extern u32 D_0047025C, D_00470260, D_00470264, D_00470270, D_00470274;
extern u32 D_00470288, D_00470290, D_00470294, D_00470298, D_0047029C;
extern u8 *D_00470228, *D_00470278, *D_0047027C, *D_00470280, *D_00470284, *D_0047028C;

#define AT32(base, offset) (*(u32 *)((base) + (offset)))
#define AT64(base, offset) (*(u64 *)((base) + (offset)))
#define ATF(base, offset) (*(f32 *)((base) + (offset)))

void FUN_00133ff0(u32 enable, u32 flags, const f32 *color, u64 blend)
{
    u8 *cursor;
    u8 *packet;
    f32 *packet_color;
    u32 mask, retained, feature_bits, command_word;
    flush_render_packet_batch();
    if (D_00470254 != 0) {
        mask = D_0046FD20 | 0x80;
        retained = ~D_0046FD20 & D_00470250;
    } else {
        mask = D_0046FD20 & ~0x80U;
        retained = (~mask & D_00470250) & ~0x80U;
    }
    flags = retained | (flags & mask);
    if (color == NULL) {
        switch (flags & 0x700) {
        case 0x300:
            flags &= ~0x700U;
            flags |= 0x200;
            break;
        case 0x200:
        case 0x400:
            break;
        default:
            flags &= ~0x700U;
            flags |= 0x400;
            break;
        }
    }

    D_00470274 = flags;
    cursor = D_00470228;
    D_00470278 = cursor;
    append_cached_render_state_packet(&cursor, 3, flags);

    {
        u8 *matrix = D_00459210;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf28, 0(matrix)
            sqc2 vf29, 16(matrix)
            sqc2 vf30, 32(matrix)
            sqc2 vf31, 48(matrix)
        }
    }
    D_00470284 = cursor;
    AT32(cursor, 0) = 0x1000001E;
    AT32(cursor, 4) = 0;
    AT32(cursor, 8) = 0;
    AT32(cursor, 12) = 0;
    cursor += 0x10;

    {
        u8 *destination;
        const u8 *source;
        u32 groups;
        source = D_00459200;
        destination = cursor;
        groups = 7;
        /* VU0 macro code */
    asm {
      lqc2 vf1, 0(source)
      lqc2 vf2, 0x10(source)
    loop:
      addiu groups, groups, -1
      lqc2 vf3, 0x20(source)
      lqc2 vf4, 0x30(source)
      sqc2 vf1, 0(destination)
      sqc2 vf2, 0x10(destination)
      sqc2 vf3, 0x20(destination)
      sqc2 vf4, 0x30(destination)
      lqc2 vf1, 0x40(source)
      lqc2 vf2, 0x50(source)
      addiu source, source, 0x40
      addiu destination, destination, 0x40
      bnez groups, loop
      nop
      sqc2 vf1, 0(destination)
      sqc2 vf2, 0x10(destination)
    }
    }

    cursor += 0x1E0;
    packet = cursor;
    AT32(packet, 0x00) = 0x1000000B;
    AT32(packet, 0x04) = 0;
    AT32(packet, 0x08) = 0;
    AT32(packet, 0x0C) = 0;
    AT64(packet, 0x10) = 0x6C05403001000404ULL;
    feature_bits = 0;
    if (flags & 0x10) {
        feature_bits |= 8;
    }
    command_word = 0x41;
    if (flags & 0x8080) {
        feature_bits |= 0x20;
    }
    if (flags & 0x800) {
        feature_bits |= 0x40;
    }
    feature_bits |= (feature_bits << 15) | 0x20004000U;
    AT32(packet, 0x20) = command_word;
    AT32(packet, 0x30) = command_word;
    AT32(packet, 0x40) = command_word;
    ATF(packet, 0x44) = 0.5f;
    command_word = 0x8000;
    AT32(packet, 0x18) = command_word;
    AT32(packet, 0x1C) = feature_bits | 0x8000;
    AT32(packet, 0x28) = command_word;
    AT32(packet, 0x2C) = feature_bits | 0x10000;
    AT32(packet, 0x38) = command_word;
    AT32(packet, 0x3C) = feature_bits | 0x8000;

    packet_color = (f32 *)(packet + 0x48);
    switch (flags & 0x700) {
    case 0x300:
        packet_color[0] = 255.0f * (color[0] * D_003F01E0[0]);
        packet_color[1] = 255.0f * (color[1] * D_003F01E4[0]);
        packet_color[2] = 255.0f * (color[2] * D_003F01E8[0]);
        packet_color[3] = 128.0f * (color[3] * D_003F01EC[0]);
        break;
    case 0x200:
        packet_color[0] = 255.0f * D_003F01E0[0];
        packet_color[1] = 255.0f * D_003F01E4[0];
        packet_color[2] = 255.0f * D_003F01E8[0];
        packet_color[3] = 128.0f * D_003F01EC[0];
        break;
    case 0x400:
        packet_color[0] = 255.0f;
        packet_color[1] = 255.0f;
        packet_color[2] = 255.0f;
        packet_color[3] = 128.0f;
        break;
    default:
        packet_color[0] = 255.0f * color[0];
        packet_color[1] = 255.0f * color[1];
        packet_color[2] = 255.0f * color[2];
        packet_color[3] = 128.0f * color[3];
        break;
    }

    if ((flags & 0x8080) == 0) {
        AT32(packet, 0x58) = 0;
    } else if (flags & 0x80) {
        ATF(packet, 0x58) = D_00470258;
        ATF(packet, 0x5C) = D_0046FD30;
        ATF(packet, 0x60) = D_0046FD2C;
        ATF(packet, 0x64) = D_0046FD28;
        AT32(packet, 0xB0) = D_0047025C;
    } else if (flags & 0x8000) {
        AT32(packet, 0x58) = D_00470260;
        AT32(packet, 0xB0) = D_00470264;
    }
    AT32(packet, 0x68) = 0;
    AT32(packet, 0x6C) = 0x50000005;
    AT64(packet, 0x70) = 0x1000000000008004ULL;
    AT64(packet, 0x78) = 0xE;
    AT64(packet, 0x80) = 1;
    AT64(packet, 0x88) = 0x46;
    if (flags & 0x1000) {
        AT32(packet, 0x90) = D_0046FD18 | 1;
    } else {
        AT32(packet, 0x90) = D_0046FD18;
    }
    AT64(packet, 0x98) = 0x47;
    AT64(packet, 0xA0) = blend;
    AT64(packet, 0xA8) = 0x42;
    AT64(packet, 0xB8) = 0x3D;
    cursor = packet + 0xC0;
    D_00470280 = cursor;
    D_0047027C = cursor + 0x10;
    if (D_00470288 != 0) {
        AT32(cursor, 0x00) = 0x10000003;
        if (D_0047028C == NULL) {
            D_0047028C = D_00470278;
        }
    } else {
        AT32(cursor, 0x00) = 0x60000003;
    }
    AT32(cursor, 0x04) = 0;
    AT32(cursor, 0x08) = 0;
    AT32(cursor, 0x0C) = 0;
    AT32(cursor, 0x10) = 0;
    AT32(cursor, 0x14) = 0;
    AT64(cursor, 0x18) = 0x6C01C00001000404ULL;
    if (enable != 0) {
        AT32(cursor, 0x20) = 1;
    } else {
        AT32(cursor, 0x20) = 0;
    }
    AT32(cursor, 0x24) = 0;
    AT32(cursor, 0x30) = 0x14000008;
    AT32(cursor, 0x34) = 0;
    AT32(cursor, 0x38) = 0;
    AT32(cursor, 0x3C) = 0;
    cursor += 0x40;
    D_00470270 = 3;
    D_00470290 = 3;
    D_00470294 = 1;
    D_00470298 = 0;
    D_0047029C = enable;
    D_00470228 = cursor;
}
