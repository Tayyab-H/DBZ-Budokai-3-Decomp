#include "m2c_prelude.h"
M2C_UNK FUN_00144370(s32,s32,s32,s32);
s32 FUN_00284120(s32);
void FUN_002988d0(const char *, s32);
M2C_UNK FUN_00298910(s32);
M2C_UNK FUN_00298990(s32,s32,s32);
M2C_UNK FUN_00298e10(s32);
extern void FUN_00298e30(const f32 *,s32);
M2C_UNK begin_fade_decrement_with_callbacks(s32,s32,s32);
M2C_UNK call_sif_rpc_operation_0x21(s32);
M2C_UNK launch_script_thread_from_callback_slot(s32,s32);
extern M2C_UNK D_002A5D70[];
extern s32 D_004700A0;
extern u8 *D_004708D0;
extern s8 D_004708E0;
extern s8 D_005ABA60[];
extern u8 D_005AB8D0[];
extern s32 D_005AA550[];
void FUN_002a5d80(u8 *arg0)
{
  u8 *p;
  s32 flags;
  s32 n;
  s32 i;
  s8 *q;
  u8 *r;
  s32 *t;
  M2C_UNK *cb;
  p = D_004708D0;
  flags = *((s32 *) (p + 0xC));
  if ((flags & 1) && (flags & 2))
  {
    if ((*((s32 *) (p + 0x40))) && ((!(*((s32 *) (p + 0x68)))) || (FUN_00284120(flags) <= 0)))
    {
      return;
    }
    {
      begin_fade_decrement_with_callbacks(-1, 0, 0);
      if ((*((s32 *) (p + 0x130))) != (-1))
      {
        FUN_00298910(*((s32 *) (p + 0x130)));
        FUN_00298e10(D_004700A0);
        D_004700A0 = -1;
      }
      n = *((s32 *) (p + 0x138));
      flags = *((s32 *) (p + 0x134));
      if (n > 3)
      {
        n = 3;
      }
      FUN_00298990(flags, n, *((s32 *) (p + 0x13C)));
      if ((*((s32 *) (p + 0x140))) != (-1))
      {
        FUN_00298e30((const f32 *)(p + 0xE0), *((s32 *) (p + 0xF0)));
        *((s32 *) (p + 0x140)) = -1;
      }
      i = 0;
      if (0 < D_004708E0)
      {
        q = D_005ABA60;
        r = D_005AB8D0;
        do
        {
          FUN_002988d0((const char *)r, *q);
          i++;
          q++;
          r += 16;
        }
        while (i < D_004708E0);
      }
      D_004708E0 = 0;
      i = 0;
      r = (u8 *) D_005AA550;
      do
      {
        FUN_00144370(1, i + 0x11122233, 0, *((s32 *) (r + 0xE10)));
        i++;
        r += 4;
      }
      while (i < 8);
      call_sif_rpc_operation_0x21(-1);
      launch_script_thread_from_callback_slot(*((s32 *) p), 0);
      cb = D_002A5D70;
      *((M2C_UNK **)(arg0 + 0x1C)) = (cb == 0) ? 0 : cb;
      *((s32 *) (p + 0xC)) = 0;
    }
  }
}
