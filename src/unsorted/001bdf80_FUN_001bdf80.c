#include "m2c_prelude.h"
typedef struct Obj_001BDF80_a0 Obj_001BDF80_a0;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001BDF80:arg0 */
struct Obj_001BDF80_a0 {
    u8 pad_0[0x44];
    f32 unk_44; /* 0x44 */
    u8 pad_48[0xb6c];
    s8 * unk_BB4; /* 0xbb4 */
    u8 pad_BB8[0xa8];
    f32 unk_C60; /* 0xc60 */
    s32 unk_C64; /* 0xc64 */
    u8 pad_C68[0x34];
    f32 unk_C9C; /* 0xc9c */
    u8 pad_CA0[0x12];
    u16 unk_CB2; /* 0xcb2 */
    s16 unk_CB4; /* 0xcb4 */
    s16 unk_CB6; /* 0xcb6 */
    f32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0x6e8];
    s16 unk_13A4; /* 0x13a4 */
    u8 pad_13A6[0x12];
    s32 unk_13B8; /* 0x13b8 */
    u8 pad_13BC[0x488];
    f32 unk_1844; /* 0x1844 */
    u8 pad_1848[0x1c];
    s32 unk_1864; /* 0x1864 */
    u8 pad_1868[0x791];
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x1];
    s8 unk_1FFB; /* 0x1ffb */
    u8 pad_1FFC[0x1];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x6];
    s8 unk_2004; /* 0x2004 */
    u8 pad_2005[0x1];
    s8 unk_2006; /* 0x2006 */
    u8 pad_2007[0x9];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x2];
};
typedef char dbz_size_check_Obj_001BDF80_a0[1 - 2 * (sizeof(Obj_001BDF80_a0) != 0x2014)];


/* Warning: missing "jr $ra" in last block of FUN_001bdf80 (.L001BE260). */

M2C_UNK FUN_001abd30();
M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern M2C_UNK D_00468460[];
extern u8 *D_00470570;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34], gap at: 0x8. */
typedef struct { s16 value; s16 pad; } AnimHalfword;
void FUN_001bdf80(Obj_001BDF80_a0 *arg0)
{
  f32 temp_f20;
  s8 *new_var;
  s32 var_s0;
  s8 *tbl;
  var_s0 = -1;
  temp_f20 = (*((f32 *) (((s8 *) D_00470570) + 0x88F0))) * arg0->unk_C9C;
  if ((!(arg0->unk_CB2 & 0x40)) && (arg0->unk_C60 <= 10.0f))
  {
    arg0->unk_CB2 = 1;
    if (arg0->unk_2010 != 0)
    {
      arg0->unk_CB2 |= 0x8000;
    }
    if (arg0->unk_2011 != 0)
    {
      arg0->unk_CB2 |= 0x4000;
    }
  }
  else
  {
    FUN_001abd30(&arg0->pad_CBC[0x6A4]);
  }
  advance_character_frame_state_with_unit_scale(arg0, 0);
  if (arg0->unk_CB2 & 0x40)
  {
    if (arg0->unk_13A4 > (0 - 1))
    {
      var_s0 = select_character_render_action_callback(arg0);
      new_var = (s8 *) (&arg0->pad_CBC[0x6A4]);
      tbl = new_var;
      if ((((s16 (*)[2])(tbl + 0x64))[arg0->unk_13B8][0]) > 0)
      {
        if (!(arg0->unk_CB8 < (15.0f * temp_f20)))
        {
          goto block_13;
        }
      }
      else
      {
        block_13:
        arg0->unk_CB2 = 8;

        if (arg0->unk_2010 != 0)
        {
          arg0->unk_CB2 |= 0x8000;
        }
        if (arg0->unk_2011 != 0)
        {
          arg0->unk_CB2 |= 0x4000;
        }
        arg0->unk_1FFD = 1;
      }
    }
    else
    {
      var_s0 = select_character_render_callback_from_animation_state(arg0);
      if ((var_s0 != 2) || (!(arg0->unk_CB8 < (15.0f * temp_f20))))
      {
        arg0->unk_CB2 = 8;
        if (arg0->unk_2010 != 0)
        {
          arg0->unk_CB2 |= 0x8000;
        }
        if (arg0->unk_2011 != 0)
        {
          arg0->unk_CB2 |= 0x4000;
          goto block_26;
        }
        block_26:
        arg0->unk_1FFD = 1;

      }
    }
  }
  if (arg0->unk_C64 == 0)
  {
    if (var_s0 == 9)
    {
      goto block_30;
    }
  }
  else
  {
    block_30:
    if (var_s0 < 0)
    {
      if (arg0->unk_13A4 > (0 - 1))
      {
        var_s0 = select_character_render_action_callback(arg0);
      }
      else
      {
        var_s0 = select_character_render_callback_from_animation_state(arg0);
      }
      if (var_s0 == 9)
      {
        var_s0 = 2;
      }
    }

    arg0->unk_1864 = 1;
    if ((arg0->unk_1FF9 != 0) && (((arg0->unk_44 - (*((f32 *) (((s8 *) arg0->unk_BB4) + 0xC)))) - arg0->unk_1844) <= 0.0f))
    {
      arg0->unk_1FF9 = 0;
      arg0->unk_1864 |= 8;
    }
    set_character_animation_transform(arg0);
    if (var_s0 == 0)
    {
      arg0->unk_CB4 = 1;
    }
    else
    {
      arg0->unk_CB4 = 0;
    }
    arg0->unk_2004 = 1;
    arg0->unk_1FFB = 1;
    if (var_s0 != 0xF)
    {
      arg0->unk_CB6 = 0;
    }
    arg0->unk_2006 = 0;
    ((M2C_UNK (*)()) ((s32 *) D_00468460)[var_s0])(arg0);
    record_character_animation_status_event(1, arg0);
  }
}




