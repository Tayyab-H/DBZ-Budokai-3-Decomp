#include "m2c_prelude.h"
extern u8 *D_004708BC;
typedef struct { s128 x; } Vec;
extern Vec D_00454250[];
extern u8 D_0046E9F8[], D_0046EA08[];
extern f32 D_004E0610[];
void FUN_0028eb30();
void FUN_0028eae0();
void FUN_0029c9b0();
void release_file_request(s32, s32);
void dispatch_registered_resource_format(s32);
void FUN_0028ee90(void *, void *, void *, void *, void *, s32, s32, s32);
s32 register_tcb(void (*)(), s32, s32, s32, s32, void *);
void set_audio_route_gain(s32, f32);
void request_audio_resource_on_route(s32,s32,s32);
void begin_fade_decrement_with_callbacks(s32,s32,s32);
void FUN_0029ca40(u8 *arg0)
{
  Vec sp40;
  Vec *p;
  s32 i;
  s32 off;
  for (i = 0, off = 0; i < 2; i++, off += 4) {
    *(s32 *)(D_004708BC + off + 8) = *(s32 *)(*(u8 **)(D_004708BC + off) + 0x40);
    *(s32 *)(*(u8 **)(D_004708BC + off) + 0x40) = 0;
    release_file_request(*(s32 *)(D_004708BC + off), 0);
    *(s32 *)(D_004708BC + off) = 0;
    dispatch_registered_resource_format(*(s32 *)(*(u8 **)(D_004708BC + off + 8) + 0x50));
  }
  p = D_00454250;
  *(s32 *)(D_004708BC + 0x64) = *(s32 *)(*(u8 **)(D_004708BC + 8) + 0x50);
  *(s32 *)(D_004708BC + 0x68) = *(s32 *)(*(u8 **)(D_004708BC + 0xC) + 0x50);
  *(s32 *)(D_004708BC + 0xAC) = 4;
  *(s32 *)(D_004708BC + 0xB0) = 0;
  *(s32 *)(D_004708BC + 0xC0) = 0x3F000000;
  *(s32 *)(D_004708BC + 0xC4) = 0x3F000000;
  *(s32 *)(D_004708BC + 0xC8) = 0x3F000000;
  *(s32 *)(D_004708BC + 0xCC) = 0x3F800000;
  sp40 = *p;
  FUN_0028ee90(D_004708BC + 0x10, D_004708BC + 0x64, D_004708BC + 0x68, D_004708BC + 0x6C, &sp40, 0x8000, 0x10000, 0x200000);
  *(s32 *)(D_004708BC + 0x14) = register_tcb(FUN_0028eb30, 0, 0x8001, 2, 0x10000, D_0046E9F8);
  *(s32 *)(D_004708BC + 0x38) = register_tcb(FUN_0028eae0, 0, 0x800A, 2, 0x10000, D_0046EA08);
  set_audio_route_gain(0, *D_004E0610);
  request_audio_resource_on_route(0, 0x2106F, 0);
  begin_fade_decrement_with_callbacks(-1, 0, 0);
  *(void **)(arg0 + 0x1C) = (FUN_0029c9b0 == 0) ? 0 : FUN_0029c9b0;
}
