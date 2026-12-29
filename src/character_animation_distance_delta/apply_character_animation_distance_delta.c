#include "m2c_prelude.h"
s32 count_character_animation_selector_matches(s32,s32);
#define F(o) (*(f32 *)(arg0+(o)))
#define B(o) (*(s8 *)(arg0+(o)))
#define P(o) (*(u8 **)(arg0+(o)))
typedef struct { s8 target; u8 reserved[19]; } DistanceEntry;
static inline f32 limit(u8 *arg0) {
 if(**(s16 **)(arg0+0xBB0)!=0 && count_character_animation_selector_matches(0,27)>0) return 0.0f;
 { s32 index = *(s32 *) (arg0 + 0xBA4); u8 *table = *(u8 **) (arg0 + 0x1CF8);
   return (f32) (((DistanceEntry *) (table + 0xDD))[index].target * 1000); }
}
s32 apply_character_animation_distance_delta(u8 *arg0, s32 arg1, f32 fparg0)
{
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  s32 result = 1;
  if (fparg0 <= 0.0f)
  {
    if (((*((s8 *) (arg0 + 0x2010))) != 0) && (!(arg1 & 16)))
    {
      return 1;
    }
    if (((*((s8 *) (arg0 + 0x1FF8))) != (-1)) && (!(arg1 & 2)))
    {
      *((f32 *) (arg0 + 0x17D0)) -= fparg0;
      *((f32 *) (arg0 + 0x17D0)) = ((*((f32 *) (arg0 + 0x17D4))) < (*((f32 *) (arg0 + 0x17D0)))) ? (*((f32 *) (arg0 + 0x17D4))) : (*((f32 *) (arg0 + 0x17D0)));
      if (((*((s8 *) (arg0 + 0x1FD7))) > 0) || ((*((s8 *) ((*((u8 **) (arg0 + 0x1354))) + 0x1FD7))) > 0))
      {
        if (((*(*((s16 **) (arg0 + 0xBB0)))) != 0) && (count_character_animation_selector_matches(0, 27) > 0))
        {
          b = 0.0f;
        }
        else
        {
        {
          s32 index = *(s32 *) (arg0 + 0xBA4);
          u8 *table = *(u8 **) (arg0 + 0x1CF8);
          b = (f32) (((DistanceEntry *) (table + 0xDD))[index].target * 1000);
        }
        }
        a = *((f32 *) (arg0 + 0x17D0));
        a = (b < a) ? (limit(arg0)) : (a);
        *((f32 *) (arg0 + 0x17D0)) = a;
      }
      if (((*((f32 *) (arg0 + 0x1854))) <= 0.0f) && ((*((f32 *) (arg0 + 0x17D0))) == (*((f32 *) (arg0 + 0x17D4)))))
      {
        *((f32 *) (arg0 + 0x1854)) = 180.0f;
      }
    }
    return 1;
  }
  if (!(arg1 & 4))
  {
    fparg0 *= *((f32 *) (arg0 + 0x1A20));
    fparg0 = (fparg0 > 0.0f) ? fparg0 : 0.0f;
  }
  if (arg1 & 8)
  {
    if (((*((s8 *) (arg0 + 0x1FD5))) > 0) || ((*((s8 *) ((*((u8 **) (arg0 + 0x1354))) + 0x1FD5))) > 0))
    {
      fparg0 *= 2.0f;
    }
    if (((*((s8 *) (arg0 + 0x1FD6))) > 0) || ((*((s8 *) ((*((u8 **) (arg0 + 0x1354))) + 0x1FD6))) > 0))
    {
      fparg0 *= 0.5f;
    }
  }
  a=F(0x1A40);
  c=(a>0.0f)?F(0x17D4):F(0x17D0);
  if(B(0x2010)!=0) {
    b=(a>0.0f)?F(0x17D4):F(0x17E0);
    c=(c>b)?c:((a>0.0f)?F(0x17D4):F(0x17E0));
  }
  if (!(fparg0 <= c))
  {
    result = 0;
  }
  if (arg1 & 1)
  {
    return result;
  }
  if (arg1 & 2)
  {
    return result;
  }
  if ((*((s8 *) (arg0 + 0x200A))) != 0)
  {
    *((f32 *) (arg0 + 0x17D0)) = *((f32 *) (arg0 + 0x17D4));
    return (s32) fparg0;
  }
  d = *((f32 *) (arg0 + 0x17D0));
  if (d < fparg0)
  {
    *((f32 *) (arg0 + 0x17D0)) = 0.0f;
    return (s32) d;
  }
  *((f32 *) (arg0 + 0x17D0)) = d - fparg0;
  return (s32) fparg0;
}





