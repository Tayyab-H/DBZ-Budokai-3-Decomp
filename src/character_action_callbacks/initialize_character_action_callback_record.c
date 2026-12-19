#include "character_action_callbacks.h"
#include "character_animation_state.h"
#include "character_pair_link.h"
#include <stdint.h>

extern void FUN_001B0B10(void);
extern void FUN_001B0810(void);
extern uint8_t *D_00470570;
extern void (*D_0046A750[])(void);

void initialize_character_action_callback_record(uint32_t *record)
{
  record[2] = *(uint32_t *)(D_00470570 + 0x828);
  record[3] = 0;
  record[4] = (uint32_t)(uintptr_t)&FUN_001B0B10;
  record[5] = (uint32_t)(uintptr_t)&FUN_001B0810;
  D_0046A750[0]();
  D_00470570[0x8AB8] = 1;
  record_character_animation_status_event(8, (void *)(uintptr_t)record[0]);
}
