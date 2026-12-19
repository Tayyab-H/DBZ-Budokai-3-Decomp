#include "m2c_prelude.h"
void FUN_00143d60(s32,s32,s32,s32);
void FUN_00143f20(s32,s32,f32);
void FUN_002b5fd0(s64,s32);
void FUN_002d2e50(s8);
void FUN_002d3170(s32,void *,s32,s32);
void FUN_002d33b0(s32,void *,s32,s32,s32);
s32 acquire_render_record_node(s32,f32);
void collect_render_node_graph(s32,s32);
void request_audio_resource_on_route(s32,s32,s32);
void set_audio_route_gain(s32,f32);
void set_audio_route_state(s32,s32);
typedef struct { s32 a,b; f32 c; } Offsets;
extern Offsets D_00456B98;
typedef struct { s16 x[5]; } Choices;
extern Choices D_00456BA8;
typedef struct { s32 a[34]; } AudioTable;
extern AudioTable D_00456C80;
typedef union { f32 f; s8 b[4]; } Selection;
extern Selection D_00470178;
extern u8 *D_00470934;
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[], D_00493086[], D_0049308A[], D_004930EA[];
extern s16 D_004E05DC[];
extern f32 D_004E0614[], D_004E0618[];
extern void FUN_002ddf00(void);
void FUN_002dd510(void)
{
  Offsets offsets;
  Choices choices;
  AudioTable audio;
  Selection selection, *selection_ptr;
  int new_var2;
  register u8 *base;
  s32 stride;
  u8 *p;
  s32 mode;
  s32 flags;
  s32 buttons;

  AudioTable *new_var4;
  s16 **new_var;
  u8 *new_var3;
  s32 index;
  s32 i;
  u8 *global;
  s32 *node;
  s32 *off;
  s32 *loopnode;
  s16 *state;
  index = 3;
  base = D_00470934;
  mode = *((s32 *) (base + 0x37c));
  buttons = (*D_00492FCE) | (*D_00493086);
  p = D_004E05DC;
  flags = ((*D_00492FD2) | (*D_00493032)) | ((*D_0049308A) | (*D_004930EA));
  offsets = D_00456B98;
  state = p;
  if (buttons & 1)
  {
    FUN_002b5fd0(((s64) 0x40041) << 32, index);
    return;
  }
  if ((flags & 0xa0) && (mode != 3))
  {
    stride = mode * 4;
    p = (u8 *)&((s32 *)(base + 0x3D0))[mode];
    new_var = (s16 **)p;
    FUN_002d3170(flags, *new_var, *(s32 *)(p + 12), 0);
    global = D_00470934;
    new_var2 = (*(*new_var)) + ((s32 *) (&offsets))[mode];
    node = &((s32 *)(base + 0x84))[mode];
    index = new_var2;
    if (*node)
    {
      collect_render_node_graph(*node, 1);
    }
    *node = acquire_render_record_node((*((s32 **) ((*((u8 **) (global + 8))) + 0x1c)))[index], 0.0f);
    if (mode == 1)
    {
      choices = D_00456BA8;
      state[2] = choices.x[*((s16 *) (base + 0x3e8))];
    }
  }
  if ((buttons & 0x4000) && (mode == 3))
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    state[0] = 1;
    state[2] = -1;
    state[1] = 1;
    *((s16 *) (base + 0x3e8)) = 4;
    i = 0;
    off = (s32 *) (&offsets);
    loopnode = (s32 *) base;
    do
    {
      index = (*(*((s16 **) (((u8 *) loopnode) + 0x3d0)))) + (*off);
      global = D_00470934;
      if (loopnode[0x21])
      {
        collect_render_node_graph(loopnode[0x21], 1);
      }
      loopnode[0x21] = acquire_render_record_node((*((s32 **) ((*((u8 **) (global + 8))) + 0x1c)))[index], 0.0f);
      i++;
      off++;
      loopnode++;
    }
    while (i < 3);
  }
  FUN_002d33b0(flags, base + 0x37c, 0, 4, 1);
  new_var4 = &D_00456C80;
  selection_ptr = &selection;
  *selection_ptr = D_00470178;

  FUN_002d2e50(selection_ptr->b[*((s32 *) (base + 0x37C))]);
  if (buttons & 0x1000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    audio = D_00456C80;
    set_audio_route_gain(1, *D_004E0618);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, ((s32 *) (&audio))[2] | 0x20000, 0);
    global = D_00470934;
    *((s32 *) (global + 0x360)) = 0;
    *((s32 *) (global + 0x368)) = 0;
    *((s32 *) (global + 0x388)) = 0;
    *((s32 *) (global + 0x37c)) = 0;
    *((void (**)(void)) (global + 0x344)) = FUN_002ddf00;
  }
}












