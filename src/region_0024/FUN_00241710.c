#include "m2c_prelude.h"
u8 *FUN_00240f40(s32,s32);
f32 distance_between_xyz_points(void *,void *);
void normalize_vector3_in_place(void *);
extern s128 D_00450180[];
extern u8 *D_0046FE44,*D_00470570;
void FUN_00241710(s32 arg0)
{
  s128 sp60;
  s128 sp50;
  u8 *actor = (u8 *) ((D_00470570 + (arg0 * 0x2020)) + 0x830);
  u8 *temp_s2 = (u8 *) (D_0046FE44 + (arg0 << 7));
  u8 *first = FUN_00240f40(arg0, 0);
  u8 *second = FUN_00240f40(arg0, 1);
  u8 *new_var3;
  f32 distance;
  f32 height;
  {
    struct Vector
    {
      s128 v;
    };
    *((struct Vector *) (&sp50)) = *((struct Vector *) D_00450180);
  }
  distance = distance_between_xyz_points(actor + 0x650, temp_s2 + 0x10);
  height = (*((f32 *) (actor + 0x654))) - (*((f32 *) (temp_s2 + 0x14)));
  if (((*((s16 *) (actor + 0xCAC))) == 15) && (!(height <= 0.1f)))
  {
    {
      u8 *vu_ptr0 = (u8 *) (&sp50);
      f32 fraction=0.9f;
      u32 vu_scale;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(temp_s2)
mfc1 vu_scale, fraction
nop
qmtc2 vu_scale, vf3
vsub.xyz vf2, vf2, vf1
vaddax.xyz acc, vf1, vf0x
vmaddx.xyz vf1, vf2, vf3x
sqc2 vf1, 0(temp_s2)
}
    }
    (*((s32 *) (temp_s2 + 0x30)))--;
    if ((*((s32 *) (temp_s2 + 0x30))) < 0)
    {
      *((s32 *) (temp_s2 + 0x30)) = 0;
    }
  }
  else
  {
    if ((*((s16 *) (actor + 0xCAC))) == 19)
    {
      {
        u8 *vu_ptr0 = (u8 *) (&sp50);
        f32 fraction=0.9f;
      u32 vu_scale;
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(temp_s2)
mfc1 vu_scale, fraction
nop
qmtc2 vu_scale, vf3
vsub.xyz vf2, vf2, vf1
vaddax.xyz acc, vf1, vf0x
vmaddx.xyz vf1, vf2, vf3x
sqc2 vf1, 0(temp_s2)
}
      }
      (*((s32 *) (temp_s2 + 0x30)))--;
      if ((*((s32 *) (temp_s2 + 0x30))) < 0)
      {
        *((s32 *) (temp_s2 + 0x30)) = 0;
      }
    }
    else
    {
      if (((!(distance < 0.1f)) && (distance < 2.5f)) && ((*((s32 *) (temp_s2 + 0x30))) < 30))
      {
        {
          u8 *vu_ptr2 = (u8 *)&sp60;
          u8 *vu_ptr0 = temp_s2 + 0x10;
          u8 *vu_ptr1 = actor + 0x650;
          /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(vu_ptr1)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr2)
}
        }
        normalize_vector3_in_place(&sp60);
        {
          u8 *vu_ptr0 = (u8 *) (&sp60);
          f32 fraction=0.96f;
      u32 vu_scale;
          /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(temp_s2)
mfc1 vu_scale, fraction
nop
qmtc2 vu_scale, vf3
vsub.xyz vf2, vf2, vf1
vaddax.xyz acc, vf1, vf0x
vmaddx.xyz vf1, vf2, vf3x
sqc2 vf1, 0(temp_s2)
}
        }
        (*((s32 *) (temp_s2 + 0x30)))++;
      }
      else
      {
        if (((!(distance < 2.5f)) && (distance < 10.0f)) && ((*((s32 *) (temp_s2 + 0x30))) < 30))
        {
          {
            u8 *vu_ptr2 = (u8 *)&sp60;
            u8 *vu_ptr0 = temp_s2 + 0x10;
            u8 *vu_ptr1 = actor + 0x650;
            /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(vu_ptr1)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr2)
}
          }
          normalize_vector3_in_place(&sp60);
          {
            u8 *vu_ptr0 = (u8 *) (&sp60);
            f32 fraction=0.9f;
      u32 vu_scale;
            /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(temp_s2)
mfc1 vu_scale, fraction
nop
qmtc2 vu_scale, vf3
vsub.xyz vf2, vf2, vf1
vaddax.xyz acc, vf1, vf0x
vmaddx.xyz vf1, vf2, vf3x
sqc2 vf1, 0(temp_s2)
}
          }
          (*((s32 *) (temp_s2 + 0x30)))++;
        }
        else
        {
          if (!(distance < 10.0f))
          {
            {
              u8 *vu_ptr2 = (u8 *)&sp60;
              u8 *vu_ptr0 = temp_s2 + 0x10;
              u8 *vu_ptr1 = actor + 0x650;
              /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(vu_ptr1)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr2)
}
            }
            normalize_vector3_in_place(&sp60);
            {
              u8 *vu_ptr0 = (u8 *) (&sp60);
              f32 fraction=0.8f;
      u32 vu_scale;
              /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(temp_s2)
mfc1 vu_scale, fraction
nop
qmtc2 vu_scale, vf3
vsub.xyz vf2, vf2, vf1
vaddax.xyz acc, vf1, vf0x
vmaddx.xyz vf1, vf2, vf3x
sqc2 vf1, 0(temp_s2)
}
            }
            (*((s32 *) (temp_s2 + 0x30)))++;
          }
          else
          {
            {
              u8 *vu_ptr0 = (u8 *) (&sp50);
              f32 fraction=0.9f;
      u32 vu_scale;
              /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(temp_s2)
mfc1 vu_scale, fraction
nop
qmtc2 vu_scale, vf3
vsub.xyz vf2, vf2, vf1
vaddax.xyz acc, vf1, vf0x
vmaddx.xyz vf1, vf2, vf3x
sqc2 vf1, 0(temp_s2)
}
            }
            (*((s32 *) (temp_s2 + 0x30)))--;
            if ((*((s32 *) (temp_s2 + 0x30))) < 0)
            {
              *((s32 *) (temp_s2 + 0x30)) = 0;
            }
          }
        }
      }
    }
  }
  *((u8 **) (second + 0x68)) = temp_s2;
  *((u8 **) (first + 0x68)) = temp_s2;
  new_var3 = temp_s2 + 0x10;
  {
    u8 *vu_ptr0 = actor + 0x650;
    u8 *vu_ptr1 = new_var3;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
  }
}


