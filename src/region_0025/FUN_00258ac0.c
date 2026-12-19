#include "m2c_prelude.h"

s32 FUN_0021c2a0();
M2C_UNK FUN_0021c460();
M2C_UNK collect_and_render_records_for_node();
extern u8 *D_00470570;

void FUN_00258ac0(u8 *arg0)
{
  u8 *base = arg0 + 0x30;
  u8 *state = *((u8 **) (arg0 + 0x30));
  s32 i;
  u8 *p;
  s32 flag;
  s32 node;
  FUN_0021c460(*((s32 *) (state + 0x34)));
  do
  {
    if (FUN_0021c2a0(0x80000000) == 0) goto stop;
    flag = 0;
    if (D_00470570 != 0)
    {
      flag = *((s8 *) (D_00470570 + 0x8975));
    }
    if (flag == 1)
    {
      if ((!D_00470570) && (!D_00470570))
      {
      }
      stop: return;
    }
    node = *((s32 *) (base + 4));
    if (node != 0)
    {
      collect_and_render_records_for_node(node);
    }
    node = *((s32 *) (state + 4));
    if ((node == 0) || (node == 3))
    {
      return;
    }
    i = 0;
    p = base;
    do
    {
      node = *((s32 *) (p + 0x10));
      if (node != 0)
      {
        collect_and_render_records_for_node(node);
      }
      i++;
      p += 4;
    }
    while (i < 5);
    node = *((s32 *) (base + 0x24));
    if (node != 0)
    {
      collect_and_render_records_for_node(node);
    }
    node = *((s32 *) (base + 8));
    if (node != 0)
    {
      collect_and_render_records_for_node(node);
    }
    node = *((s32 *) (base + 0x28));
    if (node != 0)
    {
      collect_and_render_records_for_node(node);
    }
    if ((*((s32 *) (state + 4))) == 1)
    {
      node = *((s32 *) (base + 0xC));
      if (node != 0)
      {
        collect_and_render_records_for_node(node);
      }
    }
  }
  while (0);
}

