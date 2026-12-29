#include "m2c_prelude.h"
s32 apply_character_animation_distance_delta(u8 *, s32, f32);
void dispatch_character_action_callback(s32, void *);
s32 query_character_animation_response_variant(u8 *);
f32 query_collision_height(s32, f32, f32);
void record_character_animation_status_event(s32, u8 *);
f32 scale_normalize_xyz_copy_and_return_length(f32 *, const f32 *, f32);
extern void (*D_00468500[])(u8 *);
extern u8 *D_00470570;
#define F(p,t,o) (*(t *)((u8 *)(p)+(o)))
typedef struct { u8 pad[0x2018]; s8 state; } Character;
typedef struct { s16 value; s16 pad; } Entry;
s32 FUN_001bfd60(u8 *arg0)
{
  s32 selected;
  union { u128 alignment; f32 values[4]; } vector;
  struct { u8 *first; u8 *second; u128 reserved; } pair;
  s32 limit;
  s32 variant;
  u8 *other;
  u8 *src;
  u8 *dst;
  s32 flags;
  if ((*((s32 *) (((u8 *) D_00470570) + 0x88F8))) != 4)
  {
    return 0;
  }
  if ((*((s16 *) (((u8 *) D_00470570) + 0x8944))) != 0)
  {
    return 0;
  }
  if ((*((s8 *) (((u8 *) arg0) + 0x201A))) >= 3)
  {
    return 0;
  }
  if ((*((s8 *) (arg0 + 0x2018))) == 0)
  {
    if (*((s32 *) (arg0 + 0xB70)) != 0xEA) limit = 3; else limit = 10;

    if ((!((*((f32 *) (arg0 + 0xCB8))) <= ((f32) limit))) && ((*((s16 *) (arg0 + 0x13A4))) > (-1)))
    {
      Entry *entries = (Entry *)(arg0+0x14C4);
      selected = 1;
      if ((*((s32 *) (arg0 + 0x13B4))) == 1)
      {
        s32 entry = entries[*((s32 *) (arg0 + 0x13C0))].value;
        if (entry == (-1))
        {
          selected = 2;
        }
        else
        {
          if (entry == 1)
          {
            selected = 3;
          }
          else { selected = 1; }
        }
      }
      else
      {
        selected = 0;
      }
      *((s8 *) (arg0 + 0x2018)) = selected;
    }
  }
  if ((*((s8 *) (arg0 + 0x2017))) == 0)
  {
    return 0;
  }
  if ((*((s8 *) (arg0 + 0x2013))) != 0)
  {
    return 0;
  }
  if ((*((s8 *) (arg0 + 0x200F))) != 0)
  {
    return 0;
  }
  if (!apply_character_animation_distance_delta(arg0, 10, 1000.0f))
  {
    return 0;
  }
  variant = *((s8 *) (arg0 + 0x2018));
  if ((*((s16 *) (arg0 + 0x13A4))) <= (-1))
  {
    variant = query_character_animation_response_variant(arg0);
  }
  if (!variant)
  {
    return 0;
  }
  other = *((u8 **) (arg0 + 0x1354));
  if (((*((s16 *) (((u8 *) other) + 0xCAC))) == 20) && ((8.0f + (*((f32 *) (((u8 *) other) + 0x1830)))) < (*((f32 *) (((u8 *) other) + 0x182C)))))
  {
    scale_normalize_xyz_copy_and_return_length(vector.values, (const f32 *)(other + 0xD0), *((f32 *) (((u8 *) other) + 0x1828)));
    src = (*((u8 **) (arg0 + 0x1354))) + 0xF0;
    dst = (u8 *) vector.values;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(dst)
lqc2 vf2, 0(src)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
    if (*(s8 *)(arg0+0x2010)!=0)
    {
      if (D_00470570)
      {
        flags = *((s32 *) (((u8 *) D_00470570) + 0x8AA8));
        flags = flags & 0x100;
      }
      else
      {
        flags = 0;
      }
      if (flags)
      {
        return 0;
      }
      pair.first = arg0;
      pair.second = *((u8 **) (arg0 + 0x1354));
      dispatch_character_action_callback(5, &pair);
    }
    else
    {
      if (D_00470570)
      {
        flags = *((s32 *) (((u8 *) D_00470570) + 0x8AA8));
        flags = flags & 0x40;
      }
      else
      {
        flags = 0;
      }
      if (flags)
      {
        return 0;
      }
      ;
      if (((((((*((s32 *) (arg0 + 0xB9C))) == 14) || ((*((s32 *) (arg0 + 0xB9C))) == 15)) || ((*((s32 *) (arg0 + 0xB9C))) == 17)) || ((*((s32 *) (arg0 + 0xB9C))) == 85)) || ((*((s32 *) (arg0 + 0xB9C))) == 87)) || ((*((s32 *) (arg0 + 0xB9C))) == 77))
      {
        return 0;
      }
      if (vector.values[1] < (15.0f + query_collision_height(0, vector.values[0], vector.values[2])))
      {
        return 0;
      }
      src = (u8 *) vector.values;
      dst = arg0 + 0x100;
      /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
      *(s16 *)(arg0+0xCB4)=(s16)variant;
      *(s8 *)(arg0+0x2004)=1;
      *(s8 *)(arg0+0x1FFB)=1;
      *(s16 *)(arg0+0xCB6)=0;
      *(s8 *)(arg0+0x2006)=0;
      D_00468500[0](arg0);
      record_character_animation_status_event(1, arg0);
      apply_character_animation_distance_delta(arg0, 0, 1000.0f);
    }
  }
  return 1;
}








