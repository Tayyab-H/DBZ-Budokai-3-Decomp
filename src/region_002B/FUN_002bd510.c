#include "m2c_prelude.h"

void FUN_0029e450(s32);
void FUN_002b5ef0(void);
void FUN_002f54c0(void);
void collect_render_node_graph(s32, s32);
void release_character_resource_context(s32);
void release_file_request(s32, s32);
void release_file_work_reference(s32);
void release_pool_block(void *);
void retire_tcb_record(s32);
extern u8 *D_00470910;

void FUN_002bd510(void)
{
  s32 i;
  s32 a;
  if (D_00470910 != 0)
  {
    for (i = 0; i < 0x45; i++)
    {
      a = *(s32 *) (D_00470910 + i * 4 + 0x38);
      if (a != 0) retire_tcb_record(a);
    }
    for (i = 0; i < 7; i++)
    {
      a = ((s32 *) D_00470910)[i];
      if (a != 0) release_file_request(a, 0);
      a = *(s32 *) (D_00470910 + i * 4 + 0x1C);
      if (a != 0) release_file_work_reference(a);
    }
    for (i = 0; i < 0x3C; i++)
    {
      a = *(s32 *) (D_00470910 + i * 4 + 0x168);
      if (a != 0) collect_render_node_graph(a, 1);
    }
    a = *(s32 *) (D_00470910 + 0x258);
    if (a != 0) release_character_resource_context(a);
    a = *(s32 *) (D_00470910 + 0x25C);
    if (a != 0) FUN_0029e450(a);
    FUN_002b5ef0();
    FUN_002f54c0();
    release_pool_block(D_00470910);
    D_00470910 = 0;
  }
}
