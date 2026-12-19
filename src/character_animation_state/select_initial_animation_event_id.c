#include "m2c_prelude.h"

typedef struct { u16 id; u16 pad[3]; u16 flags; u16 pad2[3]; } Ev;
typedef struct { u16 type; s16 count; Ev *ev; } Grp;
typedef struct { u8 pad[0x28]; s32 n; Grp *grp; } Src;

void select_initial_animation_event_id(u8 *arg0, Src *arg1)
{
  s32 i;
  s32 j;
  *(s32 *)(arg0 + 0x248) = -1;
  for (i = 0; i < arg1->n; i++) {
    Grp *g = &arg1->grp[i];
    if (g->type == 1) {
      for (j = 0; j < g->count; j++) {
        if ((g->ev[j].flags & 0x10F) == 1) {
          *(s32 *)(arg0 + 0x248) = g->ev[j].id;
          break;
        }
      }
      if (*(s32 *)(arg0 + 0x248) >= 0) return;
    }
  }
}
