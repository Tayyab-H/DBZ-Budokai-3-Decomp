#include "m2c_prelude.h"
void FUN_00143f20(s32, s32, f32);
M2C_UNK FUN_00143d60();
M2C_UNK FUN_001f0810();
M2C_UNK FUN_001f0830();
M2C_UNK FUN_0028ebb0();
M2C_UNK FUN_0028ec10();
M2C_UNK FUN_0028ee90();
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_record();
typedef struct { s128 v[3]; } Table;
extern Table D_00454120;
extern u8 *D_004708BC;
extern u16 D_00492FCE[], D_00493086[];
extern s8 D_004B4B5A[], D_004B4B63[];
extern f32 D_004E0614[];
extern void FUN_0029c680();
void FUN_0029c730(u8 *arg0)
{
  Table table = D_00454120;
  s32 buttons = (*D_00492FCE) | (*D_00493086);
  if (buttons & 0x1000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    FUN_001f0830(5, 0);
    FUN_001f0810(-1, 0);
    *((void **) (arg0 + 0x1c)) = 0;
  }
  else
  {
    if (buttons & 8)
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 0, 0);
      }
      if ((*D_00492FCE) & 8)
      {
        *D_004B4B63 = 0;
      }
      else
      {
        *D_004B4B63 = 1;
      }
      *D_004B4B5A = 0;
      if (*((s32 *) (D_004708BC + 0x70)))
      {
        collect_render_node_graph(*((s32 *) (D_004708BC + 0x70)), 1);
        *((s32 *) (D_004708BC + 0x70)) = 0;
      }
      if (*((s32 *) (D_004708BC + 0x1c)))
      {
        retire_tcb_record(*((s32 *) (D_004708BC + 0x1c)));
        *((s32 *) (D_004708BC + 0x1c)) = 0;
      }
      {
        u8 *p = D_004708BC;
        *((s16 *) ((((u8 *) (&table)) + ((*((s32 *) (p + 0xb0))) * 8)) + 12)) = 11;
        arg0++;
        arg0 -= 1;
        *((s16 *) ((((u8 *) (&table)) + ((*((s32 *) (p + 0xb0))) * 8)) + 14)) = 12;
        FUN_0028ee90(p + 0x10, p + 0x64, p + 0x68, p + 0x6c, &table, 0x8000, 0x10000, 0x200000);
      }
      FUN_0028ec10(*((s32 *) (D_004708BC + 0x28)), *((s32 *) (D_004708BC + 0x64)), 16, 0);
      FUN_0028ebb0(*((s32 *) (D_004708BC + 0x28)), 0, *((s32 *) (D_004708BC + 0x64)), 16);
      FUN_0028ec10(*((s32 *) (D_004708BC + 0x2c)), *((s32 *) (D_004708BC + 0x64)), 17, 0);
      FUN_0028ebb0(*((s32 *) (D_004708BC + 0x2c)), 0, *((s32 *) (D_004708BC + 0x64)), 17);
      FUN_0028ec10(*((s32 *) (D_004708BC + 0x30)), *((s32 *) (D_004708BC + 0x64)), 18, 0);
      FUN_0028ebb0(*((s32 *) (D_004708BC + 0x30)), 0, *((s32 *) (D_004708BC + 0x64)), 18);
      {
        void (*callback)() = FUN_0029c680;
        *((void (**)())(arg0 + 0x1C)) = callback == 0 ? 0 : callback;
      }
    }
  }
}


