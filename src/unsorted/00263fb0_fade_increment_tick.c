#include "m2c_prelude.h"

M2C_UNK FUN_00262290();
M2C_UNK cleanup_audio_routes();
void send_scaled_value_sif_rpc_operation_0x1d(s32, f32);
extern void (*D_00452AF0[])(f32);
extern s32 D_00470774;
extern s32 D_004707A4;
extern f32 D_004707A8;
extern f32 D_004707AC;
extern s32 D_004707B0;
extern void (*D_004707B4)(void);
extern M2C_UNK (*D_004707B8)(f32);
extern void FUN_00263dc0();

typedef struct
{
  u8 pad[0x1C];
  void (*fn)();
} FadeTask;

void fade_increment_tick(FadeTask *arg0)
{
  s32 mode;
  s32 count;
  M2C_UNK (*progress)(f32);
  void (*cb)(void);
  f32 temp_f1;
  f32 temp_f2;
  temp_f2 = D_004707A8;
  temp_f1 = temp_f2 + D_004707AC;
  D_004707A8 = temp_f1;
  if (!(temp_f1 < 1.0f))
  {
    if ((temp_f2 < 1.0f) && (D_004707A4 != 0))
    {
      cleanup_audio_routes(-1);
    }
    D_004707A8 = 1.0f;
    arg0->fn = (&FUN_00263dc0 == (void *)0) ? (void (*)())0 : &FUN_00263dc0;
    cb = D_004707B4;
    if (cb)
    {
      cb();
    }
    D_004707B4 = (void *) 0;
  }
  if ((mode = D_004707A4) == 0)
  {
    if ((progress = D_004707B8) != ((void *) 0))
    {
      progress(D_004707A8);
    }
  }
  else
  {
    D_00452AF0[mode](D_004707A8);
  }
  if (D_004707A8 == 1.0f)
  {
    if (D_00470774 != 0)
    {
      D_004707B0 += 1;
      if ((count = D_004707B0) >= 0x14)
      {
        FUN_00262290(count - 0x14);
      }
    }
    else
    {
      D_004707B0 = 0;
    }
  }
  else
  {
    D_004707B0 = 0;
  }
  if (D_004707A4 != 0)
  {
    send_scaled_value_sif_rpc_operation_0x1d(0, 1.0f - D_004707A8);
  }
}


