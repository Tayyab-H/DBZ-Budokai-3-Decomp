#include "m2c_prelude.h"

void set_audio_route_state(s32, s32);
extern s32 D_00470570;

typedef struct { s32 pad0; s32 pad4; s32 id; s32 state; s32 flags; s32 pad[3]; } Route;

void update_character_audio_resource_transition_routes(s32 arg0)
{
  Route *r = (Route *) (D_00470570 + 0x5C4);
  s32 from = (arg0) ? (3) : (1);
  s32 to = (arg0) ? (1) : (3);
  s32 i;
  for (i = 0; i < 5; i++, r++)
  {
    if ((from == r->state) && (!(r->flags & 4)))
    {
      set_audio_route_state(r->id, arg0 != 0);
      r->state = to;
    }
  }

}

