#include "m2c_prelude.h"

s32 FUN_0021c2a0(s32);
void FUN_002569e0(u8 *);
void collect_and_render_records_for_node(s32);
void set_resource_translation_context(s32, s32);
s32 update_render_state_token_pair(s32, s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00256d50(u8 *arg0)
{
  s32 *base;
  u8 *obj;
  u8 *new_var2[2];
  s32 *new_var[2];
  s32 i;
  s32 tok;
  s32 v;
  base = (s32 *) (arg0 + 0x30);
  obj = *((u8 **) (arg0 + 0x30));
  new_var2[0] = D_0046FDFC;
  if ((FUN_0021c2a0(0x80000000) == 0) || ((*((s8 *) (D_00470570 + 0x8975))) != 0))
  {
    return;
  }
  v = *((s32 *) (new_var2[0] + 0xE60));
  D_00470704 = v;
  D_0047070C = 0x04000000;
  D_00470708 = 0;
  set_resource_translation_context(v, 0x04000000);
  D_00470238 = 0;
  collect_and_render_records_for_node(base[1]);
  collect_and_render_records_for_node(base[2]);
  i = 0;
  new_var[1] = base;
  new_var2[1] = obj;
  for (; i < 2; i++)
  {
    collect_and_render_records_for_node(new_var[1][3]);
    v = new_var[1][5];
    if (v != 0)
    {
      collect_and_render_records_for_node(v);
    }
    tok = update_render_state_token_pair(2, 0x335AB);
    if ((*((s16 *) (new_var2[1] + 0x30))) != 0)
    {
      collect_and_render_records_for_node(new_var[1][7]);
    }
    update_render_state_token_pair(2, tok);
    new_var[1]++;
    new_var2[1] += 2;
  }

  FUN_002569e0(obj);
  for (i = 0; i < 2; i++)
  {
    v = base[11];
    if (v != 0)
    {
      collect_and_render_records_for_node(v);
    }
    base++;
  }

}











