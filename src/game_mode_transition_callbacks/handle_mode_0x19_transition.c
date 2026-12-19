#include <stdint.h>

#include "game_mode_runtime_init.h"
#include "scene_effect_context_update.h"
#include "tcb_scheduler.h"

extern int8_t D_004B4BB1[];
extern int8_t D_004B4BB2[];
extern int32_t D_00470600;
extern void FUN_003074c0(void);

/* 0x001EB330: process the next mode after entering mode 0x19. */
void handle_mode_0x19_transition(void *task_context)
{
  GameModeRuntimeTask *task = (GameModeRuntimeTask *) task_context;
  int new_var;

  if ((*D_004B4BB1) != 0)
  {
    initialize_game_mode_runtime((*D_004B4BB2));
    new_var = 1;
  }
  else
  {
    new_var = 0;
  }
  if ((new_var == 0) && (D_00470600 != -1))
  {
    void (*callback)(void *task_context) = &dispatch_mode_0x19_followup;
    if (&dispatch_mode_0x19_followup == NULL)
    {
      callback = NULL;
    }
    task->callback_1c = callback;
    switch (D_00470600)
    {
    case 0x18:
      dispatch_secondary_scene_runtime_mode();
      break;
    case 0x1A:
      FUN_003074c0();
      break;
    case 5:
      break;
    }
  }
}
