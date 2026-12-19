#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_00310640 (.L003107A8). */

M2C_UNK FUN_001f0820();
M2C_UNK FUN_001f0830();
M2C_UNK FUN_00283bd0();
s32 FUN_00283bf0();
M2C_UNK FUN_00283c20();
s32 FUN_002e3ed0();
M2C_UNK FUN_002e3ef0();
M2C_UNK FUN_002e3f60();
M2C_UNK FUN_002e8f90();
M2C_UNK retire_tcb_record();
extern s16 D_0046FC50[];
extern s8 D_004B4B41[];
extern s8 D_004B4B59[];
extern u8 D_004DFB19[];
extern M2C_UNK D_005C4150[];

void FUN_00310640(u8 *arg0)
{
  s16 temp_a1;
  s32 new_var;
  s16 temp_v1;
  u8 *temp_s0;
  temp_a1 = *((s16 *) (((s8 *) arg0) + 0x32));
  temp_s0 = arg0 + 0x30;
  switch (temp_a1)
  {
    case 0:
      temp_v1 = *((s16 *) (((s8 *) arg0) + 0x30));
      if ((*((s16 *) (((s8 *) arg0) + 0x30))) < 0)
    {
      *((s16 *) (((s8 *) temp_s0) + 2)) = 2;
      return;
    }
      FUN_00283bd0(((D_004DFB19[D_0046FC50[temp_v1]]) & 0xFFu) == 0, temp_a1);
      *((s16 *) (((s8 *) temp_s0) + 2)) = (s16) ((*((s16 *) (((s8 *) temp_s0) + 2))) + 1);
      return;

    case 1:
      new_var = FUN_00283bf0();
      if (new_var == 8)
    {
      FUN_00283c20();
      *((s16 *) (((s8 *) temp_s0) + 2)) = (s16) ((*((s16 *) (((s8 *) temp_s0) + 2))) + 1);
    }
      break;

    case 2:
      FUN_001f0830(0x18, 0);
      FUN_002e3f60(6, -1, 0);
      *((s16 *) (((s8 *) temp_s0) + 2)) = (s16) ((*((s16 *) (((s8 *) temp_s0) + 2))) + 1);
      return;

    case 3:
      if (FUN_002e3ed0() > (3 - 1))
    {
      FUN_002e3ef0();
      *((s16 *) (((s8 *) temp_s0) + 2)) = (s16) ((*((s16 *) (((s8 *) temp_s0) + 2))) + 1);
      return;
    }
      break;

    case 4:
      FUN_002e8f90(&(*D_005C4150), *D_004B4B41, *D_004B4B59, 0);
      FUN_001f0820();
      retire_tcb_record(arg0);
      break;

  }

}

