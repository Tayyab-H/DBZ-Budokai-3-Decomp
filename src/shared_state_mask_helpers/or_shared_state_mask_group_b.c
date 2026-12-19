#include "shared_state_mask_context.h"

/* Set one of the first mask group's selector-controlled bits. */
void or_shared_state_mask_group_a(int32_t selector);


/* Set one of the second mask group's selector-controlled bits. */
void or_shared_state_mask_group_b(int32_t selector)
{
  char new_var;
  volatile SharedStateMaskContext *context = g_shared_state_mask_context;
  volatile int16_t *mask;
  if (context->active_effect_count_4d84 <= 0)
  {
    return;
    context->active_effect_count_4d84 += 0;
  }
  if (selector == 0)
  {
    mask = (volatile int16_t *) (&context->effect_context_mask_4d86);
    *((volatile int16_t *) (&context->effect_context_mask_4d86)) |= 0x2000;
  }
  else
  {
    if (selector == 1)
    {
      *((volatile int16_t *) (&context->effect_context_mask_4d86)) |= 0x1000;
    }
    else
    {
      int32_t bits = -0x8000;
      *((volatile int16_t *) (&context->effect_context_mask_4d86)) = *((volatile int16_t *) (&context->effect_context_mask_4d86)) | bits;
    }
  }
}



