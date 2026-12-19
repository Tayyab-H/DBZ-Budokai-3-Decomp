#include "m2c_prelude.h"

void rebuild_gs_overlay_packet_layout(void);
extern M2C_UNK D_00459400[];
extern volatile f32 D_004703D0;
extern s32 D_004703D4;
extern s8 D_004703FC;
extern s8 D_00470400;
extern volatile s32 D_00470418;
extern u32 D_00470424;

void set_gs_overlay_level(f32 level)
{
  f32 old;
  u8 *p;
  u16 a;
  u16 b;
  u16 c;
  u16 d;
  s32 value;
  s32 inverse;
  int new_var;
  u32 count;
  old = D_004703D0;
  if (old != level)
  {
    D_004703D0 = level;
    D_004703D4 = (s32) (8.0f * (1.0f - D_004703D0));
    if ((old != 0.0f) ^ (level != 0.0f))
    {
      rebuild_gs_overlay_packet_layout();
      return;
    }
    if ((D_004703FC == 0) || (D_00470400 == 0))
    {
      p = (u8 *) (((u32) D_00459400) | 0x20000000);
      value = D_004703D4;
      inverse = 16 - value;
      p += 0xB0;
      a = value;
      new_var = D_00470418 * 16;
      b = new_var + ((0, value));
      c = inverse;
      new_var = D_00470418 * 16;
      d = new_var + inverse;
      count = D_00470424 >> 6;
      while (count != 0)
      {
        *((u16 *) (p + 0x12)) = a;
        *((u16 *) (p + 0x32)) = b;
        *((u16 *) (p + 0x72)) = c;
        *((u16 *) (p + 0x92)) = d;
        count--;
        p += 0xC0;
      }

    }
  }
}



