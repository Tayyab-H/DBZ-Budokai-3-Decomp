#include "m2c_prelude.h"
s32 FUN_002cc4a0(void);
void FUN_001c37f0(u8 *, f32 *);
void scale_vector4(f32, f32 *, const f32 *);
f32 normalize_vector3_in_place(f32 *);
extern u8 *D_00470570;
void FUN_001d8cd0(u8 *arg0)
{
  f32 f1;
  f32 f2;
  f32 f3;
  f32 h;
  f32 y;
  s32 mode;
  u8 *pos;
  u8 *vel;
  mode = FUN_002cc4a0();
  if ((mode == 0) || (mode == 4))
  {
    if ((*((f32 *) (D_00470570 + 0x890C))) <= 1.0f)
    {
      goto start;
    }
  }
  else
  {
    start:
    {
      u8 *src;
      pos=arg0+0xA0;
      vel=arg0+0xB0;
      src=arg0+0x650;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(pos)
sqc2 vf0, 0(vel)
}
    }
    if (((!(*((s16 *) (D_00470570 + 0x8944)))) && ((*((s32 *) (arg0 + 0x1898))) == 0)) && ((*((s32 *) ((*((u8 **) (arg0 + 0x1354))) + 0x1898))) != 0))
    {
      {
        s16 flag = *((s8 *) (arg0 + 0x1FF9));
        if (flag)
        {
          f1 = 1.5f;
        }
        else
        {
          f1 = 6.5f;
        }
      }
      *((f32 *) (pos + 4)) = (*((f32 *) (arg0 + 0x44))) + f1;
      return;
    }
    switch (*((s16 *) (arg0 + 0xCAC)))
    {
      case 16:

      case 20:

      case 22:

      case 17:

      case 40:
        h = *((f32 *) (arg0 + 0x1844));
        if ((*((f32 *) (arg0 + 0x44))) <= (h + (*((f32 *) ((*((u8 **) (arg0 + 0xBB4))) + 0xC)))))
      {
        *((f32 *) (pos + 4)) = 13.0f + h;
      }
        break;

      case 15:
      {
        s16 flag = *((s8 *) (arg0 + 0x1FF9));
        if (flag)
        {
          f2 = 3.0f;
        }
        else
        {
          f2 = 13.0f;
        }
      }
        y = *((f32 *) (arg0 + 0x44));
        y = y + f2;
        if ((*((f32 *) (pos + 4))) < y)
      {
        *((f32 *) (pos + 4)) = y;
      }
        break;

      case 0:

      case 1:

      case 2:

      case 3:

      case 9:

      case 11:

      case 50:

      case 4:

      case 14:

      case 49:
        *((f32 *) pos) = *((f32 *) (arg0 + 0x40));
        *((f32 *) (pos + 8)) = *((f32 *) (arg0 + 0x48));

      default:
      {
        s16 flag = *((s8 *) (arg0 + 0x1FF9));
        if (flag)
        {
          f3 = 3.0f;
        }
        else
        {
          f3 = 13.0f;
        }
      }
        *((f32 *) (pos + 4)) = (*((f32 *) (arg0 + 0x44))) + f3;
        break;

    }

    switch (*((s16 *) (arg0 + 0xCAC)))
    {
      case 9:

      case 11:
        FUN_001c37f0(arg0, (f32 *)vel);
        scale_vector4(0.05f, (f32 *)vel, (const f32 *)vel);
        return;

      case 40:
        *((f32 *) vel) = 0.0f;
        *((f32 *) (vel + 4)) = 0.0f;
        *((f32 *) (vel + 8)) = 1.0f;
        *((f32 *) (vel + 12)) = 1.0f;
        return;

      case 16:

      case 20:

      case 22:

      case 23:
      {
        u8 *src = arg0 + 0xD0;
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(vel)
}
        normalize_vector3_in_place((f32 *)vel);
      }

    }

  }
}


