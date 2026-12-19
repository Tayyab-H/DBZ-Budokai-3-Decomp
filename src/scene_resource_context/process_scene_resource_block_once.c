#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of process_scene_resource_block_once (.L001FB248). */

M2C_UNK dispatch_amb_resource_entries();
M2C_UNK relocate_mad_scene_resource_block();
M2C_UNK relocate_mdd_resource_block();
s32 strncmp_00127e88();
extern M2C_UNK D_00469978[];
extern M2C_UNK D_00469980[];
extern M2C_UNK D_00469988[];
extern M2C_UNK D_00469990[];

s32 process_scene_resource_block_once(u8 *arg0)
{
  s8 *new_var;
  s32 var_a1;
  s32 *var_a0;
  u8 *temp_v1;
  unsigned int new_var2;
  if ((*((s8 *) (((s8 *) arg0) + 0))) == 0x21)
  {
    return 0;
  }
  new_var = (s8 *) arg0;
  if (strncmp_00127e88(arg0 + 1, &(*D_00469978), 3) == 0)
  {
    relocate_mdd_resource_block(arg0);
  }
  else
  {
    if (strncmp_00127e88(arg0 + 1, &(*D_00469980), 3) == 0)
    {
      *((u8 ***) (((s8 *) arg0) + 8)) = (u8 **) (((u32) arg0) + (*((s32 *) (((s8 *) arg0) + 8))));
      var_a0 = (s32 *) (*((u8 ***) (((s8 *) arg0) + 8)));
      var_a1 = 0;
      if (0 < (*((s32 *) (new_var + 4))))
      {
        do
        {
          var_a1 += 1;
          new_var2 = (s32) arg0;
          *var_a0 = new_var2 + (*var_a0);
          temp_v1 = (u8 *) (*var_a0);
          *((u8 **) (temp_v1 + 8)) = (u8 *) (new_var2 + (u32) *((u8 **) (temp_v1 + 8)));
          var_a0 += 1;
        }
        while (var_a1 < (*((s32 *) (new_var + 4))));
      }
    }
    else
    {
      if (strncmp_00127e88(arg0 + 1, &(*D_00469988), 3) == 0)
      {
        relocate_mad_scene_resource_block(arg0);
      }
      else
      {
        if (strncmp_00127e88(arg0 + 1, &(*D_00469990), 3) == 0)
        {
          dispatch_amb_resource_entries(arg0);
        }
      }
    }
  }
  *((s8 *) (new_var + 0)) = 0x21;
  return 1;
}


