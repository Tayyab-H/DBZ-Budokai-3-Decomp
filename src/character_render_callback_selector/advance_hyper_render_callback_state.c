#include <stdint.h>
extern int32_t *D_0047091C;
int32_t advance_hyper_render_callback_state(void *character_state)
{
  int32_t *context = D_0047091C;
  int32_t state;
  int32_t result = 0;
  switch (context[8])
  {
    case 0:
      if ((*((void **) (((uint8_t *) ((uintptr_t) context[0])) + 0x1354))) == character_state)
    {
      result = 0x31;
      context[8] = context[8] + 1;
    }
      break;

    case 1:
      if (((void *) ((uintptr_t) context[0])) == character_state)
    {
      result = 5;
      context[8] = context[8] + 1;
    }
      break;

    case 2:
      if (((void *) ((uintptr_t) context[0])) == character_state)
    {
      if ((*((int16_t *) (((uint8_t *) character_state) + 0xCAE))) == 5)
      {
        context[8] = context[8] + 1;
      }
    }
      break;

    case 4:
      if (((void *) ((uintptr_t) context[0])) == character_state)
    {
      result = 0x31;
      context[8] = context[8] + 1;
    }
      break;

  }

  return result;
}

