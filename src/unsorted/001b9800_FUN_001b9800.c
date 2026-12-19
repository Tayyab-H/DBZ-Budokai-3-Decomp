#include "m2c_prelude.h"
typedef struct Obj_001B9800_a0 Obj_001B9800_a0;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001B9800:arg0 */
struct Obj_001B9800_a0 {
    u8 pad_0[0xd4];
    f32 unk_D4; /* 0xd4 */
    u8 pad_D8[0x57c];
    f32 unk_654; /* 0x654 */
    u8 pad_658[0x518];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x130];
    f32 unk_CA4; /* 0xca4 */
    f32 unk_CA8; /* 0xca8 */
    s16 unk_CAC; /* 0xcac */
    s16 unk_CAE; /* 0xcae */
    s16 unk_CB0; /* 0xcb0 */
    u16 unk_CB2; /* 0xcb2 */
    u8 pad_CB4[0x4];
    f32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0xae8];
    s32 unk_17A4; /* 0x17a4 */
    u8 pad_17A8[0x4];
    s32 unk_17AC; /* 0x17ac */
    u8 pad_17B0[0x70];
    f32 unk_1820; /* 0x1820 */
    f32 unk_1824; /* 0x1824 */
    f32 unk_1828; /* 0x1828 */
    f32 unk_182C; /* 0x182c */
    s32 unk_1830; /* 0x1830 */
    u8 pad_1834[0x8];
    s8 unk_183C; /* 0x183c */
    s8 unk_183D; /* 0x183d */
    u8 pad_183E[0x6];
    f32 unk_1844; /* 0x1844 */
    u8 pad_1848[0x1c];
    s32 unk_1864; /* 0x1864 */
    u8 pad_1868[0x791];
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x9];
    s8 unk_2003; /* 0x2003 */
    u8 pad_2004[0xc];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x2];
};
typedef char dbz_size_check_Obj_001B9800_a0[1 - 2 * (sizeof(Obj_001B9800_a0) != 0x2014)];



void reset_character_animation_action_state(void *);
void set_character_animation_transform(u8 *);
void update_character_meta_control_target(void *);
void FUN_001abd30(void *);

static inline void update_character_route_mask(u8 *actor, s32 route_override)
{
  if (route_override == -1) {
    route_override = M2C_FIELD(actor, s16 *, 0xCAC);
  }
  switch (route_override)
  {
    case 0:
      M2C_FIELD(actor, u16 *, 0xCB2) = 1U;
      break;

    case 1:
      M2C_FIELD(actor, u16 *, 0xCB2) = 2U;
      break;

    case 4:
      M2C_FIELD(actor, u16 *, 0xCB2) = 4U;
      break;

    case 5:
      M2C_FIELD(actor, u16 *, 0xCB2) = 8U;
      break;

    case 6:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x10U;
      break;

    case 7:
    case 8:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x20U;
      break;

    case 9:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x40U;
      break;

    case 11:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x80U;
      break;

    default:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0U;
      break;

  }

}

void FUN_001b9800(Obj_001B9800_a0 *arg0)
{

  f32 temp_f0;
  f32 temp_f1;

  arg0->unk_CAE = arg0->unk_CAC;
  arg0->unk_CAC = 0x14;
  if (arg0->unk_CAE == arg0->unk_CAC)
  {
    arg0->unk_CB0 += 1;
  }
  else
  {
    arg0->unk_CB0 = 0;
  }
  update_character_route_mask((u8 *)arg0, -1);
  if (arg0->unk_2010 != 0)
  {
    arg0->unk_CB2 |= 0x8000;
  }
  if (arg0->unk_2011 != 0)
  {
    arg0->unk_CB2 |= 0x4000;
  }
  arg0->unk_B70 = arg0->unk_183C + 0x9A;
  reset_character_animation_action_state(arg0);
  if (arg0->unk_183C == 5)
  {
    arg0->unk_17A4 = (arg0->unk_17A4 + arg0->unk_17AC) & 0xFFFF;
  }
  temp_f1 = arg0->unk_D4;
  if (!(temp_f1 <= 0.5f))
  {
    arg0->unk_183D = 1;
  }
  else
  {
    if (temp_f1 < 0.5f)
    {
      arg0->unk_183D = 2;
    }
    else
    {
      arg0->unk_183D = 0;
    }
  }
  if ((arg0->unk_1FF9 == 0) && (arg0->unk_CAE == 0x14))
  {
    arg0->unk_1FF9 = 1;
  }
  arg0->unk_1864 = 3;
  set_character_animation_transform((u8 *)arg0);
  arg0->unk_1830 = 0;
  arg0->unk_182C = arg0->unk_1828 / 3.0f;
  temp_f0 = arg0->unk_654 - arg0->unk_1844;
  arg0->unk_1820 = temp_f0;
  arg0->unk_1824 = temp_f0;
  {
    u8 *vu_ptr1 = (u8 *)arg0 + 0xF0;
    u8 *vu_ptr0 = (u8 *)arg0 + 0x650;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}

  }
  arg0->unk_CA4 = 1.0f;
  arg0->unk_CA8 = 0.0f;
  arg0->unk_CB8 = 0.0f;
  arg0->unk_2003 = 0;
  *(s8 *)((u8 *)arg0 + 0x1FFD) = 0;
  *(s16 *)((u8 *)arg0 + 0x181C) = 0;
  *(s8 *)((u8 *)arg0 + 0xCBD) = 0;
  *(s8 *)(*(u8 **)((u8 *)arg0 + 0x1354) + 0x2017) = 1;
  update_character_meta_control_target(arg0);
  FUN_001abd30((u8 *)arg0 + 0x1360);
}
