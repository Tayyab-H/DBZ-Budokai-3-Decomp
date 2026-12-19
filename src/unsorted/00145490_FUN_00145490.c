#include "m2c_prelude.h"
s32 calloc_00124940();
void prepare_dual_context_records(s32);
extern volatile u32 D_0046FD4C, D_0046FD54, D_0046FD5C, D_0046FD60, D_0046FD64;
extern volatile s32 D_0046FD50, D_0046FD58, D_0046FD68, D_0046FD6C;
extern s32 D_00470380, D_00470384, D_00470388, D_0047038C;
extern s32 D_0047039C, D_004703A0, D_004703A4, D_004703A8;
extern s32 D_00470414, D_00470418, D_00470494;
extern s8 D_0047045C, D_00470460;
extern u32 D_00470470;
extern s8 D_0047E4C0[], D_0047E4C1[], D_0047E500[], D_0047E501[];
void FUN_00145490(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
  s32 var_s0;
  s32 i;
  s8 *p;
  char new_var;
  if (!D_00470380)
  {
    D_0047039C = calloc_00124940(0x40, arg1 << 6);
    D_004703A0 = calloc_00124940(0x40, arg2 << 6);
    switch (arg5)
    {
      case 0:
        D_004703A4 = calloc_00124940(0x40, arg1 * 0x2D0) | 0x30000000;
        break;

      case 2:
        D_004703A4 = calloc_00124940(0x40, arg1 * 0x2D0);
        break;

      case 1:
        D_004703A4 = 0;
        break;

    }

    switch (arg6)
    {
      case 0:
        D_004703A8 = calloc_00124940(0x40, arg2 * 0x2D0) | 0x30000000;
        break;

      case 2:
        D_004703A8 = calloc_00124940(0x40, arg2 * 0x2D0);
        break;

      case 1:
        D_004703A8 = 0;
        break;

    }

    *D_0047E4C0 = arg5;
    *D_0047E4C1 = arg5;
    *D_0047E500 = arg6;
    *D_0047E501 = arg6;
    D_00470384 = arg1;
    D_00470388 = arg2;
    D_00470380 = 1;
  }
  if (arg0 <= 0)
  {
    D_0046FD54 = D_00470470 >> 8;
  }
  else
  {
    D_0046FD54 = arg0 >> 8;
  }
  switch (D_0047045C)
  {
    case 0:

    case 1:
      var_s0 = (D_00470418 + 31) & (~31);
      break;

    case 2:

    case 10:
      var_s0 = (D_00470418 + 63) & (~63);
      break;

  }

  var_s0 = D_00470460 * (D_00470414 * var_s0);
  D_0046FD5C = ((((((u32) (D_00470494 + var_s0)) >> 2) + 0x7FF) >> 11) << 13) >> 8;
  D_0046FD64 = D_0046FD5C;
  D_0046FD68 = (var_s0 = arg3);
  new_var = var_s0;
  D_0046FD6C = arg4;
  D_0046FD60 = D_0046FD5C + D_0046FD54;
  if (D_0046FD60 < (u32)((0x3FC0 - D_0046FD6C) - D_0046FD68))
  {
    D_0046FD58 = ((0x3FC0 - D_0046FD6C) - D_0046FD68) - D_0046FD60;
    D_0047038C = -1;
  }
  else
  {
    D_0046FD54 = ((0x3FC0 - D_0046FD6C) - D_0046FD68) - D_0046FD5C;
    D_0046FD58 = 0;
    D_0046FD60 = D_0046FD5C;
    D_0047038C = 0;
  }
  D_0046FD4C = D_0046FD54;
  D_0046FD50 = D_0046FD58;
  p = D_0047E4C0;
  for (i = 0; i < 2; i++, p += 0x40)
  {
    *((s16 *) (p + 0x12)) = 0;
    *((s16 *) (p + 0x14)) = 0;
    *((s16 *) (p + 0x16)) = 0;
    *((s32 *) (p + 0x1C)) = 0;
    *((s32 *) (p + 0x20)) = 0;
    *((s32 *) (p + 0x18)) = 0;
  }

  prepare_dual_context_records(2);
}


