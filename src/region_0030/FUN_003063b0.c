#include "m2c_prelude.h"

M2C_UNK FUN_001f0820();
M2C_UNK FUN_001f0830();
f32 FUN_002b06a0();
extern void FUN_00305130(const f32 *center, f32 *tint, u8 *resource, s32 index, s32 translation);
M2C_UNK begin_fade_increment();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK cleanup_audio_routes();
M2C_UNK retire_tcb_record();
M2C_UNK retire_tcb_records_for_callback_slot();
typedef struct { s32 f0; s32 f4; f32 t; u8 pad[0x150]; s32 f15C; } Obj;
extern Obj *D_0047097C;
extern u8 D_00492FCE[];
extern s8 D_004B4B63[];

void FUN_003063b0(void)
{
  f32 p[4];
  f32 c[4];
  Obj *o;
  f32 t;
  o = D_0047097C;
  o->t += FUN_002b06a0();
  p[0] = 320.0f;
  p[1] = 400.0f;
  p[3] = 1.0f;
  c[0] = 1.0f;
  c[1] = 1.0f;
  c[2] = 1.0f;
  c[3] = 1.0f;
  p[2] = 0.0f;
  t = D_0047097C->t;
  if (90.0f < t && t < 220.0f)
  {
    FUN_00305130(p, c, (u8 *)(u32)D_0047097C->f15C, 3, 0x800000);
  }
  o = D_0047097C;
  if ((*(u16 *)(D_00492FCE + *D_004B4B63 * 0xB8) & 8) || !(o->t < 960.0f))
  {
    cleanup_audio_routes(1, *D_004B4B63);
    call_sif_rpc_operation_0x14(0);
    retire_tcb_records_for_callback_slot(o->f4);
    begin_fade_increment(0xA, 0);
    FUN_001f0830(0xC, 0);
    FUN_001f0820();
    retire_tcb_record(o->f0);
    o->f0 = 0;
  }
}
