#include <stdint.h>

extern int enqueue_dma_transfer(uint32_t queue_id, uint32_t channel,
                               uint32_t direction, uint32_t mode,
                               uint32_t tadr, uint32_t madr,
                               uint32_t qwc, uint32_t channel_register_0x80);
extern void wait_for_dma_queue_idle(uint32_t queue_id);

/* 0x00140C50: queue one EE-memory-to-SPR transfer on toSPR channel 9. */
void queue_to_spr_dma_transfer(uint32_t spr_address,
                               const void *memory_source,
                               uint32_t quadword_count,
                               int wait_for_queue_idle);


/* 0x00140CC0: queue one SPR-to-EE-memory transfer on fromSPR channel 8. */
void queue_from_spr_dma_transfer(void *memory_destination,
                                 uint32_t spr_address,
                                 uint32_t quadword_count,
                                 int wait_for_queue_idle)
{
    (void)enqueue_dma_transfer(1u, 8u, 0u, 0u, 0u,
                               (uint32_t)(uintptr_t)memory_destination,
                               quadword_count, spr_address);

    if (wait_for_queue_idle != 0)
        wait_for_dma_queue_idle(1u);
}
