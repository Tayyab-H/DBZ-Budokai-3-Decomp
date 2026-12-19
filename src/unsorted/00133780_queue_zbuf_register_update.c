#include "m2c_prelude.h"

typedef __int128 Quadword;
extern s32 allocate_16byte_aligned_block(s32 bytes);
extern s32 enqueue_dma_transfer(u32 queue_id, u32 channel, u32 direction, u32 mode,
                                u32 tag, u32 data, u32 quadwords, u32 scratch);
extern volatile s8 D_0047045C;
extern volatile u32 D_00470490;

#define PACKET32(offset) (*(volatile u32 *)(packet + (offset)))
#define PACKET64(offset) (*(volatile u64 *)(packet + (offset)))
#define PACKET128(offset) (*(volatile Quadword *)(packet + (offset)))

void queue_zbuf_register_update(u32 context_selector, u32 update_mask)
{
    u8 *packet;
    u32 format_bits;

    if (context_selector != 2u) {
        packet = (u8 *)(u32)allocate_16byte_aligned_block(0x30);
        PACKET64(0x00) = 0x60000002ULL;
        PACKET64(0x08) = 0x5000000213000000ULL;
        PACKET128(0x10) = 0x000000000000000E1000000000008001ULL;
        format_bits = (u32)(s32)D_0047045C << 24;
        PACKET32(0x20) = D_00470490 | format_bits;
        PACKET32(0x24) = update_mask;
        PACKET64(0x28) = (u64)(s64)(s32)(context_selector + 0x4Eu);
        enqueue_dma_transfer(0, 1, 1, 1, (u32)packet & 0x0FFFFFFFu, 0, 0, 0);
    } else {
        packet = (u8 *)(u32)allocate_16byte_aligned_block(0x40);
        PACKET64(0x00) = 0x60000003ULL;
        PACKET64(0x08) = 0x5000000313000000ULL;
        PACKET128(0x10) = 0x000000000000000E1000000000008002ULL;
        format_bits = (u32)(s32)D_0047045C << 24;
        PACKET32(0x20) = D_00470490 | format_bits;
        PACKET32(0x24) = update_mask;
        PACKET64(0x28) = 0x4E;
        format_bits = (u32)(s32)D_0047045C << 24;
        PACKET32(0x30) = D_00470490 | format_bits;
        PACKET32(0x34) = update_mask;
        PACKET64(0x38) = 0x4F;
        enqueue_dma_transfer(0, 1, 1, 1, (u32)packet & 0x0FFFFFFFu, 0, 0, 0);
    }
}
