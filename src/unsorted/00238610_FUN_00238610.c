#include "m2c_prelude.h"
s32 acquire_render_record_node(s32, float); 
s32 build_render_node_from_source(s32, float); 
void set_resource_translation_context(s32, s32); 
extern u8 D_0046A980[], D_0046A982[], D_0046A984[], D_0046A988[];
extern u8 *D_0046FDFC;
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;

s32 FUN_00238610(s32 arg0)
{
  s32 result;
  s16 kind;
  s32 new_var[2];
  s32 flags;
  s32 new_var2;
  u8 *src;
  u8 *base;
  ;
  base = D_0046FDFC;
  ;
  new_var[0] = 0;
  src = 0;
  new_var2 = new_var[0];
  flags = 0;
  switch (*((s16 *) (D_0046A980 + (arg0 * 12))))
  {
    case 0:
      src = *((u8 **) (base + 0xED4));
      break;

    case 1:
      src = *((u8 **) (base + 0xE88));
      break;

  }

  kind = *((s16 *) (D_0046A982 + (arg0 * 12)));
  switch (kind)
  {
    case 0:
      flags = *((s32 *) (base + 0xED0));
      new_var[0] = flags;
      flags = 0x04030000;
      break;

    case 1:
      new_var[0] = *((s32 *) (base + 0xE84));
      flags = 0x04010000;
      break;

  }

  if (new_var[0] == 0)
  {
    return 0;
  }
  if (src != 0)
  {
    D_00470704 = new_var[0];
    D_0047070C = flags;
    D_00470708 = 0;
    set_resource_translation_context(new_var[0], flags);
    D_00470238 = 0;
    if ((*((s32 *) (D_0046A984 + (arg0 * 12)))) == 0)
    {
      return acquire_render_record_node((*((s32 **) (src + 0x1C)))[*((s16 *) (D_0046A988 + (arg0 * 12)))], 0.0f);
    }
    else
    {
      return build_render_node_from_source((*((s32 **) (src + 0x14)))[*((s16 *) (D_0046A988 + (arg0 * 12)))], 0.0f);
    }
  }
  else
  {
    return 0;
  }
  return result;
}

