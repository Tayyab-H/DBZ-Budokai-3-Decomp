#include "m2c_prelude.h"
void FUN_0030bfc0(void *);
void FUN_0030c280(void *);
void FUN_0030c6f0(void *);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704, D_00470708, D_0047070C;
extern u8 *D_00470994;
extern void FUN_0030c8f0(void);
extern void FUN_0030c9c0(void);
void FUN_0030cd80(u8 *arg0)
{
  u8 *p;
  u8 *q;
  s32 count;
  s32 context;
  s32 i;
  u8 *scan;
  void (*callback)(void);
  f32 time;
  p = *((u8 **) (arg0 + 0x30));
  FUN_0030bfc0(p);
  time = (*((f32 *) (p + 0x1c))) - D_004703BC;
  *((f32 *) (p + 0x1c)) = time;
  if (time <= 0.0f)
  {
    FUN_0030c6f0(p);
    count = 0;
    i = 0;
    scan = p;
    do
    {
      if (*((s8 *) (scan + 0x208)))
      {
        count = (s16) (count + 1);
      }
      i++;
      scan += 0x28;
    }
    while (i < 30);
    *((s16 *) (p + 0x10)) = count;
    if ((*((s16 *) (p + 0x12))) >= ((s16) count))
    {
      *((s16 *) (p + 0x12)) = ((s16) count) - 1;
    }
    if (((s16) count) == 0)
    {
      *((s16 *) (p + 0x12)) = 0;
    }
    FUN_0030c280(p);
    *((s16 *) (p + 4)) = 2;
    switch (*((s16 *) (p + 2)))
    {
      case 1:
        *((s16 *) (p + 2)) = -1;
        *((s16 *) p) = 5;
        q = *((u8 **) (arg0 + 0x30));
        *((s16 *) q) = 5;
        *((s16 *) (q + 2)) = 1;
        *((s16 *) (q + 4)) = 3;
        context = *((s32 *) (D_00470994 + 0xc));
        D_00470704 = context;
        D_0047070C = 0x4000;
        D_00470708 = 0;
        set_resource_translation_context(context, 0x4000);
        D_00470238 = 0;
        if (*((s32 *) (q + 0x64)))
      {
        collect_render_node_graph(*((s32 *) (q + 0x64)), 1);
        *((s32 *) (q + 0x64)) = 0;
      }
        callback = FUN_0030c8f0;
        *((void (**)(void)) (arg0 + 0x1c)) = callback == 0 ? 0 : callback;
        break;

      case 0:
        *((s16 *) (p + 2)) = -1;
        *((s16 *) p) = 5;
        if (*((s32 *) (p + 0x64)))
      {
        collect_render_node_graph(*((s32 *) (p + 0x64)), 1);
        *((s32 *) (p + 0x64)) = 0;
      }
        callback = FUN_0030c8f0;
        *((void (**)(void)) (arg0 + 0x1c)) = callback == 0 ? 0 : callback;
        break;

      default:
        *((s16 *) p) = 4;
        callback = FUN_0030c9c0;
        *((void (**)(void))(arg0 + 0x1c)) = callback == 0 ? 0 : callback;
        break;
    }
  }
}
