#include "m2c_prelude.h"
void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
void FUN_002b5fd0(u64, u8);
void FUN_002f5690(void *, s32);
void begin_fade_increment_with_callbacks(s32, void (*)(), s32);
extern u8 *D_00470910;
extern u16 D_00492FCE[];
extern s8 D_004B4B41[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
extern void FUN_002b9c10();
extern void FUN_002bb5f0();
typedef struct {
 u8 pad;
 u8 a,b,c,d,e,f,g,h,i;
 u16 j,k,l,m,n,o,p;
 u8 trailing[16];
} Packet;
void FUN_002bb650(u8 *arg0)
{
  Packet packet;
  void (*callback)();
  u64 flags;
  u16 temp;
  if ((*D_004B4B41) == 6)
  {
    if ((*((s32 *) (D_00470910 + 0x280))) == 0)
    {
      return;
    }
  }
  temp = *((u16 *) (((u8 *) D_00492FCE) + ((*D_004B4B63) * 0xB8)));
  if (temp & 1)
  {
    flags = 0x200;
    if (*((s32 *) (D_00470910 + 0x280)))
    {
      flags |= ((u64) 0x200000) << 32;
    }
    else
    {
      flags |= ((u64) 0x100000) << 32;
    }
    FUN_002b5fd0(flags, (1 << (*D_004B4B63)) & 0xFF);
    return;
  }
  if (temp & 0x5000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    begin_fade_increment_with_callbacks(10, FUN_002b9c10, 0);
    *((void **) (arg0 + 0x1C)) = 0;
    return;
  }
  if (!(temp & 8))
  {
    if ((*((s32 *) (D_00470910 + 0x400))) <= 0)
    {
      return;
    }
  }
  *((s32 *) (D_00470910 + 0x400)) = 0;
  FUN_00143f20(0, 0, *D_004E0614);
  if (!((*D_004E0614) <= 0.0f))
  {
    FUN_00143d60(0, 0, 0, 0);
  }
  packet.a = *((s32 *) (D_00470910 + 0x288));
  packet.b = *((s32 *) (D_00470910 + 0x298));
  packet.c = *((s32 *) (D_00470910 + 0x29C));
  packet.d = *((s32 *) (D_00470910 + 0x2A0));
  packet.e = *((s32 *) (D_00470910 + 0x2A4));
  packet.f = *((s32 *) (D_00470910 + 0x2A8));
  packet.g = *((s32 *) (D_00470910 + 0x2AC));
  packet.h = *((s32 *) (D_00470910 + 0x2B0));
  packet.i = *((s32 *) (D_00470910 + 0x2B4));
  packet.j = *((s32 *) (D_00470910 + 0x2DC));
  packet.k = *((s32 *) (D_00470910 + 0x2E0));
  packet.l = *((s32 *) (D_00470910 + 0x2E4));
  packet.m = *((s32 *) (D_00470910 + 0x2E8));
  packet.n = *((s32 *) (D_00470910 + 0x2EC));
  packet.o = *((s32 *) (D_00470910 + 0x2F0));
  packet.p = *((s32 *) (D_00470910 + 0x2F4));
  FUN_002f5690(&packet, 0xC000);
  callback = FUN_002bb5f0;
  if (callback == 0) { callback = 0; }
  else { callback = FUN_002bb5f0; }
  *((void (**)()) (arg0 + 0x1C)) = callback;
}

