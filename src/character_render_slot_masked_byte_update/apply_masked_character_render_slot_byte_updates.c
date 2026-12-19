#include "m2c_prelude.h"

extern u8 *D_00470570;

void apply_masked_character_render_slot_byte_updates(s32 *arg0)
{
  s8 *var_a3;
  s32 var_t0;
  u8 *var_t1;
  var_a3 = D_00470570 + 0x830;
  var_t1 = var_a3;
  var_t0 = 0;
  if (0 < (*((s32 *) (((s8 *) D_00470570) + 0x88D8))))
  {
    var_a3 = (s8 *) arg0;
    do
    {
      if ((*arg0) & (1 << var_t0))
      {
        *((s8 *) (((s8 *) var_t1) + 0x1FF8)) = (s8) (*((s16 *) (((s8 *) var_a3) + 8)));
      }
      var_t0 += 1;
      var_a3 += 2;
      var_t1 += 0x2020;
    }
    while (var_t0 < (*((s32 *) (((s8 *) D_00470570) + 0x88D8))));
  }
}

