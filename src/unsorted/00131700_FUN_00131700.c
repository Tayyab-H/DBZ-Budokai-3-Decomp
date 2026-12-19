#include "m2c_prelude.h"

typedef union {
    struct { f32 r, g, b, a; } channel;
    u128 quadword;
} FadeColor;

extern s32 allocate_16byte_aligned_block(s32 bytes);
extern s32 enqueue_dma_transfer(u32 queue_id, u32 channel, u32 direction, u32 mode,
                                u32 tag_address, u32 data_address, u32 quadwords, u32 scratch);
extern s32 D_004703B0;
extern s8 D_00470408, D_00470454, D_0047045C, D_004704A8;
extern u32 D_00470414, D_00470418, D_0047041C, D_00470424, D_00470428;
extern u32 D_00470484, D_00470490;
typedef union {
    struct { u16 page : 9; u16 unused : 7; } frame;
    u8 storage[368];
} PrimaryFramebufferState;
typedef union {
    struct { u16 page : 9; u16 unused : 7; } frame;
    u8 storage[352];
} AlternateFramebufferState;
extern PrimaryFramebufferState D_0047E5A0;
extern AlternateFramebufferState D_0047E710;

#define PACKET32(offset) (*(u32 *)(packet + (offset)))
#define PACKET64(offset) (*(u64 *)(packet + (offset)))
#define PACKET128(offset) (*(u128 *)(packet + (offset)))

s32 FUN_00131700(const void *input)
{
    FadeColor rgba;
    u32 texture_bank;
    u8 *packet;
    u32 packed_r;
    u32 packed_rg;
    u32 packed_rgb;

    if (D_004704A8 != 0) {
        if (D_00470408 == 1) {
            if (D_004703B0 != 0)
                texture_bank = ((u32)D_0047E5A0.frame.page & 0x1ffu) << 5;
            else
                texture_bank = ((u32)D_0047E710.frame.page & 0x1ffu) << 5;
        } else {
            texture_bank = D_00470484 << 5;
        }
    } else {
        texture_bank = D_00470484 << 5;
    }

    {
        f32 scale_r = 128.0f;
        f32 scale_g = 128.0f;
        f32 scale_b = 128.0f;
        f32 scale_a = 128.0f;
        u32 bits_r;
        u32 bits_g;
        u32 bits_b;
        u32 bits_a;
        FadeColor *out = &rgba;
        /* VU0 macro code */
        asm volatile {
            mfc1 bits_r, scale_r
            mfc1 bits_g, scale_g
            mfc1 bits_b, scale_b
            mfc1 bits_a, scale_a
            lqc2 vf5, 0(input)
            qmtc2 bits_r, vf1
            qmtc2 bits_g, vf2
            qmtc2 bits_b, vf3
            qmtc2 bits_a, vf4
            vmulx.x vf5, vf5, vf1x
            vmulx.y vf5, vf5, vf2x
            vmulx.z vf5, vf5, vf3x
            vmulx.w vf5, vf5, vf4x
            sqc2 vf5, 0(out)
        }
    }

    {
        FadeColor *dst = &rgba;
        const FadeColor *src = &rgba;
        f32 upper = 255.0f;
        u32 bits;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            mfc1 bits, upper
            qmtc2 bits, vf2
            vminix.xyzw vf1, vf1, vf2x
            sqc2 vf1, 0(dst)
        }
    }
    {
        FadeColor *dst = &rgba;
        const FadeColor *src = &rgba;
        f32 lower = 0.0f;
        u32 bits;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            mfc1 bits, lower
            qmtc2 bits, vf2
            vmaxx.xyzw vf1, vf1, vf2x
            sqc2 vf1, 0(dst)
        }
    }

    packet = (u8 *)(u32)allocate_16byte_aligned_block(0x100);

    /* One arena-owned DMA chain and its packed GS payload. */
    PACKET128(0x00) = 0x5000000F13000000000000006000000FULL;
    PACKET128(0x10) = 0x000000000000000E10AB40000000800EULL;
    PACKET32(0x20) = 0;
    PACKET32(0x24) = 1;
    PACKET64(0x28) = 0x4E;
    PACKET32(0x30) = 0x80;
    PACKET32(0x34) = 0x80;
    PACKET64(0x38) = 0x3B;
    PACKET32(0x40) = 1;
    PACKET32(0x44) = 0;
    PACKET64(0x48) = 0x14;
    {
        u32 mode = (u32)D_00470454 << 20;
        u32 base = (D_00470424 >> 6) << 14;
        PACKET32(0x50) = mode | (texture_bank | base) | 0xa8000000u;
    }
    PACKET32(0x54) = 2;
    PACKET64(0x58) = 6;
    PACKET32(0x60) = ((D_0047041C - 1u) << 14) | 0xAu;
    PACKET32(0x64) = (D_00470428 - 1u) << 2;
    PACKET64(0x68) = 8;
    PACKET32(0x70) = 0x30002;
    PACKET64(0x78) = 0x47;
    PACKET64(0x80) = 0x44;
    PACKET64(0x88) = 0x42;

    packed_r = (u32)rgba.channel.r;
    packed_rg = packed_r | ((u32)rgba.channel.g << 8);
    packed_rgb = ((u32)rgba.channel.b << 16) | packed_rg;
    PACKET32(0x90) = ((u32)rgba.channel.a << 24) | packed_rgb;
    PACKET32(0x94) = 0x3f800000u;
    PACKET64(0x98) = 1;
    PACKET32(0xA0) = 0;
    PACKET64(0xA8) = 3;
    PACKET32(0xB0) = ((0x800u - (D_00470414 >> 1)) << 4) | ((0x800u - (D_00470418 >> 1)) << 20);
    PACKET64(0xB8) = 5;
    PACKET32(0xC0) = (D_0047041C << 4) | (D_00470428 << 20);
    PACKET64(0xC8) = 3;
    PACKET32(0xD0) = ((((D_00470414 >> 1) + 0x7ffu) << 4) | 0xAu) |
                     (((((D_00470418 >> 1) + 0x7ffu) << 4) | 0xAu) << 16);
    PACKET64(0xD8) = 5;
    PACKET32(0xE0) = 0x50002;
    PACKET64(0xE8) = 0x47;
    {
        u32 mode = (u32)D_0047045C << 24;
        PACKET32(0xF0) = D_00470490 | mode;
    }
    PACKET32(0xF4) = 0;
    PACKET64(0xF8) = 0x4E;

    return enqueue_dma_transfer(0, 1, 1, 1, (u32)packet & 0x0fffffffu, 0, 0, 0);
}
