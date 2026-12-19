#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK mark_render_active_entries_by_state_mask();
M2C_UNK retire_tcb_record();
extern u8 *D_00470748;
extern s32 D_0047074C;
extern u8 *D_0058D4D0[4];
extern u8 *D_0058D4E0[6];

void FUN_00259fe0(void)
{
  s32 i;
  u8 *p;
  u8 **new_var;
  for (i = 0; i < 6; i++)
  {
    if (D_0058D4E0[i] != 0)
    {
      retire_tcb_record(D_0058D4E0[i]);
      D_0058D4E0[i] = 0;
    }
  }

  for (i = 0; i < 4; i++)
  {
    p = D_0058D4D0[i];
    if (p != 0)
    {
      if ((*((u8 **) (p + 0x30))) != 0)
      {
        retire_tcb_record(*(new_var = (u8 **) (p + 0x30)));
        *new_var = 0;
      }
      retire_tcb_record(D_0058D4D0[i]);
      D_0058D4D0[i] = 0;
    }
  }

  mark_render_active_entries_by_state_mask(0x1000, 0x02000008, 0, 1);
  if (D_0047074C != 0)
  {
    collect_render_node_graph(D_0047074C, 1);
    D_0047074C = 0;
  }
  if (D_00470748 != ((void *) 0))
  {
    retire_tcb_record(D_00470748);
    D_0047074C = 0;
  }
}


