#include "m2c_prelude.h"

typedef struct { u16 flags; u8 pad[0xB6]; } S;
typedef struct { u8 pad[0x1C]; void *cb; } T;
typedef struct { T *p0; s32 pad; f32 f8; } G;
f32 FUN_002b06a0(void);
void FUN_00305590(void);
s32 audio_routes_all_report_state_0_or_5(s32);
void call_sif_rpc_operation_0x14(s32);
void cleanup_audio_routes(s32);
void register_tcb(void *, s32, s32, s32, s32, void *);
extern G *D_0047097C;
extern S D_00492FCE[];
extern s8 D_004B4B63[];
extern u8 D_0046F9D8[];
extern void FUN_003062b0();
extern void FUN_003068e0();

void FUN_00306ad0(void)
{
  G *g = D_0047097C;
  T *t;
  void *fp;
  g->f8 += FUN_002b06a0();
  FUN_00305590();
  g = D_0047097C;
  if (!(D_00492FCE[*D_004B4B63].flags & 8)) {
    if (g->f8 < 1650.0f) return;
    if (!audio_routes_all_report_state_0_or_5(1)) return;
  }
  D_00492FCE[*D_004B4B63].flags = 0;
  call_sif_rpc_operation_0x14(0);
  cleanup_audio_routes(1);
  t = g->p0;
  fp = FUN_003068e0;
  if (!fp) fp = 0;
  t->cb = fp;
  register_tcb(FUN_003062b0, 0, 0x5000, 0x4000, 2, D_0046F9D8);
}
