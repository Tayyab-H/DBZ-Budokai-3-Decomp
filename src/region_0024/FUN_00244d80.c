#include "m2c_prelude.h"

u8 * FUN_001a5130();
M2C_UNK FUN_0020a100();
M2C_UNK dispatch_registered_resource_format();
u8 * get_resource_header_entry();
s32 initialize_resource_descriptor();
M2C_UNK release_file_request();
s32 strncmp_00127e88();
extern M2C_UNK D_0046AD08[];
extern s32 D_0046FE4C;

void FUN_00244d80(s32 arg0, s32 arg1)
{
  s32 a2;
  s32 *s0;
  unsigned int new_var2;
  s32 *s3;
  s32 *s2;
  s32 *s4;
  s32 *s5;
  s32 *new_var;
  s16 count;
  s32 i;
  a2 = arg0 * 0x480;
  arg0 = D_0046FE4C + a2;
  new_var2 = arg1 * 0x220;
  s3 = (s32 *) (new_var2 + arg0 + 0x50);
  s0 = (s32 *) s3[0];
  if (s0 != 0)
  {
    s3[0] = s0[0x10];
    s3[1] = ((s32 *) s0[0x10])[0x14];
    dispatch_registered_resource_format(s3[1]);
    s0[0x10] = 0;
    release_file_request((u8 *) s0, 0);
    s3[2] = 2;
    s3[3] = 2;
    s3[4] = 2;
    s2 = (s32 *) s3[1];
    i = 0;
    if (i < s2[4])
    {
      s0 = s3;
      do
      {
        s5 = (s32 *) FUN_001a5130((u8 *) s2, i);
        new_var = (s32 *) get_resource_header_entry((u8 *) s2, i);
        s4 = new_var;
        if (s5[2] >= 0)
        {
          dispatch_registered_resource_format((u8 *) s4);
        }
        else
        {
          if (strncmp_00127e88((u8 *) s4, (u8 *) D_0046AD08, 4) == 0)
          {
            FUN_0020a100((u8 *) s4);
          }
        }
        s0[8] = (s32) s4;
        if (s5[2] == 1)
        {
          s0[0x48] = initialize_resource_descriptor((u8 *) s0[8], 0);
        }
        i++;
        s0++;
      }
      while (i < s2[4]);
    }
    s3[5] = 1;
  }
}

