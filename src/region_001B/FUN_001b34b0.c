#include "m2c_prelude.h"
s32 FUN_001e9290(void *);
s32 count_matching_character_mask_entries(s32);
void set_character_animation_scale_by_key(s32, f32);
void update_character_contact_query_state(void *, s32);
extern void *D_00470570;
typedef struct {
 u8 pad0[0x44]; f32 pos; u8 pad1[0xC9C-0x48]; f32 rate; f32 amount;
 u8 pad2[0x1350-0xCA4]; s32 anim;
 u8 pad3[0x13A4-0x1354]; s16 key;
 u8 pad4[0x17BC-0x13A6]; s32 state;
 u8 pad5[0x1844-0x17C0]; f32 base;
 u8 pad6[0x18A8-0x1848]; f32 remaining;
 u8 pad7[0x1FF9-0x18AC]; s8 flag;
} Obj;
static inline f32 clamp(f32 x){if(x>1.0f)x=1.0f;else x=x<0.0f?0.0f:x;return x;}
void FUN_001b34b0(Obj *obj)
{
  f32 dt = (*((f32 *) (((s8 *) D_00470570) + 0x88F0))) * obj->rate;
  f32 count;
  s16 key;
  if (((*((s16 *) (((s8 *) D_00470570) + 0x8944))) == 0) && ((*((s8 *) (((s8 *) D_00470570) + 0x8AB2))) == 0))
  {
    key = obj->key;
    if (key > (0 - 1))
    {
      count = count_matching_character_mask_entries(key);
    }
    else
    {
      count = FUN_001e9290(obj);
    }
    if (!(count <= 0.0f))
    {
      obj->amount += (0.05f * dt) * count;
    }
    else
    {
      obj->amount -= 0.01f * dt;
    }
    obj->amount = clamp(obj->amount);
    obj->remaining -= 1.0f + (2.0f * obj->amount);
    if (obj->remaining < 0.0f)
    {
      obj->remaining = 0.0f;
    }
    set_character_animation_scale_by_key(obj->anim, 1.0f + obj->amount);
  }
  update_character_contact_query_state(obj, 0);
  if (obj->flag == 0)
  {
    obj->pos = obj->base;
  }
  obj->state = 0;
}

