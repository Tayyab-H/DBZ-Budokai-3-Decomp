#include "m2c_prelude.h"

M2C_UNK FUN_002e2290();
s32 build_render_node_from_source(s32, f32);
M2C_UNK set_resource_translation_context();
extern f32 D_0047018C;
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470940;
extern void FUN_002e2850();

void FUN_002e2e50(u8 *arg0)
{
  s16 tmp[2];
  f32 *new_var;
  f32 temp_f1;
  s32 temp_a0;
  u8 *temp_s0;
  u8 *temp_s2;
  temp_s0 = *((u8 **) (arg0 + 0x30));
  FUN_002e2290(temp_s0);
  temp_f1 = (*((f32 *) (temp_s0 + 8))) - D_004703BC;
  *((f32 *) (temp_s0 + 8)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((s8 *) (temp_s0 + 4)) = 2;
    temp_s2 = D_00470940;
    temp_a0 = *((s32 *) (temp_s2 + 0xC));
    D_00470704 = temp_a0;
    D_0047070C = 0x6000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x6000);
    D_00470238 = 0;
    {
      f32 *p = new_var = (f32 *) tmp;
      *p = D_0047018C;
      *((s32 *) (temp_s0 + 0x1C)) = build_render_node_from_source(*((s32 *) ((*((s32 *) ((*((u8 **) (temp_s2 + 8))) + 0x14))) + (tmp[*((s8 *) (temp_s0 + 2))] * 4))), 0.0f);
    }
    {
      void *f = (void *) FUN_002e2850;
      if (!f)
      {
        f = 0;
      }
      *((void **) (arg0 + 0x1C)) = f;
    }
  }
}

