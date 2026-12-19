#include <stdint.h>

#include "character_script_input_task.h"
#include "render_data_context.h"
#include "tcb_scheduler.h"

#define DBZ3_ADDR_PLAYER_SCRIPT_INPUT_CALLBACKS 0x004693a0u
#define DBZ3_ADDR_PLAYER_SCRIPT_INPUT_TASK 0x001d6c70u
#define DBZ3_ADDR_PLAYER_SCRIPT_INPUT_NAME 0x004694d0u

extern void FUN_001abce0(void *input_context);

typedef struct CharacterScriptInputTask {
    uint8_t opaque_00_2f[0x30];
    void *character_state;       /* +0x30 */
    int32_t callback_index;      /* +0x34 */
    int32_t callback_argument;   /* +0x38 */
    int32_t reserved_3c;         /* +0x3c */
} CharacterScriptInputTask;

/* Target 0x001D8A50. Retire the character's current player-script input
 * task, clear its handle, and mark that task slot inactive. */
void stop_character_script_input_task(void *character_state)
{
    uint8_t *const state = (uint8_t *)character_state;
    tcb_record *const task = *(tcb_record **)(void *)(state + 0x1ac8u);

    if (task != 0) {
        retire_tcb_record(task);
        *(tcb_record **)(void *)(state + 0x1ac8u) = 0;
    }
    *(uint16_t *)(void *)(state + 0x1ad0u) = 0;
}

/* Target 0x001D8A90. Replace the task slot and install a script-input task
 * carrying the callback index and its argument in the scheduler payload. */
void start_character_script_input_task(void *character_state,
                                       int32_t callback_index,
                                       int32_t callback_argument);


/* Target 0x001D6C70. Dispatch the selected player-input callback while the
 * global input gate is clear. The table index and payload layout come from
 * the scheduler record; individual callback meanings remain unresolved. */
void dispatch_character_script_input_task(void *task_record);

