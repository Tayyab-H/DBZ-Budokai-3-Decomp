#include "m2c_prelude.h"
typedef void (*CB)(u8 *);
typedef struct State {
 s8 mode, active, flag, pad3, selection; u8 pad5[2]; u8 toggle; u8 pad8[3]; s8 flagB;
 u8 padC[0x1C]; s32 a28,a2C,a30,a34; u8 pad38[0x18]; s32 node; u8 pad54[8]; f32 value,goal,step; u8 pad68[4]; u8 copy[12]; u8 *source;
} State;
typedef struct Owner { u8 pad[0x1C]; CB callback; u8 pad20[0x10]; State *state; } Owner;
typedef struct Resources { u8 pad[8]; u8 *table; s32 context; } Resources;
void FUN_00280d90(s32,f32,f32);
void FUN_002b7200(s32,f32,f32);
void FUN_002f9510(s32,f32,f32);
s32 FUN_003101d0(s32);
void FUN_00310290(s32);
s32 build_render_node_from_source(s32,f32);
void collect_render_node_graph(s32,s32);
void memcpy_00125740(void *,const void *,s32);
void set_resource_translation_context(s32,s32);
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C;
extern Resources *D_00470810;
extern void FUN_0027cb20(u8 *);
static inline void fade(State *s0, f32 goal, f32 duration) {
 f32 step;
 s0->goal=goal;
 step=(goal-s0->value)/duration;
 s0->step=step; s0->value+=step;
 if(s0->a28) FUN_002f9510(s0->a28,goal,duration);
 if(s0->a2C) FUN_00280d90(s0->a2C,goal,duration);
 if(s0->a30) FUN_002b7200(s0->a30,goal,duration);
}
void FUN_0027c140(u8 *task)
{
  Owner *arg0 = (Owner *)task;
  State *s2;
  Resources *s1;
  State *s0;
  s32 index;
  s32 context;
  f32 step;
  s2 = arg0->state;
  if ((FUN_003101d0(s2->a34) & 255) == 4)
  {
    FUN_00310290(s2->a34);
    s2->a34 = 0;
    s2->mode = 4;
    s2->flag = -1;
    s2->flagB = 0;
    /* The retail copy uses raw profile bytes, including the sentinel row. */
    memcpy_00125740(s2->copy, (s2->source + (s2->selection * 12)) + 0x258, 12);
    s1 = D_00470810;
    index = (s2->toggle != 0) ^ 1;
    if (s2->active != 1)
    {
      s2->active = 1;
      context = s1->context;
      D_00470704 = context;
      D_0047070C = 0x3000;
      D_00470708 = 0;
      set_resource_translation_context(context, 0x3000);
      D_00470238 = 0;
      if (s2->node)
      {
        collect_render_node_graph(s2->node, 1);
      }
      s2->node = build_render_node_from_source(((s32 **) (s1->table + 0x14))[0][index], 0.0f);
    }
    s0 = arg0->state;
    fade(s0, 1.0f, 10.0f);
    arg0->callback = FUN_0027cb20 == 0 ? (CB)0 : FUN_0027cb20;
  }
}

