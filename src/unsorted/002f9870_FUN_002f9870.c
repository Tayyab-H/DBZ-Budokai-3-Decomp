#include "m2c_prelude.h"

s32 audio_routes_all_report_state_0_or_5(s32);
s32 request_audio_resource_on_route(s32, s32, s32);
void retire_tcb_record(void *);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern u8 *D_00470974;
extern f32 D_004E0618[];

void FUN_002f9870(void *arg0)
{
  s32 resource_id;
  u8 *payload;
  payload = ((u8 *) arg0) + 0x30;
  if ((*((s32 *) (((s8 *) arg0) + 0x34))) != 0)
  {
    /* Advance the scene audio queue when this task reports completion. */
    if (audio_routes_all_report_state_0_or_5(1) & 5)
    {
      *((s16 *) (((s8 *) D_00470974) + 0x5E)) = (s16) ((*((s16 *) (((s8 *) D_00470974) + 0x5E))) + 1);
      retire_tcb_record(arg0);
    }
  }
  else
  {
    if ((*((s16 *) (((s8 *) D_00470974) + 0x5E))) == (*((s32 *) (((s8 *) payload) + 8))))
    {
      resource_id = *(s32 *)payload;
      set_audio_route_gain(1, D_004E0618[0]);
      set_audio_route_state(1, 0);
      request_audio_resource_on_route(1, resource_id | 0x20000, 0);
      *((s32 *) (((s8 *) payload) + 4)) = 1;
    }
  }
}
