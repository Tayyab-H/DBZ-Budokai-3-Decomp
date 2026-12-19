#include "m2c_prelude.h"

M2C_UNK FUN_00226030();
M2C_UNK FUN_00243de0();
M2C_UNK record_character_animation_status_event();
u8 * register_tcb(void *, s32, s32, s32, s32, void *);
extern s32 D_00470570;
extern u8 D_004695A0[];
extern void update_character_hyper_control_task();

typedef struct { s32 a; s32 b; s32 pad[2]; } Ev2;
typedef struct { s32 pad[4]; s32 a; s32 b; s32 pad2[6]; } Ev6;

void start_character_hyper_control(u8 *arg0, s32 arg1)
{
  Ev6 ev2;
  Ev2 ev;
  s8 *new_var2;
  s8 *new_var;
  f32 var_f0;
  s32 var_v1;
  s32 new_var4;
  u8 *temp_t0;
  u8 *temp_v1;
  if ((*((s8 *) (((s8 *) arg0) + 0x2010))) == 0)
  {
    new_var = (s8 *) arg0;
    *((s8 *) (new_var + 0x2010)) = 1;
    ev.a = *((s32 *) (new_var + 0x1350));
    ev.b = (s32) (*((s8 *) (new_var + 0x2010)));
    FUN_00226030(0x35, &ev);
    var_f0 = ((*((f32 *) (new_var + 0x1A40))) > 0.0f) ? *((f32 *) (new_var + 0x17D4)) : *((f32 *) (new_var + 0x17D0));
    *((f32 *) (new_var + 0x17E0)) = var_f0;
    if ((*((u8 **) (new_var + 0x1AB4))) == ((void *) 0))
    {
      *((u8 **) (new_var + 0x1AB4)) = register_tcb(&update_character_hyper_control_task, 0, 0x5390, 0x20, 0x40002000, D_004695A0);
      temp_t0 = *((u8 **) (new_var + 0x1AB4));
      *((u8 **) (((s8 *) temp_t0) + 0x30)) = arg0;
      *((s32 *) (((s8 *) temp_t0) + 0x34)) = (s32) (arg1 != 0);
      *((s32 *) (((s8 *) temp_t0) + 0x38)) = 0;
      *((s32 *) (((s8 *) temp_t0) + 0x44)) = 0x3F23D70A;
      *((u8 *) (((s8 *) temp_t0) + 0x3C)) = 0xC8;
      *((u8 *) (((s8 *) temp_t0) + 0x3D)) = 0x32;
      *((u8 *) (((s8 *) temp_t0) + 0x3E)) = 0x14;
      *((u8 *) (((s8 *) temp_t0) + 0x40)) = 0xC8;
      *((u8 *) (((s8 *) temp_t0) + 0x41)) = 0x64;
      *((u8 *) (((s8 *) temp_t0) + 0x42)) = 0x64;
    }
    if (arg1 == 0)
    {
      ev2.a = *((s32 *) (new_var + 0x1350));
      ev2.b = 1;
      FUN_00243de0(2, &ev2);
    }
    new_var4 = D_00470570;
    if ((*((s8 *) (new_var + 0x2015))) != 0)
    {
      var_v1 = *((s32 *) (((s8 *) (*((u8 **) (new_var + 0x1358)))) + 0x1350));
    }
    else
    {
      var_v1 = *((s32 *) (new_var + 0x1350));
    }
    temp_v1 = (unsigned char *) (new_var4 + (var_v1 * 0x48));
    new_var2 = (s8 *) temp_v1;
    *((s16 *) (new_var2 + 0x89A6)) = (s16) ((*((s16 *) (new_var2 + 0x89A6))) + 1);
    record_character_animation_status_event(6, arg0, new_var4);
  }
}



