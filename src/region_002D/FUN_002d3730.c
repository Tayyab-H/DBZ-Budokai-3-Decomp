#include "m2c_prelude.h"

/* Draw selection widgets and copy each caller-provided transform to its queued record. */

typedef struct RenderPositionRecord {
    u8 reserved[0x50];
    f32 world_position[4];
} RenderPositionRecord;
typedef struct RenderRecordNode {
    u8 reserved[0x30];
    RenderPositionRecord *record;
} RenderRecordNode;
typedef struct SceneRenderState {
    u8 pad00[0xC];
    u8 *resource_header;
    u8 pad10[0x2E4 - 0x10];
    RenderRecordNode *node_2e4, *node_2e8, *node_2ec, *node_2f0, *node_2f4;
    RenderRecordNode *node_2f8, *node_2fc, *node_300, *node_304, *node_308;
    u8 pad30c[0x404 - 0x30C];
    s32 left_displacement, right_displacement;
} SceneRenderState;
extern void advance_render_animation_node(RenderRecordNode *, f32);
typedef struct ScenePosition { f32 x, y, z, w; } ScenePosition;
extern void apply_render_position_vector(const f32 *);
extern void collect_render_queue_records(u8 *);
extern void pop_render_state_record(void);
typedef struct RenderStateRecord RenderStateRecord;
extern void push_render_state_record(const RenderStateRecord *);

extern void set_resource_translation_context(u8 *, s32);
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470934;

static inline void init_scene_position(ScenePosition *vector, f32 y)
{
    vector->x = 0.0f;
    vector->y = y;
    vector->z = 0.0f;
    vector->w = 1.0f;
}

static inline void begin_scene_record(SceneRenderState *scene, const ScenePosition *position, RenderRecordNode *node)
{
    u8 *resource;
    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector((const f32 *)position);
    resource = scene->resource_header;
    D_00470704 = resource;
    D_00470708 = 0;
    D_0047070C = 0;
    set_resource_translation_context(resource, 0);
    D_00470238 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
}

void FUN_002d3730(const u8 *color0, const u8 *color1, const u8 *color2, const u8 *color3)
{
  const f32 *arg0 = (const f32 *)color0;
  const f32 *arg1 = (const f32 *)color1;
  const f32 *arg2 = (const f32 *)color2;
  const f32 *arg3 = (const f32 *)color3;
  u8 *temp_v0_10;
  u8 *temp_v0_11;
  u8 *temp_v0_2;
  u8 *temp_v0_3;
  u8 *temp_v0_4;
  u8 *temp_v0_5;
  u8 *temp_v0_6;
  u8 *temp_v0_7;
  u8 *temp_v0_8;
  u8 *temp_v0_9;
  SceneRenderState *temp_s0;
  RenderRecordNode *temp_s1;
  RenderRecordNode *temp_s2;
  RenderRecordNode *temp_s2_2;
  RenderRecordNode *temp_s2_3;
  RenderRecordNode *temp_s2_4;
  RenderRecordNode *temp_s3;
  RenderRecordNode *temp_s3_2;
  RenderRecordNode *temp_s3_3;
  RenderRecordNode *temp_s3_4;
  SceneRenderState *temp_s3_5;
  SceneRenderState *temp_s3_6;
  SceneRenderState *temp_s3_7;
  SceneRenderState *temp_s3_8;
  RenderRecordNode *temp_s4;
  RenderRecordNode *temp_s4_2;
  SceneRenderState *temp_s4_3;
  SceneRenderState *temp_s4_4;
  SceneRenderState *temp_s4_5;
  SceneRenderState *temp_s4_6;
  SceneRenderState *temp_s6;
  union { ScenePosition point; u128 alignment; } position;
  temp_s0 = (SceneRenderState *)D_00470934;
  temp_s4 = temp_s0->node_2e4;
  begin_scene_record(temp_s0, 0, temp_s4);
  if (arg0 != 0)
  {
    u8 *temp_v0 = (u8 *)temp_s4->record->world_position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(temp_v0)
}
  }
  collect_render_queue_records((u8 *)temp_s4);
  pop_render_state_record();
  temp_s4_2 = temp_s0->node_308;
  temp_s6 = (SceneRenderState *)D_00470934;
  begin_scene_record(temp_s6, 0, temp_s4_2);
  if (arg0 != 0)
  {
    temp_v0_2 = (u8 *)temp_s4_2->record->world_position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(temp_v0_2)
}
  }
  collect_render_queue_records((u8 *)temp_s4_2);
  pop_render_state_record();
  {
  init_scene_position(&position.point, -44.0f);
  temp_s3 = temp_s0->node_2e8;
  temp_s4_3 = (SceneRenderState *)D_00470934;
  begin_scene_record(temp_s4_3, 0, temp_s3);
  if (arg1 != ((void *) 0))
  {
    temp_v0_3 = (u8 *)temp_s3->record->world_position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg1)
sqc2 vf1, 0(temp_v0_3)
}
  }
  collect_render_queue_records((u8 *)temp_s3);
  pop_render_state_record();
  temp_s3_2 = temp_s0->node_2f4;
  temp_s4_4 = (SceneRenderState *)D_00470934;
  begin_scene_record(temp_s4_4, &position.point, temp_s3_2);
  if (arg1 != ((void *) 0))
  {
    temp_v0_4 = (u8 *)temp_s3_2->record->world_position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg1)
