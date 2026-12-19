#include "m2c_prelude.h"

M2C_UNK bind_planet_context_resource_references();
M2C_UNK initialize_planet_context_record();
M2C_UNK prepare_scene_resource_context_from_request();
M2C_UNK process_scene_resource_block_once();
extern u8 D_0044AE68[];
extern s32 D_0051CCE0[];
extern s32 D_0051CD00[];
extern s32 D_0051CD04[];
extern s32 D_0051CD08[];
extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];

void initialize_scene_resource_context_for_current_row(void)
{
  s32 *new_var;
  prepare_scene_resource_context_from_request(&(*D_0051CCE0));
  if ((*(new_var = &(*D_0051CD04))) != 0)
  {
    process_scene_resource_block_once(*(&(*D_0051CD04)));
  }
  if ((*D_0051CD08) != 0)
  {
    process_scene_resource_block_once(*D_0051CD08);
  }
  if ((*D_0051CD00) != 0)
  {
    process_scene_resource_block_once(*D_0051CD00);
  }
  if ((*D_0051CD0C) != 0)
  {
    process_scene_resource_block_once(*D_0051CD0C);
  }
  initialize_planet_context_record(&(*D_0051CCE0));
  bind_planet_context_resource_references(&(*D_0051CCE0));
  *D_0051CD20 = *(s32 *)((&(*D_0044AE68)) + ((*D_0051CCE0) * 0x5C));
}



