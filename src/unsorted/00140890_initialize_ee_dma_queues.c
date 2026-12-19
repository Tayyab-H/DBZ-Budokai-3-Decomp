#include <stdint.h>
typedef struct EeDmaQueueState {
 uint16_t interrupt_registration_flags;
 uint16_t unknown_02;
 int16_t queued_count, read_index, write_index, submitted_count;
} EeDmaQueueState;
typedef struct EeDmaTransfer { uint32_t channel, chcr, tadr, madr, qwc, channel_register_0x80; } EeDmaTransfer;
extern volatile EeDmaQueueState D_0047E080[2];
extern volatile int32_t D_004704B0[2];
extern volatile int8_t D_0047E040[16];
extern volatile int8_t D_0047E050[16];
extern volatile int8_t D_0047E060[16];
extern volatile int8_t D_0047E070[16];
extern volatile int32_t D_0047030C;
extern EeDmaTransfer * volatile D_00470310[2];
extern void *calloc_00124940(uint32_t, uint32_t);
extern void configure_ee_dma_queue(uint32_t, uint16_t);
extern void register_ee_dma_interrupt_handlers(void);
void initialize_ee_dma_queues(uint32_t ring_capacity, int32_t install_default_handlers)
{
  int32_t channel;
  for (channel = 0; channel < 2; ++channel)
  {
    D_0047E080[channel].interrupt_registration_flags = 0;
    D_004704B0[channel] = -1;
  }

  for (channel = 0; channel < 16; ++channel)
  {
    D_0047E040[channel] = -1;
    D_0047E050[channel] = -1;
    D_0047E060[channel] = -1;
    D_0047E070[channel] = -1;
  }

  D_0047030C = ring_capacity;
  for (channel = 0; channel < 2; ++channel)
  {
    EeDmaTransfer *ring = calloc_00124940(0x40, ring_capacity * sizeof(EeDmaTransfer));
    D_00470310[channel] = ring;
  }

  if (install_default_handlers)
  {
    configure_ee_dma_queue(0, 6);
    configure_ee_dma_queue(1, 0x300);
    register_ee_dma_interrupt_handlers();
  }
}


