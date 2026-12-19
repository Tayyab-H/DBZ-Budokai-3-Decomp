#include "m2c_prelude.h"
s32 FUN_0017f358();
s32 FUN_00180290();
s32 allocate_pool_block();
M2C_UNK memset_001258f8();
M2C_UNK release_pool_block();
extern M2C_UNK D_0045F570[];
extern s8 D_00470208;
extern s8 D_00470318[4];
extern volatile s32 D_0047031C;
extern u8 D_0047E0A0[];

s32 create_sofdec_playback_slot(u8 *arg0)
{
  struct 
  {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    volatile s32 buffer;
    volatile s32 size;
    volatile s32 initial_buffer;
    u8 reserved[12];
  } params;
  u8 *entry;
  s32 slot;
  if (D_0047031C <= 0)
  {
    return -1;
  }
  slot = D_00470318[--D_0047031C];
  entry = D_0047E0A0 + (slot * 0x108);
  memset_001258f8(&params, 0, sizeof(params));
  params.initial_buffer = *((s32 *) (arg0 + 0));
  params.a = *((s32 *) (arg0 + 4));
  params.b = *((s32 *) (arg0 + 8));
  params.c = *((s32 *) (arg0 + 0xC));
  params.d = *((s32 *) (arg0 + 0x10));
  params.e = *((s32 *) (arg0 + 0x14));
  params.f = D_00470208;
  params.size = FUN_0017f358(&params);
  params.buffer = allocate_pool_block(params.size, 0, D_0045F570, 0xBB);
  *((s32 *) (entry + 0)) = FUN_00180290(&params);
  if ((*((s32 *) (entry + 0))) == 0)
  {
    release_pool_block(params.buffer);
    D_00470318[D_0047031C] = slot;
    D_0047031C += 1;
    return -2;
  }
  *((s32 *) (entry + 4)) = params.buffer;
  *((s32 *) (entry + 8)) = *((s32 *) (arg0 + 0x18));
  if ((*((s32 *) (entry + 8))) == (-1))
  {
    *((s32 *) (entry + 8)) = allocate_pool_block(((*((s32 *) (arg0 + 0xC))) * (*((s32 *) (arg0 + 0x10)))) * 4, 0, D_0045F570, 0xC8);
    *((s8 *) (entry + 0x15)) = 1;
  }
  else
  {
    *((s8 *) (entry + 0x15)) = 0;
  }
  *((s32 *) (entry + 0xC)) = *((s32 *) (arg0 + 0x1C));
  *((s8 *) (entry + 0x14)) = 0;
  *((s32 *) (entry + 0x10)) = *((u16 *) (arg0 + 0x20));
  *((s64 *) (entry + 0x30)) = 0;
  *((s8 *) (entry + 0x84)) = 0;
  *((s32 *) (entry + 0x18)) = -1;
  return slot;
}

