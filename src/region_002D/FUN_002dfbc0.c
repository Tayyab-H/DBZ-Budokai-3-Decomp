#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_002dfbc0 (.L002DFDE0). */

M2C_UNK flush_render_queue_records();
M2C_UNK set_render_runtime_word_00470714();
extern s8 D_004703F4;
extern u8 *D_00470934;
extern s16 D_004E05F8[];
extern void FUN_002dab30();
extern void FUN_002dae10();
extern void FUN_002db0e0();
extern void FUN_002db3b0();

void FUN_002dfbc0(void)
{
  M2C_UNK (*temp_v0)();
  M2C_UNK (*temp_v0_10)();
  M2C_UNK (*temp_v0_11)();
  M2C_UNK (*temp_v0_2)();
  M2C_UNK (*temp_v0_3)();
  M2C_UNK (*temp_v0_4)();
  M2C_UNK (*temp_v0_5)();
  M2C_UNK (*temp_v0_6)();
  M2C_UNK (*temp_v0_7)();
  M2C_UNK (*temp_v0_8)();
  s8 *new_var;
  f32 *new_var2;
  M2C_UNK (*temp_v0_9)();
  M2C_UNK (*temp_v1)();
  f32 temp_f0;
  f32 temp_f1;
  f32 var_f2;
  u8 *temp_s0;
  temp_s0 = D_00470934;
  set_render_runtime_word_00470714(*D_004E05F8);
  temp_v0 = *((M2C_UNK (**)()) (((s8 *) temp_s0) + 0x344));
  new_var = (s8 *) temp_s0;
  if (temp_v0 != ((void *) 0))
  {
    temp_v0();
  }
  temp_v1 = *((M2C_UNK (**)()) (new_var + 0x344));
  if ((((temp_v1 == (&FUN_002db3b0)) || (temp_v1 == (&FUN_002db0e0))) || (temp_v1 == (&FUN_002dab30))) || (temp_v1 == (&FUN_002dae10)))
  {
    flush_render_queue_records();
    return;
  }
  {
    temp_v0_2 = *((M2C_UNK (**)()) (new_var + 0x348));
    if (temp_v0_2 != ((void *) 0))
    {
      temp_v0_2();
    }
    temp_v0_3 = *((M2C_UNK (**)()) (new_var + 0x34C));
    if (temp_v0_3 != ((void *) 0))
    {
      temp_v0_3();
    }
    temp_v0_4 = *((M2C_UNK (**)()) (new_var + 0x350));
    if (temp_v0_4 != ((void *) 0))
    {
      temp_v0_4();
    }
    temp_v0_5 = *((M2C_UNK (**)()) (new_var + 0x354));
    if (temp_v0_5 != ((void *) 0))
    {
      temp_v0_5();
    }
    temp_v0_6 = *((M2C_UNK (**)()) (new_var + 0x358));
    if (temp_v0_6 != ((void *) 0))
    {
      temp_v0_6();
    }
    temp_v0_7 = *((M2C_UNK (**)()) (new_var + 0x35C));
    if (temp_v0_7 != ((void *) 0))
    {
      temp_v0_7();
    }
    if (D_004703F4 != 3)
    {
      var_f2 = 1.0f;
    }
    else
    {
      var_f2 = 1.2f;
    }
    temp_f1 = (*((f32 *) (new_var + 0x3A4)) = (*((f32 *) (new_var + 0x3A4))) + var_f2);
    if (!(temp_f1 <= 35.0f))
    {
      *((f32 *) (new_var + 0x3CC)) = 1.0f;
      *((f32 *) (new_var + 0x3BC)) = 1.0f;
    }
    else
    {
      if (!(temp_f1 <= 25.0f))
      {
        temp_f0 = (temp_f1 - 25.0f) / 10.0f;
        *((f32 *) (new_var + 0x3CC)) = temp_f0;
        *((f32 *) (new_var + 0x3BC)) = temp_f0;
      }
      else
      {
        *((f32 *) (new_var + 0x3CC)) = 0.0f;
        *((f32 *) (new_var + 0x3BC)) = 0.0f;
      }
    }
    temp_v0_8 = *((M2C_UNK (**)()) (new_var + 0x360));
    if (temp_v0_8 != ((void *) 0))
    {
      temp_v0_8();
    }
    temp_v0_9 = *((M2C_UNK (**)()) (new_var + 0x364));
    if (temp_v0_9 != ((void *) 0))
    {
      temp_v0_9();
    }
    temp_v0_10 = *((M2C_UNK (**)()) (new_var + 0x368));
    if (temp_v0_10 != ((void *) 0))
    {
      temp_v0_10();
    }
    temp_v0_11 = *((M2C_UNK (**)()) (new_var + 0x36C));
    if (temp_v0_11 != ((void *) 0))
    {
      temp_v0_11();
    }
  }
  flush_render_queue_records();
}




