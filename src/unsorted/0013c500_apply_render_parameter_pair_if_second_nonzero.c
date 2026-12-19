#include "render_object_parameter.h"

extern void FUN_0013c170(uint32_t object_address, uint32_t reset_mode);
extern void FUN_0013c1e0(uint32_t object_address,
                         float first_value,
                         float second_value);

void apply_render_parameter_pair_if_second_nonzero(uint32_t object_address, float first_value, float second_value)
{
  if (second_value != 0.0f)
  {
    FUN_0013c170(object_address, 0);
    FUN_0013c1e0(object_address, first_value, second_value);
  }
}

