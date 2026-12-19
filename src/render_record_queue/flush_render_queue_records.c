#include "m2c_prelude.h"

M2C_UNK render_record_negative_mode();
M2C_UNK render_record_nonnegative_mode();
M2C_UNK set_render_dispatch_mode();
M2C_UNK sort_render_queue_by_integer_key();
extern s32 D_004706BC;
extern s32 D_004706C0;

void flush_render_queue_records(void)
{
  s32 new_var[2];
  u8 *temp_a0;
  if (D_004706BC > (2 - 1))
  {
    sort_render_queue_by_integer_key(D_004706C0, D_004706C0 + ((D_004706BC - 1) * 8));
  }
  set_render_dispatch_mode(1);
  new_var[0] = 0;
  if (0 < D_004706BC)
  {
    new_var[1] = 0;
    do
    {
      temp_a0 = (unsigned char *) (*((s32 *) (D_004706C0 + new_var[1])));
      if ((*((s32 *) (((s8 *) temp_a0) + 4))) & 1)
      {
        if ((*((s16 *) (((s8 *) temp_a0) + 0x18))) >= 0)
        {
          render_record_nonnegative_mode(temp_a0);
        }
        else
        {
          render_record_negative_mode(temp_a0);
        }
      }
      new_var[0] += 1;
      new_var[1] += 8;
    }
    while (new_var[0] < D_004706BC);
  }
  set_render_dispatch_mode(0);
  D_004706BC = 0;
}

