#include "m2c_prelude.h"

void pop_render_state_record();
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 D_005BCD20[];
extern void FUN_002af0a0();

s32 FUN_002af170(void *arg0, void *arg1)
{
  s8 *p = *((s8 **) (((s8 *) arg1) + 0x2C));
  s32 idx = *(*((s32 **) arg0));
  s8 *new_var;
  s8 *e = (s8 *)(D_005BCD20 + (idx * 0xA0)) + ((*((s32 *) (p + 4))) * 0x28);
  s32 a;
  s32 b;
  s32 c;
  new_var = (s8 *) arg0;
  *((f32 *) (new_var + 0x30)) = 1.0f + (*((f32 *) p));
  pop_render_state_record(arg0, D_005BCD20, idx);
  a = *((s32 *) (e + 0x10));
  b = *((s32 *) (e + 0x14));
  c = *((s32 *) (e + 8));
  D_00470704 = c;
  D_0047070C = b;
  D_00470708 = a;
  set_resource_translation_context(c, b);
  D_00470238 = a;
  *((void **) (new_var + 0x10)) = (void *) FUN_002af0a0;
  return 3;
}

