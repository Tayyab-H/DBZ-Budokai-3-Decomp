#include "m2c_prelude.h"

M2C_UNK release_character_slot_component_request();

void release_unselected_character_slot_requests(void *arg0, s32 arg1)
{
  s8 *new_var;
  s32 var_s2;
  void *temp_a0;
  if ((*((s32 *) (((s8 *) arg0) + 0x1CFC))) != 0x2A)
  {
    var_s2 = 1;
    new_var = (s8 *) arg0;
    do
    {
      if (var_s2 != (*((s32 *) (new_var + 0xBA4))))
      {
        temp_a0 = *((void **) (new_var + 0x1CF4));
        if (((var_s2 != (*((s16 *) (((s8 *) temp_a0) + 0x14)))) && (var_s2 != (*((s16 *) (((s8 *) temp_a0) + 0x16))))) && (var_s2 != arg1))
        {
          release_character_slot_component_request(arg0, var_s2);
        }
      }
      var_s2 += 1;
    }
    while (var_s2 < 8);
  }
}

