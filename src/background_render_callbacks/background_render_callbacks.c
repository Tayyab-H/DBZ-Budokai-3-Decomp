#include "background_render_callbacks.h"
#include "render_state_helpers.h"
#include "tiled_quad_packet.h"

#include <stdint.h>

extern void FUN_0013b0b0(uint32_t);
extern void FUN_0013b110(uint32_t);
extern void FUN_001f63b0(void);
extern void FUN_001f63c0(void);
extern void FUN_001f6450(void);
extern void FUN_001f65f0(void);
extern void FUN_001f6330(void);
extern void FUN_002cf820(void);
extern void FUN_001f6570(void);
extern void FUN_00133b50(uint32_t, uint32_t);
extern void FUN_00133780(uint32_t, uint32_t);
extern void FUN_00137ee0(void);
extern void FUN_00133d10(uint32_t);
extern void FUN_00133d50(uint32_t, uint32_t);
extern void FUN_00133d20(uint32_t, uint32_t);
extern void set_render_control_flag_0x80(uint32_t);
extern void FUN_0012f2c0(void);
extern void FUN_001f64e0(void);

extern uint8_t background_mode_byte(void);


extern uint32_t background_render_state(void);


/* Target 0x001F63B0. */
void background_noop_hook_1f63b0(void)
{
}

/* Target 0x001F63C0. */
void background_noop_hook_1f63c0(void)
{
}

/* Target 0x001F6E50. */
void background_noop_hook_1f6e50(void)
{
}

/* Target 0x001F9310. */
void background_after_draw_callback(void);


/* Target 0x001F9360. */
void background_screen_effect_callback(void);


/* Target 0x001F93C0. */
void background_translucent_draw_callback(void);


/* Target 0x001F9600. */
void background_draw_callback(void);


/* Target 0x001F97A0. */
void background_main_callback(void);


/* Target 0x001F9660. The scene-record field meanings are unknown. */
void background_pre_draw_callback(void);


/* Target 0x001F9420. The three byte loads use lbu; their following bltz
 * branches are unreachable, which explains Ghidra's discarded-block notes. */
void background_post_draw_callback(void);

