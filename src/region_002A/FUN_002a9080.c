#include "m2c_prelude.h"
void FUN_0029e450(u8 *);
void FUN_002a11f0(void);
void FUN_002b06b0(s32);
void collect_render_node_graph(void *, s32);
void *memset_001258f8(void *, s32, u32);
void release_file_work_reference(void *);
void release_pool_block(u8 *);
extern u8 *D_004708D0;
extern u8 D_005AB3C0[];
extern u8 D_005AB610[];
extern s32 D_005AB7F0[];
void FUN_002a9080(s32 arg0)
{
  s32 i;
  u8 *p;
  u8 *base;
  u8 *second;
  u8 *state;
  u8 *slot;
  i = 0;
  base = D_005AB3C0 + (u32)arg0 * 0x68u;
  p = base;
  do
  {
    if (*((s32 *) (p + 4)))
    {
      release_file_work_reference((void *)(u32)*((s32 *) p));
      *((s32 *) p) = 0;
    }
    memset_001258f8(p, 0, 0x34);
    i++;
    p += 0x34;
  }
  while (i < 2);
  memset_001258f8(base, 0, 0x68);
  i = 0;
  second = D_005AB610 + ((u32)arg0 * 0xF0u);
  do
  {
    if (*((s32 *) second))
    {
      release_file_work_reference((void *)(u32)*((s32 *) second));
      *((s32 *) second) = 0;
    }
    if (*((s32 *) (second + 8)))
    {
      release_file_work_reference((void *)(u32)*((s32 *) (second + 8)));
      *((s32 *) (second + 8)) = 0;
    }
    if (*((s32 *) (second + 0xC)))
    {
      release_file_work_reference((void *)(u32)*((s32 *) (second + 0xC)));
      *((s32 *) (second + 0xC)) = 0;
    }
    memset_001258f8(second, 0, 0x18);
    i++;
    second += 0x18;
  }
  while (i < 10);
  FUN_002a11f0();
  state = D_004708D0;
  if (state)
  {
    if (*((s32 *) (state + 0x1C)))
    {
      release_file_work_reference((void *)(u32)*((s32 *) (state + 0x18)));
      *((s32 *) (state + 0x18)) = 0;
      *((s32 *) (state + 0x1C)) = 0;
    }
    if (*((s32 *) (state + 0x3C)))
    {
      release_file_work_reference((void *)(u32)*((s32 *) (state + 0x38)));
      *((s32 *) (state + 0x38)) = 0;
      *((s32 *) (state + 0x3C)) = 0;
    }
    if (*D_005AB7F0)
    {
      FUN_0029e450((u8 *)(u32)*D_005AB7F0);
      *D_005AB7F0 = 0;
    }
    i = 0;
    slot = state;
    do
    {
      if (*((s32 *) (slot + 0x80)))
      {
        collect_render_node_graph((void *)(u32)*((s32 *) (slot + 0x80)), 1);
        *((s32 *) (slot + 0x80)) = 0;
      }
      if (*((s32 *) (slot + 0x88)))
      {
        collect_render_node_graph((void *)(u32)*((s32 *) (slot + 0x88)), 1);
        *((s32 *) (slot + 0x88)) = 0;
      }
      i++;
      slot += 4;
    }
    while (i < 2);
    if (*((s32 *) (state + 0x74)))
    {
      release_pool_block((u8 *)(u32)*((s32 *) (state + 0x74)));
      *((s32 *) (state + 0x74)) = 0;
    }
    if (*((s32 *) (state + 0x78)))
    {
      release_pool_block((u8 *)(u32)*((s32 *) (state + 0x78)));
      *((s32 *) (state + 0x78)) = 0;
    }
  }
  FUN_002b06b0(arg0);
}


