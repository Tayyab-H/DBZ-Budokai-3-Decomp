#include "m2c_prelude.h"

M2C_UNK collect_render_queue_records();
M2C_UNK render_record_negative_mode();
M2C_UNK render_record_nonnegative_mode();
M2C_UNK set_render_dispatch_mode();
M2C_UNK sort_render_queue_by_integer_key();
extern s32 D_004706BC;
typedef struct { u8 *node; f32 key; } RenderEntry;
extern RenderEntry *D_004706C0;

void collect_and_render_records_for_node(u8 *arg0)
{
  s32 temp_a0_2;
  s32 new_var[2];
  s32 var_s1;
  u8 *temp_a0;
  u8 *temp_a0_4;
  temp_a0 = *((u8 **) (((s8 *) arg0) + 0x30));
  if (temp_a0 != ((void *) 0))
  {
    temp_a0_2 = D_004706BC;
    D_004706C0[temp_a0_2].node = temp_a0;
    D_004706C0[D_004706BC].key = 100.0f * *(f32 *)(temp_a0 + 0x28);
    D_004706BC += 1;
  }
  temp_a0_2 = *((s32 *) (((s8 *) arg0) + 0x28));
  if (temp_a0_2 != 0)
  {
    collect_render_queue_records(temp_a0_2);
  }
  new_var[0] = *((s32 *) (((s8 *) arg0) + 0x2C));
  if (new_var[0] != 0)
  {
    collect_render_queue_records(new_var[0]);
  }
  if (D_004706BC > (2 - 1))
  {
    sort_render_queue_by_integer_key(D_004706C0, D_004706C0 + (D_004706BC - 1));
  }
  set_render_dispatch_mode(1);
  var_s1 = 0;
  if (0 < D_004706BC)
  {
    new_var[1] = 0;
    do
    {
      temp_a0_4 = ((RenderEntry *)((u8 *)D_004706C0 + new_var[1]))->node;
      if ((*((s32 *) (((s8 *) temp_a0_4) + 4))) & 1)
      {
        if ((*((s16 *) (((s8 *) temp_a0_4) + 0x18))) >= 0)
        {
          render_record_nonnegative_mode(temp_a0_4);
        }
        else
        {
          render_record_negative_mode(temp_a0_4);
        }
      }
      var_s1 += 1;
      new_var[1] += 8;
    }
    while (var_s1 < D_004706BC);
  }
  set_render_dispatch_mode(0);
  D_004706BC = 0;
}


