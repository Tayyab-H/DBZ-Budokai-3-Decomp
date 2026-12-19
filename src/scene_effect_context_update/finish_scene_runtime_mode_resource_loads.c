#include "m2c_prelude.h"

s32 dispatch_registered_resource_format();
extern void transition_scene_runtime_mode_back_to_tick();

typedef struct {
  u8 *p[3];
  s32 v[3];
  s32 pad;
  s32 state;
} Sub;

void finish_scene_runtime_mode_resource_loads(u8 *arg0)
{
  Sub *s = (Sub *) (arg0 + 0x30);
  s32 i;
  u8 **pp;
  void *f;
  i = 0;
  pp = s->p;
  loop:
  if ((*((s16 *) ((*pp) + 4))) == 3)
  {
    i++;
    pp++;
    if (i >= 3)
    {
      i = 0;
      pp = s->p;
      do
      {
        dispatch_registered_resource_format(*((s32 *) ((*pp) + 0x54)));
        i++;
        pp++;
      }
      while (i < 3);
      s->v[0] = *((s32 *) (s->p[0] + 0x54));
      s->v[1] = *((s32 *) (s->p[1] + 0x54));
      s->v[2] = *((s32 *) (s->p[2] + 0x54));
      switch (s->state)
      {
        case 0:
          s->state = 1;
          break;

        case 2:
          s->state = 3;
          break;

      }

      *((void **) (arg0 + 0x1C)) = (&transition_scene_runtime_mode_back_to_tick) == 0 ? (void *) 0 : (void *) &transition_scene_runtime_mode_back_to_tick;
    }
    else
    {
      goto loop;
    }
  }

}

