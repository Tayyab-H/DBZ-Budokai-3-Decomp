#include "m2c_prelude.h"
void *acquire_render_record_node(void *, float);
void *build_render_node_from_source(void *, float);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern void *D_00470818;
void FUN_0027ee70(void *arg0)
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
  node = *(s32 *)(self + 20);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 20) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 32), 0.0f);
  node = *(s32 *)(self + 24);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 24) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 44), 0.0f);
  node = *(s32 *)(self + 28);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 28) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 56), 0.0f);
  node = *(s32 *)(self + 32);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 32) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 104), 0.0f);
  node = *(s32 *)(self + 36);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 36) = build_render_node_from_source(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 20) + 4), 0.0f);
  node = *(s32 *)(self + 40);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 40) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 68), 0.0f);
  node = *(s32 *)(self + 44);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 44) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 80), 0.0f);
  node = *(s32 *)(self + 48);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 48) = acquire_render_record_node(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 28) + 92), 0.0f);
  node = *(s32 *)(self + 52);
  if (node != 0) {
    collect_render_node_graph(node, 1);
  }
  *(void **)(self + 52) = build_render_node_from_source(*(void **)(*(s8 **)(*(s8 **)(base + 8) + 20) + 16), 0.0f);
}
