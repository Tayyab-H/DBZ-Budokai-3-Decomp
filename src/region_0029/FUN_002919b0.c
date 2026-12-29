#include "m2c_prelude.h"

void FUN_002bf310(void);
void collect_render_node_graph(void *, s32);
void retire_tcb_record(void *);
extern u8 *D_005AA5A4[];
extern void *D_005AA5BC[];
extern void *D_005AA5C0[];
extern void *D_005AA5C4[];
extern void *D_005AA5F4[];
extern void *D_005AA5F8[];
extern void *D_005AA5FC[];
extern u8 *D_005AA604[];
extern void advance_hyper_control_overlay_fade_out(void);

void FUN_002919b0(void)
{

  if ((*D_005AA5F8) != 0)
  {
    collect_render_node_graph(*D_005AA5F8, 1);
    *D_005AA5F8 = 0;
  }
  if ((*D_005AA5C0) != 0)
  {
    retire_tcb_record(*D_005AA5C0);
    *D_005AA5C0 = 0;
  }
  if ((*D_005AA5F4) != 0)
  {
    collect_render_node_graph(*D_005AA5F4, 1);
    *D_005AA5F4 = 0;
  }
  if ((*D_005AA5BC) != 0)
  {
    retire_tcb_record(*D_005AA5BC);
    *D_005AA5BC = 0;
  }
  if ((*((s8 *) (((s8 *) *D_005AA604) + 0x11E6))) == 0)
  {
    if ((*D_005AA5FC) != 0)
    {
      collect_render_node_graph(*D_005AA5FC, 1);
      *D_005AA5FC = 0;
    }
    if ((*D_005AA5C4) != 0)
    {
      retire_tcb_record(*D_005AA5C4);
      *D_005AA5C4 = 0;
    }
  }
  FUN_002bf310();
  {
    typedef struct {u8 pad[0x1c];void (*callback)(void);u8 pad20[0x20];u32 duration;} OverlayTask;
    OverlayTask **overlay_slot;
    OverlayTask *overlay;
    ((OverlayTask *)*D_005AA5A4)->duration=0x41800000u;
    overlay_slot=(OverlayTask **)D_005AA5A4; overlay=*overlay_slot;
    overlay->callback=advance_hyper_control_overlay_fade_out==0?0:advance_hyper_control_overlay_fade_out;
  }
}
