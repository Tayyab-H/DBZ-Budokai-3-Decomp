#include "gs_display_mode.h"
#include "ordered_resource_record.h"
#include "sofdec_playback.h"

#include <stdint.h>

typedef int32_t (*GsDisplayInterruptHandler)(void);

extern float D_0051D9A8[];
extern float D_0051D9AC[];
extern void set_render_animation_time_scale(float render_time_scale);
extern int sceGsSyncVCallback_00101190(GsDisplayInterruptHandler handler);
extern int32_t gs_display_interrupt_callback(void);

void reconfigure_scene_video_display_mode(int32_t mode)
{

  GsDisplayOutputConfiguration configuration = gs_display_configuration_template_00456B40;
  switch (mode)
  {
    case 0:
      break;
    case 1:
      configuration.standard_code = 3;
      *(uint16_t *)((unsigned char *)&configuration + 0x28) = 512;
      break;
    case 2:
      *((unsigned char *)&configuration + 0x22) = 0;
      configuration.standard_code = 0x50;
      configuration.configured_width = 640;
      break;
  }
  shutdown_sofdec_playback_system();
  apply_gs_display_configuration(&configuration);
  {
    float delta = gs_display_frame_time_scale_004703bc;
    D_0051D9A8[0] = delta;
    D_0051D9AC[0] = delta / 60.0f;
  }
  if (mode == 1)
  {
    set_render_animation_time_scale(1.2f);
  }
  else
  {
    set_render_animation_time_scale(1.0f);
  }
  initialize_sofdec_playback_system();
  (void) sceGsSyncVCallback_00101190(gs_display_interrupt_callback);
}

