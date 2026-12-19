#include "m2c_prelude.h"

extern u8 *D_0058A8FC[];
extern M2C_UNK D_0058A900[];

void find_minimum_animation_event_subscription_selector(u8 *arg0, s32 arg1)
{
  s32 temp_v1;
  u8 *node;
  u16 temp_a2;
  u16 var_t1;
  M2C_UNK *new_var;
  new_var = D_0058A900;
  var_t1 = 0xFFFF & 0xFFFF;
  node = D_0058A8FC[0];
  if (node != (&(*D_0058A900)))
  {
    do
    {
      if ((arg1 != (-1)) && ((temp_v1 = *((s32 *) (node + 4)), temp_v1 != arg1)))
      {
        if (temp_v1 == (-1))
        {
          goto block_6;
        }
      }
      else
      {
        block_6:
        temp_a2 = *((u16 *) (node + 0));

        if (((s32) temp_a2) < (var_t1 & 0xFFFF))
        {
          var_t1 = temp_a2;
          *((u8 *) (arg0 + 2)) = (u8) (*((u8 *) (node + 2)));
          *((u8 *) (arg0 + 3)) = (u8) (*((u8 *) (node + 3)));
        }
      }
      node = *((u8 **) (node + 0x1C));
    }
    while (node != (&(*new_var)));
  }
  *((u16 *) (arg0 + 0)) = var_t1;
}





