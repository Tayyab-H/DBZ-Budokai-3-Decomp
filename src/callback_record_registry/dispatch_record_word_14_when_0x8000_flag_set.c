#include "m2c_prelude.h"

M2C_UNK queue_zbuf_register_update();
extern u8 *D_0051CB94[];
extern M2C_UNK D_0051CC20[];

void dispatch_record_word_14_when_0x8000_flag_set(void)
{
  M2C_UNK (*temp_v1)(u8 *);
  u8 *var_s0;
  queue_zbuf_register_update(2, 1);
  var_s0 = D_0051CB94[0];
  if (var_s0 != (&(*D_0051CC20)))
  {
    do
    {
      temp_v1 = *((M2C_UNK (**)(u8 *)) (((s8 *) var_s0) + 0x14));
      if ((temp_v1 != ((void *) 0)) && ((*((s32 *) (((s8 *) var_s0) + 0x20))) & 0x8000))
      {
        temp_v1(var_s0);
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0x24));
    }
    while (var_s0 != (&(*D_0051CC20)));
  }
  queue_zbuf_register_update(2, 0);
}

