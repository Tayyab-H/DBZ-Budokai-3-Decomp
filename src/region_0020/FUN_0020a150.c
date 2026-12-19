#include "m2c_prelude.h"

M2C_UNK FUN_00208320();
M2C_UNK recycle_descriptor_processing_record();
extern s32 D_00470654;
extern M2C_UNK D_0051FA40[];
extern u8 *D_00568440[];
extern M2C_UNK D_00568480[];

void FUN_0020a150(void)
{
  int new_var2;
  int new_var;
  u8 *var_s0;
  u8 *var_s1;
  var_s0 = D_00568440[0];
  if (var_s0 != (&(*D_00568480)))
  {
    do
    {
      if ((*((s32 *) (((s8 *) var_s0) + 0x38))) <= 0)
      {
        var_s1 = *((u8 **) (((s8 *) var_s0) + 0x30));
        if (var_s1 != ((u8 *) 0))
        {
          do
          {
            recycle_descriptor_processing_record(*((s32 *) (((s8 *) var_s1) + 8)));
            FUN_00208320(var_s0, var_s1);
            var_s1 = *((u8 **) (((s8 *) var_s1) + 0));
          }
          while (var_s1 != ((u8 *) 0));
        }
        *(*((u8 ***) (((s8 *) var_s0) + 4))) = *((u8 **) (((s8 *) var_s0) + 0));
        *((u8 ***) (((s8 *) (*((u8 **) (((s8 *) var_s0) + 0)))) + 4)) = (u8 **) (*((u8 ***) (((s8 *) var_s0) + 4)));
        ((u8 **) (&(*D_0051FA40)))[D_00470654] = var_s0;
        D_00470654 += 1;
        if (D_00470654 >= (new_var2 = 0x80))
        {
          D_00470654 = 0;
        }
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0));
    }
    while (new_var = var_s0 != (&(*D_00568480)));
  }
}





