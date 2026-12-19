#include "m2c_prelude.h"

M2C_UNK FUN_00241600();
M2C_UNK FUN_00241c10();
extern u8 *D_0046FE44;
extern u8 *D_00470570;

void update_character_runtime_record_mode_0x80(u8 *arg0)
{
  s32 t1;
  s32 mode;
  u8 *rec;
  u8 *blk;
  u8 *a2;
  u8 *a1;

  t1 = *(s32 *)(arg0 + 0x10);
  mode = *(s32 *)(arg0 + 0x14);
  rec = D_0046FE44 + (t1 << 7);
  blk = D_00470570 + t1 * 0x2020;
  a2 = blk + 0x830;
  a1 = *(u8 **)(blk + 0x1B84);

  switch (mode)
  {
    case 0:
      *(s16 *)(rec + 0x34) = (s16)*(s32 *)(a2 + 0xBA4);
      *(s32 *)(rec + 0x2C) = (s32)((*(s32 *)(rec + 0x2C)) & (~0x80));
      *(s16 *)(rec + 0x36) = (s16)*(s32 *)(a2 + 0x1CFC);
      FUN_00241600(*(s32 *)(arg0 + 0x10), a1, a2, rec);
      break;

    case 1:
      {
        s32 v;
        v = *(s16 *)(arg0 + 0x18);
        if (v < 8)
        {
          *(s16 *)(rec + 0x34) = v;
        }
        *(s16 *)(rec + 0x36) = (s16)*(s32 *)(a1 + 0x1CFC);
        *(s32 *)(rec + 0x2C) = (s32)((*(s32 *)(rec + 0x2C)) | 0x80);
        FUN_00241600(*(s32 *)(arg0 + 0x10), a1, a2, rec);
        FUN_00241c10(*(s32 *)(arg0 + 0x10));
      }
      break;
  }
}
