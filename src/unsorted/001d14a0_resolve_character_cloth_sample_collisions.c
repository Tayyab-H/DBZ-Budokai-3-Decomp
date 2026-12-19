#include "m2c_prelude.h"
#include "vector_math.h"
extern u8 *D_0047058C;
void resolve_character_cloth_sample_collisions(void)
{
  f32 sp70[4] __attribute__((aligned(16)));
  f32 sp60[4] __attribute__((aligned(16)));
  u8 *ctx = D_0047058C;
  u8 *sample;
  u8 *sphere;
  u32 n;
  u32 count = *((u32 *) (ctx + 0x78));
  sphere = *((u8 **) (ctx + 0x7C));
  if (count)
  {
    do
    {
      sample = *((u8 **) (ctx + 0x54));
      n = (u32)(s32)*((s16 *) (ctx + 0x6A));
      do
      {
        if (!((*((s32 *) (sample + 0x70))) & 1))
        {
          u8 *delta = (u8 *) (&sp70);
          /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(sample)
lqc2 vf2, 0(sphere)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(delta)
}
          if (squared_length_xyz(sp70) <= (*((f32 *) (sphere + 0x34))))
          {
            scale_normalize_xyz_copy_and_return_length(*(f32 *)(sphere + 0x30), sp70, sp70);
            {
              u8 *delta = (u8 *) (&sp70);
              /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(sphere)
lqc2 vf2, 0(delta)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(sample)
}
            }
            normalize_vector3_in_place(sp70);
            scale_vector4(dot_product_xyz(sp70, (const f32 *)(sample + 0x40)), sp60, sp70);
            {
              u8 *velocity = sample + 0x40;
              u8 *scaled = (u8 *) (&sp60);
              /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(velocity)
lqc2 vf2, 0(scaled)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(velocity)
}
              {
                u8 *clear_ptr = sample + 0x30;
                /* VU0 macro code */
                asm volatile {
                  sqc2 vf0, 0(clear_ptr)
                }
              }
            }
          }
        }
        --n;
        sample += 0x80;
      }
      while (n);
      --count;
      sphere += 0x40;
    }
    while (count);
  }
}
