#include <stdint.h>

typedef struct EeDmaQueueState {
    int16_t flags;
    int16_t unknown_02;
    int16_t queued_count;
    int16_t read_index;
    int16_t write_index;
    int16_t submitted_count;
} EeDmaQueueState;

extern EeDmaQueueState D_0047E080[2];

extern int disable_interrupts(void);
extern int enable_interrupts(void);
extern int register_dma_queue_handler(uint32_t channel,
                                      int (*handler)(uint32_t, uint32_t),
                                      int32_t priority, uint32_t queue_id);
extern int register_dma_event_handler(uint32_t channel,
                                      int (*handler)(uint32_t),
                                      int32_t priority);
extern int enable_dma_event(uint32_t channel);

int handle_ee_dma_queue_completion(uint32_t channel, uint32_t queue_argument);
int commit_dma_channel_queue_handoff(uint32_t channel);

void register_ee_dma_interrupt_handlers(void)
{
  int event;
  int q;
  int mask;
  int has;
  EeDmaQueueState *s;
  disable_interrupts();
  mask = 1;
  for (event = 0; event < 16; event++, mask <<= 1)
  {
    s = D_0047E080;
    has = 0;
    for (q = 0; q < 2; q++, s++)
    {
      if (s->flags & mask)
      {
        register_dma_queue_handler(event, handle_ee_dma_queue_completion, -1, q);
        has = 1;
      }
    }
    if (has)
    {
      register_dma_event_handler(event, commit_dma_channel_queue_handoff, -1);
      enable_dma_event(event);
    }
  }
  enable_interrupts();
}
