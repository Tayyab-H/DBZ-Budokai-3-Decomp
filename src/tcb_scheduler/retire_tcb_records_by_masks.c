#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
extern u8 *D_0047E458[];
extern M2C_UNK D_0047E470[];

void retire_tcb_records_by_masks(s32 arg0, s32 arg1, s32 arg2)
{
  M2C_UNK *p;

  if (arg0 == 0)
    arg0 = -1;

  p = *(M2C_UNK **)D_0047E458;

  switch (arg2)
  {
    case 0:
      while (p != D_0047E470)
      {
        if ((p[0x10 / 4] & arg0) && (p[0x14 / 4] & arg1))
          retire_tcb_record(p);
        p = (M2C_UNK *)p[0x28 / 4];
      }
      break;
    case 1:
      while (p != D_0047E470)
      {
        if ((p[0x10 / 4] & arg0) && (arg1 == (arg1 & p[0x14 / 4])))
          retire_tcb_record(p);
        p = (M2C_UNK *)p[0x28 / 4];
      }
      break;
    case 2:
      while (p != D_0047E470)
      {
        if ((p[0x10 / 4] & arg0) && (!(p[0x14 / 4] & arg1)))
          retire_tcb_record(p);
        p = (M2C_UNK *)p[0x28 / 4];
      }
      break;
    case 3:
      while (p != D_0047E470)
      {
        if ((p[0x10 / 4] & arg0) && (arg1 != (arg1 & p[0x14 / 4])))
          retire_tcb_record(p);
        p = (M2C_UNK *)p[0x28 / 4];
      }
      break;
  }
}