sqc2 vf1, 0(temp_v0_4)
}
  }
  collect_render_queue_records((u8 *)temp_s3_2);
  pop_render_state_record();
  {
    f32 displacement = 0.43f * (f32)temp_s0->left_displacement;
    position.point.x = -75.0f + displacement;
  }
  if ((*arg1) != 1.0f)
  {
    temp_s3_3 = temp_s0->node_2fc;
    temp_s4_5 = (SceneRenderState *)D_00470934;
    begin_scene_record(temp_s4_5, &position.point, temp_s3_3);
    if (arg1 != ((void *) 0))
    {
      temp_v0_5 = (u8 *)temp_s3_3->record->world_position;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg1)
sqc2 vf1, 0(temp_v0_5)
}
    }
    collect_render_queue_records((u8 *)temp_s3_3);
    pop_render_state_record();
  }
  else
  {
    position.point.y = 0;
    temp_s3_4 = temp_s0->node_304;
    temp_s4_6 = (SceneRenderState *)D_00470934;
    begin_scene_record(temp_s4_6, &position.point, temp_s3_4);
    if (arg1 != ((void *) 0))
    {
      temp_v0_6 = (u8 *)temp_s3_4->record->world_position;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg1)
sqc2 vf1, 0(temp_v0_6)
}
    }
    collect_render_queue_records((u8 *)temp_s3_4);
    pop_render_state_record();
  }
  }
  {
  position.point.y = 44.0f;
  position.point.x = 0.0f;
  position.point.z = 0.0f;
  position.point.w = 1.0f;
  temp_s2 = temp_s0->node_2ec;
  temp_s3_5 = (SceneRenderState *)D_00470934;
  begin_scene_record(temp_s3_5, 0, temp_s2);
  if (arg2 != ((void *) 0))
  {
    temp_v0_7 = (u8 *)temp_s2->record->world_position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg2)
sqc2 vf1, 0(temp_v0_7)
}
  }
  collect_render_queue_records((u8 *)temp_s2);
  pop_render_state_record();
  temp_s2_2 = temp_s0->node_2f8;
  temp_s3_6 = (SceneRenderState *)D_00470934;
  begin_scene_record(temp_s3_6, 0, temp_s2_2);
  if (arg2 != ((void *) 0))
  {
    temp_v0_8 = (u8 *)temp_s2_2->record->world_position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg2)
sqc2 vf1, 0(temp_v0_8)
}
  }
  collect_render_queue_records((u8 *)temp_s2_2);
  pop_render_state_record();
  {
    f32 displacement = 0.43f * (f32)temp_s0->right_displacement;
    position.point.x = -75.0f + displacement;
  }
  if ((*arg2) != 1.0f)
  {
    position.point.y = 0;
    temp_s2_3 = temp_s0->node_300;
    temp_s3_7 = (SceneRenderState *)D_00470934;
    begin_scene_record(temp_s3_7, &position.point, temp_s2_3);
    if (arg2 != ((void *) 0))
    {
      temp_v0_9 = (u8 *)temp_s2_3->record->world_position;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg2)
sqc2 vf1, 0(temp_v0_9)
}
    }
    collect_render_queue_records((u8 *)temp_s2_3);
    pop_render_state_record();
  }
  else
  {
    temp_s2_4 = temp_s0->node_304;
    temp_s3_8 = (SceneRenderState *)D_00470934;
    begin_scene_record(temp_s3_8, &position.point, temp_s2_4);
    if (arg2 != ((void *) 0))
    {
      temp_v0_10 = (u8 *)temp_s2_4->record->world_position;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg2)
sqc2 vf1, 0(temp_v0_10)
}
    }
    collect_render_queue_records((u8 *)temp_s2_4);
    pop_render_state_record();
  }
  }
  temp_s1 = temp_s0->node_2f0;
  temp_s0 = (SceneRenderState *)D_00470934;
  begin_scene_record(temp_s0, 0, temp_s1);
  if (arg3 != 0)
  {
    temp_v0_11 = (u8 *)temp_s1->record->world_position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg3)
sqc2 vf1, 0(temp_v0_11)
}
  }
  collect_render_queue_records((u8 *)temp_s1);
  pop_render_state_record();
}



