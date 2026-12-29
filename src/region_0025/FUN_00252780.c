#include "m2c_prelude.h"
extern void *memset_001258f8(void *,s32,u32);
extern f32 normalize_vector3_in_place(f32 *);
extern u8 *D_0046FE54;
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct { f32 unk0; s16 flags,unk6; u8 *owner,*entry; u8 pad[16]; Vector position,direction; } Context;
extern void FUN_00251da0(Context *);
extern void FUN_00251c20(Context *);
void FUN_00252780(s32 selector, u8 *actor)
{
  Context ctx;
  Vector vec;
  s32 index = *((s32 *) ((*((u8 **) (actor + 0x1354))) + 0x1350));
  s32 i;
  u8 *entry;
  s16 value;
  s32 frame;
  memset_001258f8(&ctx, 0, 64);
  {
    u8 *dst = (u8 *) (&ctx.position);
    u8 *src = actor + 0x130;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  {
    u8 *dst = (u8 *) (&vec);
    u8 *src = actor + 0xD0;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  normalize_vector3_in_place(vec.lane);
  {
    u8 *dst = (u8 *) (&ctx.direction);
    u8 *src = (u8 *) (&vec);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  ctx.owner = *((u8 **) (actor + 0x1354));
  i = 0;
  goto test;
  body:
  {
    entry = *((u8 **) (D_0046FE54 + (index * 4)));
    entry += i * 0xF0;
    value = *((s16 *) (entry + 0x16));
    if (value != 0)
    {
      if ((((s64) (((u64) ((s64) value)) << 48)) >> 48) != ((s64) (*((s32 *) ((*((u8 **) (actor + 0x1354))) + 0xBA4)))))
      {
        goto next;
      }
    }
    else
    {
      ;
      if (!(((*((s16 *) (entry + 0xDC))) <= (*((s32 *) ((*((u8 **) (actor + 0x1354))) + 0xBA4)))) && ((*((s16 *) (entry + 0xDE))) >= (*((s32 *) ((*((u8 **) (actor + 0x1354))) + 0xBA4))))))
      {
        goto next;
      }
    }
    if ((selector == (*((s16 *) (entry + 0x12)))) && ((*((s16 *) (entry + 0x10))) == 0xB))
    {
      ctx.entry = entry;
      FUN_00251da0(&ctx);
      FUN_00251c20(&ctx);
    }
  }

  next:
  i++;

  test:
  {
    s32 *count_table = (s32 *) D_0046FE54;
    if (i < count_table[index + 2])
    {
      goto body;
    }
  }

}

