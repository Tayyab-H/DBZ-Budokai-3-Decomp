#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
extern void *D_00470958;

void FUN_002eb290(void)
{
  s8 *p;
  s32 t;

  p = (s8 *) D_00470958;
  if (p != 0)
  {
    if (*((s32 *) (p + 0x50)) != 0)
    {
      release_file_work_reference(*((s32 *) (p + 0x5C)));
      *((s32 *) (p + 0x50)) = 0;
      *((s32 *) (p + 0x5C)) = 0;
    }
    else
    {
      t = *((s32 *) (p + 0x5C));
      if (t != 0)
      {
        release_file_request(t, 0);
        *((s32 *) (p + 0x5C)) = 0;
      }
    }
    if (*((s32 *) (p + 0x54)) != 0)
    {
      release_file_work_reference(*((s32 *) (p + 0x60)));
      *((s32 *) (p + 0x54)) = 0;
      *((s32 *) (p + 0x60)) = 0;
    }
    else
    {
      t = *((s32 *) (p + 0x60));
      if (t != 0)
      {
        release_file_request(t, 0);
        *((s32 *) (p + 0x60)) = 0;
      }
    }
    if (*((s32 *) (p + 0x58)) != 0)
    {
      release_file_work_reference(*((s32 *) (p + 0x64)));
      *((s32 *) (p + 0x58)) = 0;
      *((s32 *) (p + 0x64)) = 0;
    }
    else
    {
      t = *((s32 *) (p + 0x64));
      if (t != 0)
      {
        release_file_request(t, 0);
        *((s32 *) (p + 0x64)) = 0;
      }
    }
    memset_001258f8(D_00470958, 0, 0x68);
    D_00470958 = (void *) 0;
  }
}
