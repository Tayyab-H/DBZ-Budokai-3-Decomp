#include <stdint.h>
#include "tcb_scheduler.h"

struct tcb_record {
    char name[0x10];
    uint32_t match_mask;
    uint32_t match_value;
    uint32_t priority;
    int32_t frame_callback;
    int32_t retire_callback;
    tcb_record *previous;
    tcb_record *next;
    uint32_t header_marker;
    uint32_t word_30;
    uint32_t word_34;
    uint32_t word_38;
    uint32_t word_3c;
    uint8_t payload[];
};

typedef void (*tcb_callback)(tcb_record *record);

extern tcb_record *D_0047E458[];
extern tcb_record D_0047E470;
extern uint32_t D_0047035C;
extern volatile uint32_t D_10000000[];

void unlink_tcb_record(tcb_record *record);

void run_tcb_list_frame(void)
{
  tcb_record *record;
  volatile int32_t *new_var;
  for (record = D_0047E458[0]; record != (&D_0047E470); record = record->next)
  {
    volatile uint32_t start;
    volatile int32_t *p;
    start = D_10000000[0];
    if (record->frame_callback > 0)
    {
      ((tcb_callback) (*((volatile int32_t *) (&record->frame_callback))))(record);
    }
    new_var = (volatile int32_t *) record->payload;
    p = new_var;
    p = (volatile int32_t *) (((uint8_t *) p) + D_0047035C);
    p[2] = D_10000000[0] - start;
    if (p[3] < p[2])
    {
      p[3] = p[2];
    }
  }

  for (record = D_0047E458[0]; record != (&D_0047E470); record = record->next)
  {
    if (record->frame_callback == (-1))
    {
      unlink_tcb_record(record);
    }
  }

}

