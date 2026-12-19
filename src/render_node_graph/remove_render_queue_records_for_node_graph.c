#include "m2c_prelude.h"

M2C_UNK func_22C9A0();
M2C_UNK memcpy_00125740();
M2C_UNK remove_render_queue_record();
extern s32 D_004706BC;
extern s32 *D_004706C0;

void remove_render_queue_records_for_node_graph(u8 *arg0)
{
  s32 *var_a1_2;
  s32 *var_a1_3;
  s32 temp_a0;
  s32 temp_a0_10;
  s32 temp_a0_11;
  s32 temp_a0_12;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 temp_a0_6;
  s32 temp_a0_7;
  s32 temp_a0_8;
  s32 temp_a0_9;
  s32 temp_a2;
  s32 temp_a2_2;
  s32 temp_a2_3;
  s32 var_a3;
  s32 var_a3_2;
  s32 var_a3_3;
  u8 *temp_s0;
  u8 *temp_s0_2;
  u8 *temp_s0_3;
  u8 *temp_s0_4;
  u8 *temp_s1;
  u32 *temp_s2;
  temp_a2 = *((s32 *) (((s8 *) arg0) + 0x30));
  if (temp_a2 != 0)
  {
    for (var_a3 = 0; var_a3 < D_004706BC; var_a3++)
    {
      temp_a0 = D_004706C0[var_a3 * 2];
      if (temp_a0 == temp_a2)
      {
        temp_s0_4 = D_004706C0;
        temp_s0 = D_004706C0;
        memcpy_00125740(temp_s0 + (var_a3 * 8), temp_s0_4 + ((var_a3 + 1) * 8), (D_004706BC - var_a3) * 8, var_a3);
        D_004706BC -= 1;
        break;
      }

    }
  }
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x28));
  if (temp_s0 != ((void *) 0))
  {
    temp_a2_2 = *((s32 *) (((s8 *) temp_s0) + 0x30));
    if (temp_a2_2 != 0)
    {
      for (var_a3_2 = 0; var_a3_2 < D_004706BC; var_a3_2++)
      {
        temp_a0_2 = D_004706C0[var_a3_2 * 2];
        if (temp_a0_2 == temp_a2_2)
        {
          temp_s0_4 = D_004706C0;
          temp_s1 = D_004706C0;
          memcpy_00125740(temp_s0_4 + (var_a3_2 * 8), temp_s1 + ((var_a3_2 + 1) * 8), (D_004706BC - var_a3_2) * 8, var_a3_2);
          D_004706BC -= 1;
          break;
        }

      }
    }
    temp_s2 = *((u8 **) (((s8 *) temp_s0) + 0x28));
    if (temp_s2 != ((void *) 0))
    {
      temp_a0 = *((s32 *) (((s8 *) temp_s2) + 0x30));
      if (temp_a0 != 0)
      {
        remove_render_queue_record(temp_a0);
      }
      temp_a0_2 = *((s32 *) (((s8 *) temp_s2) + 0x28));
      if (temp_a0_2 != 0)
      {
        func_22C9A0(temp_a0_2);
      }
      temp_a0_3 = *((s32 *) (((s8 *) temp_s2) + 0x2C));
      if (temp_a0_3 != 0)
      {
        func_22C9A0(temp_a0_3);
      }
    }
    temp_s0_2 = *((u8 **) (((s8 *) temp_s0) + 0x2C));
    if (temp_s0_2 != ((void *) 0))
    {
      temp_a0_4 = *((s32 *) (((s8 *) temp_s0_2) + 0x30));
      if (temp_a0_4 != 0)
      {
        remove_render_queue_record(temp_a0_4);
      }
      temp_a0_5 = *((s32 *) (((s8 *) temp_s0_2) + 0x28));
      if (temp_a0_5 != 0)
      {
        func_22C9A0(temp_a0_5);
      }
      temp_a0_6 = *((s32 *) (((s8 *) temp_s0_2) + 0x2C));
      if (temp_a0_6 != 0)
      {
        func_22C9A0(temp_a0_6);
      }
    }
  }
  temp_s0_3 = *((u8 **) (((s8 *) arg0) + 0x2C));
  if (temp_s0_3 != ((void *) 0))
  {
    temp_a2_3 = *((s32 *) (((s8 *) temp_s0_3) + 0x30));
    if (temp_a2_3 != 0)
    {
      for (var_a3_3 = 0; var_a3_3 < D_004706BC; var_a3_3++)
      {
        temp_a0_3 = D_004706C0[var_a3_3 * 2];
        if (temp_a0_3 == temp_a2_3)
        {
          temp_s1 = D_004706C0;
          temp_s0 = D_004706C0;
          memcpy_00125740(temp_s1 + (var_a3_3 * 8), temp_s0 + ((var_a3_3 + 1) * 8), (D_004706BC - var_a3_3) * 8, var_a3_3);
          D_004706BC -= 1;
          break;
        }

      }
    }
    temp_s1 = *((u8 **) (((s8 *) temp_s0_3) + 0x28));
    if (temp_s1 != ((void *) 0))
    {
      temp_a0_7 = *((s32 *) (((s8 *) temp_s1) + 0x30));
      if (temp_a0_7 != 0)
      {
        remove_render_queue_record(temp_a0_7);
      }
      temp_a0_8 = *((s32 *) (((s8 *) temp_s1) + 0x28));
      if (temp_a0_8 != 0)
      {
        func_22C9A0(temp_a0_8);
      }
      temp_a0_9 = *((s32 *) (((s8 *) temp_s1) + 0x2C));
      if (temp_a0_9 != 0)
      {
        func_22C9A0(temp_a0_9);
      }
    }
    temp_s0_4 = *((u8 **) (((s8 *) temp_s0_3) + 0x2C));
    if (temp_s0_4 != ((void *) 0))
    {
      temp_a0_10 = *((s32 *) (((s8 *) temp_s0_4) + 0x30));
      if (temp_a0_10 != 0)
      {
        remove_render_queue_record(temp_a0_10);
      }
      temp_a0_11 = *((s32 *) (((s8 *) temp_s0_4) + 0x28));
      if (temp_a0_11 != 0)
      {
        func_22C9A0(temp_a0_11);
      }
      temp_a0_12 = *((s32 *) (((s8 *) temp_s0_4) + 0x2C));
      if (temp_a0_12 != 0)
      {
        func_22C9A0(temp_a0_12);
      }
    }
  }
}







