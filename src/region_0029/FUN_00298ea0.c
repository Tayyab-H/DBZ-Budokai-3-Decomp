#include "m2c_prelude.h"

M2C_UNK FUN_0029a8f0();
M2C_UNK FUN_002b5ef0();
M2C_UNK FUN_002bfd90();
M2C_UNK collect_render_node_graph();
M2C_UNK memset_001258f8();
M2C_UNK release_character_resource_context();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK retire_tcb_records_by_masks();
M2C_UNK thunk_FUN_0028f830();
extern u8 D_005AA550[];
extern u8 D_005AA604[];
extern s32 D_005AA608[];

void FUN_00298ea0(void)
{
  s32 i;
  u8 *q;
  u8 *p;
  s32 j;
  s32 a;
  retire_tcb_records_by_masks(2, 0x20000, 0);
  p = D_005AA550;
  i = 0;
  do
  {
    a = *((s32 *) p);
    if (a != 0)
    {
      release_file_request(a, 0);
    }
    a = *((s32 *) (p + 0x28));
    if (a != 0)
    {
      release_file_work_reference(a);
    }
    i++;
    p += 4;
  }
  while (i < 10);
  q = D_005AA550;
  j = 0;
  do
  {
    a = *((s32 *) (q + 0x94));
    if (a != 0)
    {
      collect_render_node_graph(a, 1);
    }
    j++;
    q += 4;
  }
  while (j < 7);
  if (D_005AA608[0] != 0)
  {
    release_character_resource_context(D_005AA608[0]);
  }
  FUN_002bfd90();
  memset_001258f8(D_005AA550, 0, D_005AA604 - D_005AA550);
  D_005AA608[0] = 0;
  FUN_0029a8f0();
  thunk_FUN_0028f830();
  FUN_002b5ef0();
}

