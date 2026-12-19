#include "m2c_prelude.h"

M2C_UNK process_render_active_list_entry();
extern u8 *D_0058BB64[];
extern M2C_UNK D_0058BB70[];

void process_render_active_list_flagged_0x100(void)
{
  int new_var;
  u8 *var_s0;
  var_s0 = D_0058BB64[0];
  if (var_s0 != (&(*D_0058BB70)))
  {
    do
    {
      if ((*((s32 *) (((s8 *) var_s0) + 0xC))) & 0x100)
      {
        process_render_active_list_entry(var_s0);
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0x14));
    }
    while (new_var = var_s0 != (&(*D_0058BB70)));
  }
}



