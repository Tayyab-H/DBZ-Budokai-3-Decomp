#include "m2c_prelude.h"
extern void *acquire_render_record_node(void *, float);
extern void *build_render_node_from_source(void *, float);
extern void collect_render_node_graph(s32, s32);
extern void set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_00470818;
void FUN_0027ec10(void *arg0)
{
  s8 *self;
  s8 *base;
  s32 context;
  s32 node;
  self = (s8 *)arg0;
  base = (s8 *)D_00470818;
  context = *(s32 *)(base + 0xC);
  D_00470704 = context;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(context, 0x2000);
  D_00470238 = 0;
  node = *(s32 *)(self + 12);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 12) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 0), 0.0f);
  node = *(s32 *)(self + 16);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 16) = build_render_node_from_source(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 20) + 0), 0.0f);
  node = *(s32 *)(self + 36);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 36) = build_render_node_from_source(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 20) + 12), 0.0f);
  node = *(s32 *)(self + 52);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 52) = build_render_node_from_source(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 20) + 20), 0.0f);
  node = *(s32 *)(self + 28);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 28) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 64), 0.0f);
  node = *(s32 *)(self + 32);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 32) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 112), 0.0f);
  node = *(s32 *)(self + 20);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 20) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 40), 0.0f);
  node = *(s32 *)(self + 24);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 24) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 52), 0.0f);
  node = *(s32 *)(self + 40);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 40) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 76), 0.0f);
  node = *(s32 *)(self + 44);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 44) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 88), 0.0f);
  node = *(s32 *)(self + 48);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 48) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 100), 0.0f);
}
