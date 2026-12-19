#include <stdint.h>

/*
 * The EE DMA queue subsystem at 0x00140890..0x00141278.
 * The game maintains two logical queues, each with 24-byte transfer records.
 * Queue depth is configured at 0x0047030C; the enqueue/dequeue index mask
 * implies a power-of-two depth. The state and ring-pointer table addresses
 * are retained from the listing. Owner names for the surrounding subsystem
 * have not yet been established.
 *
 * This is behavior-level source. The small SYNC wrapper records the target's
 * write-order barrier; this helper does not claim a separate target address.
 */

typedef struct EeDmaQueueState {
    uint16_t interrupt_registration_flags; /* 0x0047E080 + queue * 12 */
    uint16_t unknown_02;
    int16_t queued_count;                    /* +0x04 */
    int16_t read_index;                      /* +0x06 */
    int16_t write_index;                     /* +0x08 */
    int16_t submitted_count;                 /* +0x0A */
} EeDmaQueueState;

typedef struct EeDmaTransfer {
    uint32_t channel;
    uint32_t chcr;
    uint32_t tadr;
    uint32_t madr;
    uint32_t qwc;
    uint32_t channel_register_0x80;
} EeDmaTransfer;

#define EE_DMA_QUEUE_STATE ((volatile EeDmaQueueState *)(uintptr_t)0x0047E080u)
#define EE_DMA_RING_POINTERS \
    ((volatile EeDmaTransfer * volatile *)(uintptr_t)0x00470310u)
#define EE_DMA_QUEUE_CAPACITY (*(volatile int32_t *)(uintptr_t)0x0047030Cu)
#define EE_DMA_CHANNEL_QUEUE_OWNER ((volatile int8_t *)(uintptr_t)0x0047E040u)
#define EE_DMA_CHANNEL_GATE ((volatile int8_t *)(uintptr_t)0x0047E050u)
#define EE_DMA_CHANNEL_STATE_60 ((volatile uint8_t *)(uintptr_t)0x0047E060u)
#define EE_DMA_CHANNEL_STATE_70 ((volatile uint8_t *)(uintptr_t)0x0047E070u)
#define EE_DMA_QUEUE_ACTIVE ((volatile int32_t *)(uintptr_t)0x004704B0u)
#define EE_DMAC_CHANNEL_REGISTERS \
    ((volatile uint32_t * volatile *)(uintptr_t)0x003F08D0u)
#define EE_DMAC_STAT (*(volatile uint32_t *)(uintptr_t)0x1000E010u) /* D_STAT; write 1 to clear CIS[channel] */

extern int disable_interrupts(void);
extern int enable_interrupts(void);
extern void *allocate_aligned_heap_block(uint32_t alignment, uint32_t size);
extern void format_deci2_debug_output(const char *format, ...);
extern int register_dma_queue_handler(uint32_t channel,
                                      int (*handler)(uint32_t, uint32_t),
                                      int32_t priority, uint32_t queue_id);
extern int register_dma_event_handler(uint32_t channel,
                                      int (*handler)(uint32_t),
                                      int32_t priority);
extern int enable_dma_event(uint32_t channel);

int handle_ee_dma_queue_completion(uint32_t channel, uint32_t queue_argument);
int commit_dma_channel_queue_handoff(uint32_t channel);

asm void ee_dma_write_sync(void);


/* Target 0x00140A10: configure one queue's interrupt mask and clear its ring
 * counters and indices. */
void configure_ee_dma_queue(uint32_t queue_id, uint16_t interrupt_mask);


/* Target 0x00140A50: install per-queue completion handlers for each selected
 * DMA event, then install the common channel handoff and enable that event. */
void register_ee_dma_interrupt_handlers(void);


/* Target 0x00140890: initialize two queue records, allocate their 24-byte
 * transfer rings, and optionally configure the built-in queue event masks.
 * The queue counters are cleared only through configure_ee_dma_queue when
 * default handler installation is requested. */
void initialize_ee_dma_queues(uint32_t ring_capacity,
                              int32_t install_default_handlers);


/* 0x00140B50: log pending work, then clear one queue's counters and indices. */
void reset_ee_dma_queue_state(uint32_t queue_id);


/* 0x00140EF0: start the head record if both queue and channel are available. */
int start_queued_dma_transfer(uint32_t queue_id, uint32_t channel);


/* Target 0x00141070: retire a completed transfer, continue the same channel
 * when possible, otherwise start the next channel at this queue's head. */
int handle_ee_dma_queue_completion(uint32_t channel, uint32_t queue_argument);


/* Target 0x00141230: commit the completion callback's channel-owner handoff. */
int commit_dma_channel_queue_handoff(uint32_t channel);


/*
 * 0x00140D30: append a DMA register set to a logical queue. The target uses
 * a0-a3 and t0-t3 for these eight 32-bit arguments. Direction and mode are
 * masked into CHCR bits 0 and 2..3; TTE and STR bits (0x140) are always set.
 */
int enqueue_dma_transfer(uint32_t queue_id, uint32_t channel, uint32_t direction, uint32_t mode, uint32_t tadr, uint32_t madr, uint32_t qwc, uint32_t channel_register_0x80)
{
  extern EeDmaQueueState D_0047E080[];
  extern int32_t D_0047030C;
  extern EeDmaTransfer *D_00470310[2];
  extern int8_t D_0047E040[16];
  EeDmaQueueState *state = &D_0047E080[queue_id];
  EeDmaTransfer *ring;
  EeDmaTransfer *transfer;
  int16_t index;

  disable_interrupts();
  if (state->queued_count >= D_0047030C)
  {
    enable_interrupts();
    return -1;
  }
  index = state->write_index;
  ring = D_00470310[queue_id];
  transfer = &ring[index];
  transfer->channel = channel;
  transfer->chcr = ((direction & 1u) | ((mode & 3u) << 2)) | 0x140u;
  transfer->tadr = tadr;
  transfer->madr = madr;
  transfer->qwc = qwc;
  transfer->channel_register_0x80 = channel_register_0x80;
  state->write_index = (state->write_index + 1) & (D_0047030C - 1);
  state->queued_count = (int16_t) (state->queued_count + 1);
  state->submitted_count = (int16_t) (state->submitted_count + 1);
  if (((state->queued_count == 1) && (D_0047E040[channel] == -1)) && (start_queued_dma_transfer(queue_id, channel) != -1))
  {
    D_0047E040[(int32_t)channel] = queue_id;
  }
  enable_interrupts();
  return 0;

}


