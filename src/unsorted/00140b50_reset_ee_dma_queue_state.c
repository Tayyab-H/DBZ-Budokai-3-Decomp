#include "m2c_prelude.h"
typedef struct EeDmaQueueState {
    u16 interrupt_registration_flags;
    u16 unknown_02;
    s16 queued_count, read_index, write_index, submitted_count;
} EeDmaQueueState;
extern EeDmaQueueState D_0047E080[2];
extern const char D_0045F550[];
void disable_interrupts(void);
void enable_interrupts(void);
void format_deci2_debug_output(const char *, ...);

void reset_ee_dma_queue_state(u32 id)
{
    volatile EeDmaQueueState *state = &D_0047E080[id];
    disable_interrupts();
    if (state->queued_count != 0) {
        s32 queued = state->queued_count;
        s32 submitted = state->submitted_count;
        format_deci2_debug_output(D_0045F550, (s32)id, queued, submitted);
    }
    state->unknown_02 = 0;
    state->queued_count = 0;
    state->read_index = 0;
    state->write_index = 0;
    state->submitted_count = 0;
    enable_interrupts();
}
