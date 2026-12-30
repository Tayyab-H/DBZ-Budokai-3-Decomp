#include "m2c_prelude.h"

extern s64 D_003F01C0[];
extern s64 D_003F01C8[];
typedef struct { s128 value; } Block16;
extern Block16 D_003F01E0;
extern M2C_UNK D_00459200[];
extern s32 D_0046FD18;
extern s32 D_0046FD1C;
extern s32 D_0046FD20;
extern f32 D_0046FD24;
extern f32 D_0046FD28;
extern f32 D_0046FD2C;
extern f32 D_0046FD30;
extern u8 *D_00470228;
extern s32 D_00470230;
typedef struct { s32 depth; u8 *record; } DepthEntry;
extern DepthEntry *D_00470234;
extern s32 D_00470238;
extern s32 D_00470250;
extern u32 D_00470254;
extern f32 D_00470258;
extern s32 D_0047025C;
extern s32 D_00470260;
extern s32 D_00470264;
extern s32 D_00470268;
extern s32 D_00470390;
extern s32 D_00470398;
struct DepthRenderRecord;
extern void (*D_0047CAB8[])(struct DepthRenderRecord *);

void append_depth_render_record(s32 arg0, f32 depth)
{
  f32 depth_value;
  u8 *record;
  DepthEntry *entry;
  record=D_00470228;
  entry=&D_00470234[D_00470230];
  D_00470230 += 1;
  entry->depth=(s32)depth;
  entry->record=record;
  *((s32 *) (((s8 *) record) + 0)) = -1;
  *((s32 *) (((s8 *) record) + 4)) = (s32) D_00470390;
  *((s32 *) (((s8 *) record) + 8)) = (s32) D_00470398;
  *((s32 *) (((s8 *) record) + 0xC)) = arg0;
  if (D_00470254 != 0) {
    *((s32 *)(record+0x14)) = D_0046FD20 | 0x80;
    *((s32 *)(record+0x18)) = (~D_0046FD20) & D_00470250;
  } else {
    *((s32 *)(record+0x14)) = D_0046FD20 & ~0x80U;
    *((s32 *)(record+0x18)) = (~*((s32 *)(record+0x14)) & D_00470250) & ~0x80U;
  }
  {u32 stage=(u32)D_00470238*2;
   *((s32 *)(record+0x1C)) = D_00470268 | stage;}
  depth_value=(f32)D_00470254;
  *((f32 *)(record+0x20)) = depth_value;
  *((f32 *) (((s8 *) record) + 0x24)) = (f32) D_0046FD24;
  *((f32 *) (((s8 *) record) + 0x28)) = (f32) D_0046FD28;
  *((f32 *) (((s8 *) record) + 0x2C)) = (f32) D_0046FD2C;
  *((f32 *) (((s8 *) record) + 0x30)) = (f32) D_00470258;
  *((f32 *) (((s8 *) record) + 0x34)) = (f32) D_0046FD30;
  *((s32 *) (((s8 *) record) + 0x38)) = (s32) D_0047025C;
  *((s32 *) (((s8 *) record) + 0x3C)) = (s32) D_00470260;
  *((s32 *) (((s8 *) record) + 0x40)) = (s32) D_00470264;
  *((s32 *) (((s8 *) record) + 0x4C)) = (s32) D_0046FD18;
  *((s32 *) (((s8 *) record) + 0x50)) = (s32) D_0046FD1C;
  *((s64 *) (((s8 *) record) + 0x58)) = (s64) (*D_003F01C0);
  *((s64 *) (((s8 *) record) + 0x60)) = (s64) (*D_003F01C8);
  *((Block16 *) (record + 0x70)) = D_003F01E0;
  {
    u8 *destination;
    const u8 *source;
    u32 groups;
    source = D_00459200;
    destination = record + 0x80;
    groups = 7;
    /* VU0 macro code */
    asm {
      lqc2 vf1, 0(source)
      lqc2 vf2, 0x10(source)
    loop:
      addiu groups, groups, -1
      lqc2 vf3, 0x20(source)
      lqc2 vf4, 0x30(source)
      sqc2 vf1, 0(destination)
      sqc2 vf2, 0x10(destination)
      sqc2 vf3, 0x20(destination)
      sqc2 vf4, 0x30(destination)
      lqc2 vf1, 0x40(source)
      lqc2 vf2, 0x50(source)
      addiu source, source, 0x40
      addiu destination, destination, 0x40
      bnez groups, loop
      nop
      sqc2 vf1, 0(destination)
      sqc2 vf2, 0x10(destination)
    }
  }
  {void (*callback)(struct DepthRenderRecord *)=*D_0047CAB8;
   if(callback) callback((struct DepthRenderRecord *)record);}
  D_00470228 = record + 0x270;
}







