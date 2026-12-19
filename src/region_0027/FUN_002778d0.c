#include "m2c_prelude.h"

M2C_UNK FUN_0026d530();
M2C_UNK FUN_0026d570();
M2C_UNK FUN_00277310();
void build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047080C;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern void FUN_00279d30();

void FUN_002778d0(u8 *arg0)
{
  u8 *graph;
  u8 *p;
  void *callback;
  s32 temp_a0;
  *((s32 *) (D_0047080C + 0xA0)) += 1;
  *((s32 *) (D_0047080C + 0x100)) += 1;
  *((s32 *) (D_0047080C + 0x130)) += 1;
  *((s32 *) (D_0047080C + 0x190)) += 1;
  *((s32 *) (D_0047080C + 0xD0)) += 1;
  FUN_00277310();
  *((s32 *) (D_0047080C + 0x160)) += 1;
  temp_a0 = *((s32 *) (D_0047080C + 0x2C));
  D_00470704 = temp_a0;
  D_0047070C = 0x11401400;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x11401400);
  D_00470238 = 0;
  queue_zbuf_register_update(0, 1);
  graph = *((u8 **) (D_0047080C + 0x28));
  push_render_state_record(0);
  load_default_render_state_record(0);
  build_and_dispatch_render_records_from_source_graph(*((s32 *) ((*((s32 *) (graph + 0x14))) + ((*((s32 *) (D_0047080C + 0x158))) * 4))), 1, ((f32) (*((s32 *) (D_0047080C + 0x160)))) * D_004703BC);
  pop_render_state_record();
  queue_zbuf_register_update(0, 0);
  if (((*D_00492FCE) | (*D_00493086)) != 0)
  {
    p = D_0047080C;
    *((s32 *) (p + 0x98)) = 1;
    *((s32 *) (p + 0xA0)) = 0;
    p = D_0047080C;
    *((s32 *) (p + 0xF8)) = 6;
    *((s32 *) (p + 0x100)) = 0;
    p = D_0047080C;
    *((s32 *) (p + 0x128)) = 7;
    *((s32 *) (p + 0x130)) = 0;
    p = D_0047080C;
    *((s32 *) (p + 0xC8)) = 9;
    *((s32 *) (p + 0xD0)) = 0;
    *((s32 *) (D_0047080C + 0xD8)) = -1;
    FUN_0026d530(2, -1);
    set_audio_route_state(1, 1);
    FUN_0026d570(0);
    if (FUN_00279d30 == 0)
    {
      callback = 0;
    }
    else
    {
      callback = (void *) FUN_00279d30;
    }
    *((void **) (arg0 + 0x1C)) = callback;
  }
}

