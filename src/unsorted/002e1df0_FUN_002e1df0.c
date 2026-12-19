#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef struct { u8 pad[0xC]; s32 slot; s32 transfer_phase; } MovieState;
extern void *D_0047093C;
extern s32 build_sofdec_frame_transfer_packet(s32);
extern s32 allocate_16byte_aligned_block(s32);
extern s32 enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
extern void prepare_dual_context_records(u32);

#define PACKET_WORD(offset) (*(volatile u32 *)(packet + (offset)))
#define PACKET_DWORD(offset) (*(volatile u64 *)(packet + (offset)))

void FUN_002e1df0(tcb_record *task)
{
    MovieState *state;
    s32 *phase;
    u8 *packet;
    s32 result = build_sofdec_frame_transfer_packet(((MovieState *)D_0047093C)->slot);
    u32 tag_address;
    (void)task;
    switch (result) {
    case -1:
    case 0:
        return;
    case 1:
        state = D_0047093C;
        phase = &state->transfer_phase;
        if (*phase >= 2) break;
        *phase += 1;
        return;
    case 2:
        state = D_0047093C;
        phase = &state->transfer_phase;
        if (*phase != 1) break;
        *phase = 2;
        return;
    default:
        break;
    }

    /* DMA END tag followed by the stock packed GS register writes. */
    packet = (u8 *)(u32)allocate_16byte_aligned_block(0xA0);
    PACKET_WORD(0x00) = (7u << 28) | 9u;
    PACKET_WORD(0x04) = 0;
    PACKET_WORD(0x10) = 0x8001u;
    PACKET_WORD(0x14) = 0x808B4000u;
    PACKET_DWORD(0x18) = 0xEEEEE8EEULL;
    PACKET_WORD(0x20) = 1;
    PACKET_DWORD(0x28) = 0x46;
    tag_address = (u32)packet & 0x0FFFFFFFu;
    PACKET_WORD(0x30) = 0x30000u;
    PACKET_DWORD(0x38) = 0x47;
    PACKET_WORD(0x50) = 0x80808080u;
    PACKET_DWORD(0x58) = 1;
    PACKET_DWORD(0x60) = 0;
    PACKET_DWORD(0x40) = 0x000006FC007FC00AULL;
    PACKET_DWORD(0x60) = 0;
    PACKET_DWORD(0x68) = 3;
    PACKET_DWORD(0x70) = 0x72007000ULL;
    PACKET_DWORD(0x78) = 5;
    PACKET_DWORD(0x80) = 0x1C002000ULL;
    PACKET_DWORD(0x88) = 3;
    PACKET_DWORD(0x90) = 0x8E009000ULL;
    PACKET_DWORD(0x98) = 5;
    enqueue_dma_transfer(0, 2, 1, 1, tag_address, 0, 0, 0);
    prepare_dual_context_records(2);
}
