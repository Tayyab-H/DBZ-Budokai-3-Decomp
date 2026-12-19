#include "m2c_prelude.h"

f32 FUN_002b06a0(void);
s32 audio_routes_all_report_state_0_or_5(s32);
void call_sif_rpc_operation_0x14(s32);
void cleanup_audio_routes(s32);
void register_tcb(void *, s32, s32, s32, s32, void *);
void request_audio_resource_on_route(s32, s32, s32);
extern u8 *D_0047097C;
typedef struct { u16 field0; char pad[0xB6]; } D_00492FCE_struct;
extern D_00492FCE_struct D_00492FCE[];
extern s8 D_004B4B63_[];
#define D_004B4B63 (*D_004B4B63_)
extern u8 D_0046F9D8[];
extern void FUN_003062b0();
extern void FUN_003068e0();
extern void FUN_00306bf0();

void FUN_00306d60(u8 *arg0)
{
  u8 *s1;
  u32 flags;
  void *fn;
  f32 f;
  u8 *s0;
  flags = D_00492FCE[D_004B4B63].field0;
  s1 = D_0047097C;
  f = *(f32 *)(s1 + 8) + FUN_002b06a0();
  *(f32 *)(s1 + 8) = f;
  if (!(f < 1100.0f))
  {
    request_audio_resource_on_route(1, 0x2104F, 0);
    fn = FUN_00306bf0;
    if (fn == 0) fn = 0;
    *(void **)(arg0 + 0x1C) = fn;
  }
  if (flags & 8)
  {
    D_00492FCE[D_004B4B63].field0 = 0;
    *(f32 *)(s1 + 8) = 1100.0f;
    request_audio_resource_on_route(1, 0x2104F, 0);
    call_sif_rpc_operation_0x14(0);
    fn = FUN_00306bf0;
    if (fn == 0) fn = 0;
    *(void **)(arg0 + 0x1C) = fn;
  }
  s0 = D_0047097C;
  if ((D_00492FCE[D_004B4B63].field0 & 8) || (!(*(f32 *)(s0 + 8) < 1650.0f) && audio_routes_all_report_state_0_or_5(1) != 0))
  {
    D_00492FCE[D_004B4B63].field0 = 0;
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(1);
    {
    u8 *p = *(u8 **)s0;
    fn = FUN_003068e0;
    if (fn == 0) fn = 0;
    *(void **)(p + 0x1C) = fn;
    }
    register_tcb(FUN_003062b0, 0, 0x5000, 0x4000, 2, D_0046F9D8);
  }
}
