#include "m2c_prelude.h"
void *memcpy_00125740(void *, const void *, s32);
extern u8 D_00495718[], D_00495758[];
void set_resource_translation_context(u8 *, s32);
void store_effect_template_block_index(s32);
void copy_masked_effect_rows_from_block(u8 *);
u8 *get_current_collision_scene_record(void);
s32 exchange_render_packed_color_word(s32);
void set_render_alpha_factor(f32);
void update_render_state_words(s32,s32,s32,s32,s32);
void process_transform_matrix_descriptor(const void *);
extern s32 D_00470238;
extern u8 *D_00470570;
extern u8 *D_0047064C;
extern union { u128 quad; f32 lanes[4]; } D_0051CCD0;
typedef struct Resource { u8 pad[0xA4]; u8 *context; } Resource;
typedef struct Entry { s32 pad; Resource *resource; u8 rest[0x1C]; } Entry;
typedef struct Globals { u8 pad[0x34]; Entry *entries; } Globals;
extern Globals D_0051CCE0[];
extern s32 D_0051CD20[];
typedef struct Descriptor { s32 pad; void *transform; s32 pad2[2]; void *block; } Descriptor;
typedef struct Object { u8 pad[0x10]; Descriptor *descriptor; u8 pad2[0xC]; s32 flags; u8 pad3[0xC]; s32 scene; } Object;
void FUN_001f32f0(Object *arg0)
{
  u8 *resource;
  void *block;
  s32 entry_index;
  Globals *new_var2;
  u8 *src;
  u8 *dst;
  Globals *new_var;
  u8 *descriptor = (u8 *)arg0 + 0x30;
  if (arg0->scene)
  {
    memcpy_00125740(D_00495718, descriptor + 0x10, 0x10);
    memcpy_00125740(D_00495758, descriptor + 0x20, 0x10);
  }
  new_var2 = (Globals *) ((void *) D_0051CCE0);
  entry_index = *D_0051CD20;
  new_var = new_var2;
  resource = new_var->entries[entry_index].resource->context;
  if (resource != 0)
  {
    D_00470238 = 1;
    set_resource_translation_context(resource, 0x02002000);
  }
  block = arg0->descriptor->block;
  if ((*((s32 *) block)) != 0)
  {
    store_effect_template_block_index(*((s16 *) (((u8 *) block) + 0xE)));
    copy_masked_effect_rows_from_block(0);
    store_effect_template_block_index(0);
  }
  {
    u32 flags = arg0->flags;
    if ((flags & 0x800) || (flags & 0x8000))
    {
      if (arg0->scene)
      {
        src = get_current_collision_scene_record();
        dst = (u8 *)&D_0051CCD0;
        /* VU0 macro code */
        asm volatile {
          lqc2 vf1, 0(src)
          sqc2 vf1, 0(dst)
        }
        D_0051CCD0.lanes[3] = 1.0f;
        D_0047064C = (u8 *)&D_0051CCD0;
      }
      if (!((*((f32 *) (((u8 *) D_00470570) + 0x892C))) <= 0.0f))
      {
        exchange_render_packed_color_word(*((s32 *) (((u8 *) D_00470570) + 0x8928)));
        set_render_alpha_factor(*((f32 *) (((u8 *) D_00470570) + 0x892C)));
        update_render_state_words(0x8000, 0, 0, 0x8000, 0);
      }
    }
  }
  process_transform_matrix_descriptor(arg0->descriptor->transform);
  {
    u32 flags = arg0->flags;
    if ((flags & 0x800) || (flags & 0x8000))
    {
      D_0047064C = 0;
      if (!((*((f32 *) (((u8 *) D_00470570) + 0x892C))) <= 0.0f))
      {
        update_render_state_words(0, 0x8000, 0, 0, 0);
      }
    }
  }
}
