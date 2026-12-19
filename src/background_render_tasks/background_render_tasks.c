#include "background_render_tasks.h"

#include "tcb_scheduler.h"

#include <stdint.h>

extern void FUN_001f7f50(void);
extern void FUN_001f6140(void);
extern void FUN_001f62a0(void);
extern void FUN_001f7fa0(void);
extern void FUN_002cf8f0(void);
extern void FUN_00209450(uint32_t mask, uint32_t enabled);

extern uint32_t read_word(uint32_t address);


extern void write_word(uint32_t address, uint32_t value);


extern void retire_task_record(uint32_t global_address);


extern void register_task_record(uint32_t global_address,
                                 uint32_t callback,
                                 uint32_t priority,
                                 uint32_t match_value,
                                 uint32_t name_address);


/* Target 0x001F9E00. */
void background_render_empty_hook(void)
{
}

/* Target 0x001F9E40. */
void retire_background_render_tasks(void);


/* Target 0x001F9F50. Callback names are strings at their original ELF addresses. */
void register_background_render_tasks(void);


/* Target 0x001F9E10. */
void rebuild_background_render_tasks(void)
{
    retire_background_render_tasks();
    register_background_render_tasks();
}
