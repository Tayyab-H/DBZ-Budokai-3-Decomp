#include "m2c_prelude.h"

s32 build_render_node_from_source(int, float);
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

typedef struct {
  s32 pad0;
  s32 pad4;
  s32 pad8;
  s32 padC;
  s32 pad10;
  s32 pad14;
  s32 pad18;
} SrcList;

void FUN_00307af0(u8 *arg0)
{
  s32 temp_a0;
  int var_s2;
  s32 var_s1;
  u8 *var_s0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  var_s2 = 0;
  var_s1 = 0;
  var_s0 = arg0;
  do
  {
    SrcList *src = (SrcList *) *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = (u8 *) src->pad14;
    *((s32 *) (((s8 *) var_s0) + 0x70)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + var_s1 + 0x1c)), 0.0f);
    var_s2 += 1;
    var_s1 += 4;
    var_s0 += 4;
  }
  while (var_s2 < 7);
  {
    SrcList *src = (SrcList *) *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = (u8 *) src->pad14;
    *((s32 *) (((s8 *) arg0) + 0x5c)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 8)), 0.0f);
  }
  {
    SrcList *src = (SrcList *) *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = (u8 *) src->pad14;
    *((s32 *) (((s8 *) arg0) + 0x60)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 0xC)), 0.0f);
  }
  {
    SrcList *src = (SrcList *) *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = (u8 *) src->pad14;
    *((s32 *) (((s8 *) arg0) + 0x64)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 0x10)), 0.0f);
  }
  {
    SrcList *src = (SrcList *) *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = (u8 *) src->pad14;
    *((s32 *) (((s8 *) arg0) + 0x68)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 0x14)), 0.0f);
  }
  {
    SrcList *src = (SrcList *) *((u8 **) (((s8 *) arg0) + 0));
    u8 *ptr2 = (u8 *) src->pad14;
    *((s32 *) (((s8 *) arg0) + 0x6c)) = build_render_node_from_source(*((s32 *) (((s8 *) ptr2) + 0x18)), 0.0f);
  }
}
