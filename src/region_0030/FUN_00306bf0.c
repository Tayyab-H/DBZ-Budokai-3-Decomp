#include "m2c_prelude.h"

f32 FUN_002b06a0(void);
void FUN_00305590(void);
s32 audio_routes_all_report_state_0_or_5(s32);
void call_sif_rpc_operation_0x14(s32);
void cleanup_audio_routes(s32);
void register_tcb(void *, s32, s32, s32, s32, void *);
void request_audio_resource_on_route(s32, s32, s32);
typedef struct { void *p0; s32 pad; f32 f8; } G;
extern G *D_0047097C;
typedef struct { u16 flags; u8 pad[0xB6]; } E;
extern E D_00492FCE[];
extern s8 D_004B4B63[];
extern u8 D_0046F9D8[];
extern void FUN_003062b0();
extern void FUN_003068e0();
extern void FUN_00306ad0();

void FUN_00306bf0(u8 *arg0)
{
  G *g;
  void *v;
  g = D_0047097C;
  g->f8 = g->f8 + FUN_002b06a0();
  FUN_00305590();
  if (!(g->f8 < 1400.0f))
  {
    request_audio_resource_on_route(1, 0x21051, 0);
    v = &FUN_00306ad0;
    if (v == 0) v = 0;
    *(void **)(arg0 + 0x1C) = v;
  }
  g = D_0047097C;
  if ((D_00492FCE[*D_004B4B63].flags & 8) || (!(g->f8 < 1650.0f) && audio_routes_all_report_state_0_or_5(1) != 0))
  {
    D_00492FCE[*D_004B4B63].flags = 0;
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(1);
    {u8 *p; v = &FUN_003068e0; p = g->p0;
    if (v == 0) v = 0;
    *(void **)(p + 0x1C) = v;}
    register_tcb(&FUN_003062b0, 0, 0x5000, 0x4000, 2, D_0046F9D8);
  }
}
