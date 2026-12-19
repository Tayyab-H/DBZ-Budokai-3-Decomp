#include "m2c_prelude.h"

typedef __int128 Quadword;

extern s32 allocate_16byte_aligned_block(s32 bytes);
extern s32 enqueue_dma_transfer(u32 queue_id, u32 channel, u32 direction, u32 mode,
                                u32 tag_address, u32 data_address, u32 quadwords, u32 scratch);
extern volatile u32 D_00470414, D_00470418;
extern volatile s8 D_0047044C;

#define PACKET32(offset) (*(volatile u32 *)(packet + (offset)))
#define PACKET64(offset) (*(volatile u64 *)(packet + (offset)))
#define PACKET128(offset) (*(volatile Quadword *)(packet + (offset)))

s32 queue_gs_frame_state_packet(void)
{
    u8 *packet = (u8 *)(u32)allocate_16byte_aligned_block(0x100);
    u32 tag_address;

    /* The first two packet entries are a DMA chain tag and a packed GS tag. */
    PACKET128(0x00) = (Quadword)0x6000000Fu;
    PACKET128(0x10) = 0x000000000000000E100000000000800EULL;

    PACKET32(0x20) = (D_00470414 - 1u) << 16;
    PACKET32(0x24) = (D_00470418 - 1u) << 16;
    PACKET64(0x28) = 0x40;
    PACKET32(0x30) = 0x44;
    PACKET64(0x38) = 0x42;
    PACKET64(0x40) = 0;
    PACKET64(0x48) = 0x4A;
    PACKET32(0x50) = 0x00050002u;
    PACKET64(0x58) = 0x47;

    PACKET32(0x60) = (D_00470414 - 1u) << 16;
    PACKET32(0x64) = (D_00470418 - 1u) << 16;
    PACKET64(0x68) = 0x41;
    PACKET32(0x70) = 0x44;
    PACKET64(0x78) = 0x43;
    PACKET64(0x80) = 0;
    PACKET64(0x88) = 0x4B;
    PACKET32(0x90) = 0x00050002u;
    PACKET64(0x98) = 0x48;
    PACKET64(0xA0) = 0;
    PACKET64(0xA8) = 0x49;
    PACKET64(0xB0) = 0x0000008000000080ULL;
    PACKET64(0xB8) = 0x3B;
    PACKET64(0xC0) = 1;
    PACKET64(0xC8) = 0x1A;
    PACKET64(0xD0) = 0x6071243571603524ULL;
    PACKET64(0xD8) = 0x44;
    PACKET64(0xE0) = (D_0047044C & 2) != 0;
    PACKET64(0xE8) = 0x45;
    PACKET64(0xF0) = 0;
    PACKET64(0xF8) = 0x22;

    tag_address = (u32)packet & 0x0FFFFFFFu;
    return enqueue_dma_transfer(0, 2, 1, 1, tag_address, 0, 0, 0);
}
