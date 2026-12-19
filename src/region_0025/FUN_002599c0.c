#include "m2c_prelude.h"

void FUN_0022bff0(s32 a0, f32 f12);
void mark_render_active_entry(s32 a0, s32 a1);
void retire_tcb_record(u8 *a0);
void set_resource_translation_context(s32 a0, s32 a1);
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_00470710;
extern u8 *D_0058D4D0[];

void FUN_002599c0(u8 *arg0)
{
  u8 *s0 = arg0 + 0x30;
  u8 **new_var;
  s32 v1;
  u8 **s1;
  u8 *v;
  u8 *a;
  a = D_0046FDFC;
  if (D_00470570 != 0)
  {
    v1 = *((s32 *) (D_00470570 + 0x88EC));
  }
  else
  {
    v1 = 0;
  }
  if (v1 == 0)
  {
    {
      s32 t = *((s32 *) (a + 0xE84));
      D_00470704 = t;
      D_0047070C = 0x04010000;
      D_00470708 = 0;
      set_resource_translation_context(t, 0x04010000);
    }
    D_00470238 = 0;
    switch (*((s32 *) (s0 + 4)))
    {
      case 1:
        FUN_0022bff0(*((s32 *) (s0 + 0x18)), *((f32 *) (s0 + 0xC)));
        break;

      case 0:
        if ((*((f32 *) (s0 + 8))) < 11.0f)
      {
        FUN_0022bff0(*((s32 *) (s0 + 0x18)), 1.0f);
      }
        *((f32 *) (s0 + 8)) = (*((f32 *) (s0 + 8))) + D_00470710;
        break;

      case 2:
        if ((*((f32 *) (s0 + 8))) < 11.0f)
      {
        FUN_0022bff0(*((s32 *) (s0 + 0x18)), 1.0f);
      }
      else
      {
        s1 = &D_0058D4D0[*((s32 *) (s0 + 0x14))];
        v = *s1;
        if (v != 0)
        {
          u8 **s2 = (u8 **) (v + 0x30);
          s1 = &D_0058D4D0[*((s32 *) (s0 + 0x14))];
          if ((*((s32 *) (v + 0x48))) != 0)
          {
            mark_render_active_entry(*((s32 *) (v + 0x48)), 1);
          }
          if ((*s2) != 0)
          {
            retire_tcb_record(*s2);
          }
          retire_tcb_record(*s1);
          *s1 = 0;
        }
      }
        *((f32 *) (s0 + 8)) = (*((f32 *) (s0 + 8))) + D_00470710;
        break;

    }

  }
}



