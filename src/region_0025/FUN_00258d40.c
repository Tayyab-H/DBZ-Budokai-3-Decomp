#include "m2c_prelude.h"
#include <stddef.h>

#include "preview_panel_task.h"

typedef struct RenderSearchNode {
  u8 *resource;
  u8 reserved[8];
  s32 type;
  u8 unused[0x18];
  struct RenderSearchNode *next;
  struct RenderSearchNode *child;
} RenderSearchNode;

RenderSearchNode *FUN_00259cc0(RenderSearchNode *, s32);



void FUN_00258d40(PreviewState *arg0, s32 arg1)
{
  f32 var_f1;
  f32 var_f0;
  PreviewDrawingState *draw;
  s32 var_s1;
  RenderSearchNode *temp_v0;
  var_s1 = 0;
  draw = &arg0->drawing_task->data.drawing;
  do
  {
    temp_v0 = FUN_00259cc0((RenderSearchNode *)draw->screen, arg1 + var_s1);
    var_f1 = 128.5f;
    var_f0 = 159.5f;
    switch (arg0->style[var_s1] & 0xF)
    {
      case 1: var_f1 = 0.5f; var_f0 = 31.5f; break;
      case 2: var_f1 = 32.5f; var_f0 = 63.5f; break;
      case 8: var_f1 = 64.5f; var_f0 = 95.5f; break;
      case 4: var_f1 = 96.5f; var_f0 = 127.5f; break;
    }
    if (temp_v0 != 0)
    {
      if (temp_v0->child != 0)
      {
        ((PreviewNode *)temp_v0->child)->sprite->u_min = var_f1;
        ((PreviewNode *)temp_v0->child)->sprite->u_max = var_f0;
      }
    }
    var_s1 += 1;
  }
  while (var_s1 < 5);
}
