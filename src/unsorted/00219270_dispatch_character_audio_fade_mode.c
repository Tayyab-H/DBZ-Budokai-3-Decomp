#include "character_audio_resource_request.h"
#include "render_data_context.h"
#include "tcb_scheduler.h"
#include <stdint.h>
extern const uint32_t *D_0044F494[];
extern void FUN_00218f00(uint32_t);
extern void FUN_002186d0();
extern char D_0046A3B8[];
void dispatch_character_audio_fade_mode(int32_t mode)
{
  if (mode >= 0)
    goto dispatch;
  {
  volatile uint8_t * const render_data = g_render_data_base;
  const int32_t pending_route = *((volatile int32_t *) ((void *) (render_data + 0x684u)));
  if (pending_route == -1)
    goto done;
  {
    CharacterAudioResourceRequestRecord * const route = (CharacterAudioResourceRequestRecord *) ((void *) ((render_data + 0x5c4u) + (((uintptr_t) pending_route) * 0x20u)));
    CharacterAudioFadeTaskContext *task;
    if (route->unknown_1c != 0)
    {
      task = (CharacterAudioFadeTaskContext *) ((uintptr_t) route->unknown_1c);
    }
    else
    {
      task = (CharacterAudioFadeTaskContext *) ((void *) register_tcb((uintptr_t) FUN_002186d0, 0u, 0x4080u, 0x20u, 0x00800002u, D_0046A3B8));
    }
    task->request_record_30 = route;
    task->route_gain_factor_34 = route->route_gain_factor_00;
    task->destination_gain_38 = 0.0f;
    task->elapsed_3c = 0.0f;
    task->duration_40 = 120.0f;
    route->unknown_1c = (uint32_t) ((uintptr_t) task);
    *((volatile int32_t *) ((void *) (render_data + 0x684u))) = -1;
  }
  }
done:
  return;
dispatch:
  FUN_00218f00(D_0044F494[0][mode]);
}
