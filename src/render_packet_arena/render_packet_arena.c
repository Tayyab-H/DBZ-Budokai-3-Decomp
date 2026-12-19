#include <stdint.h>

#define AT(type, address) (*(type volatile *)(uintptr_t)(address))

extern void reset_render_packet_state(void);
extern void FUN_00145b40(uint32_t selector);
extern void queue_zbuf_register_update(uint32_t context_selector,
                                       uint32_t update_mask);

/* 0x0012F100: initialize the address range used by render packet builders. */
void initialize_render_packet_arena(uint32_t arena_address,
                                    uint32_t arena_size);


/* 0x0012F190: restore arena cursors and clear cached render packet state. */
void reset_render_packet_state(void);


/* 0x0012F290: reset packet state and queue ZBUF updates for both contexts. */
void begin_render_packet_frame(void)
{
    reset_render_packet_state();
    queue_zbuf_register_update(2, 0);
}

#undef AT
