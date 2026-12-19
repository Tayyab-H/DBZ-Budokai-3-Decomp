#include "m2c_prelude.h"

M2C_UNK flush_render_queue_records();
M2C_UNK set_render_runtime_word_00470714();
extern void *D_00470934;
extern s16 D_004E05F8;

void FUN_002df6e0(void)
{
  M2C_UNK (*temp_v0)();
  s16 *new_var;
  M2C_UNK (*temp_v0_2)();
  void *temp_s0;
  temp_s0 = D_00470934;
  set_render_runtime_word_00470714(*(s16 *)0x004E05F8);
  temp_v0 = *((M2C_UNK (**)()) (((s8 *) temp_s0) + 0x344));
  if (temp_v0 != ((void *) 0))
  {
    temp_v0();
  }
  temp_v0_2 = *((M2C_UNK (**)()) (((s8 *) temp_s0) + 0x370));
  if (temp_v0_2 != ((void *) 0))
  {
    temp_v0_2();
  }
  flush_render_queue_records();
}

