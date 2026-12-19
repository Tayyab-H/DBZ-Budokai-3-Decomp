#include "m2c_prelude.h"
void *memcpy_00125740(void *, const void *, s32);
u8 *get_current_collision_scene_record(void);
void set_resource_translation_context(u8 *, s32);
void store_effect_template_block_index(s32);
void copy_masked_effect_rows_from_block(u8 *);
s32 exchange_render_packed_color_word(s32);
void set_render_alpha_factor(f32);
void update_render_state_words(s32,s32,s32,s32,s32);
void prepare_resource_transform_matrix(const void *);
s32 process_resource_transform_object(const void *);
void process_transform_matrix_descriptor(const void *);
extern s32 D_00470238;
extern u8 *D_00470570;
extern u8 *D_0047064C;
extern u8 D_00495718[], D_00495758[];
extern union { u128 quad; f32 lanes[4]; } D_0051CCD0;
extern s32 D_0051CD20[];
typedef struct Resource { u8 pad[0xA4]; u8 *context; } Resource;
typedef struct Entry { s32 pad; Resource *resource; u8 rest[0x1C]; } Entry;
typedef struct Globals { u8 pad[0x34]; Entry *entries; } Globals;
extern Globals D_0051CCE0[];
#define FIELD(p,t,o) (*(t *)((s8 *)(p)+(o)))
typedef struct Obj { u8 pad0[0x10]; u8 *data; u8 pad14[12]; s32 flags; u8 pad24[12]; s32 enabled; u8 pad34[44]; } Obj;
void FUN_001f2a90(Obj *arg0)
{
  Globals *base;
  s32 index;
  u8 *block;
  void **object;
  u8 *part;
  u8 *context;
  u8 *src;
  u8 *dst;
  base = D_0051CCE0;
  index = *D_0051CD20;
  part = ((u8 *) arg0) + 0x30;
  if (arg0->enabled)
  {
    memcpy_00125740(D_00495718, part + 0x10, 0x10);
    memcpy_00125740(D_00495758, part + 0x20, 0x10);
  }
  context = base->entries[index].resource->context;
  if (context)
  {
    D_00470238 = 1;
    set_resource_translation_context(context, 0x02002000);
  }
  block = *((u8 **) (((s8 *) arg0->data) + 0x10));
  if (*((s32 *) (((s8 *) block) + 0)))
  {
    store_effect_template_block_index(*((s16 *) (((s8 *) block) + 0xE)));
    copy_masked_effect_rows_from_block(0);
    store_effect_template_block_index(0);
  }
  object = *((void ***) (((s8 *) arg0->data) + 8));
  {
  u32 active_flags = arg0->flags;
  if ((active_flags & 0x800) || (active_flags & 0x8000))
  {
    if (arg0->enabled)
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
    if (!((*((f32 *) (((s8 *) D_00470570) + 0x892C))) <= 0.0f))
    {
      exchange_render_packed_color_word(*((s32 *) (((s8 *) D_00470570) + 0x8928)));
      set_render_alpha_factor(*((f32 *) (((s8 *) D_00470570) + 0x892C)));
      update_render_state_words(0x8000, 0, 0, 0x8000, 0);
    }
  }
  }
  if (object)
  {
    prepare_resource_transform_matrix(*object);
    process_resource_transform_object(*object);
  }
  else
  {
    process_transform_matrix_descriptor(*((void **) (((s8 *) arg0->data) + 4)));
  }
  {
  u32 post_flags = arg0->flags;
  if ((post_flags & 0x800) || (post_flags & 0x8000))
  {
    D_0047064C = 0;
    if (!((*((f32 *) (((s8 *) D_00470570) + 0x892C))) <= 0.0f))
    {
      update_render_state_words(0, 0x8000, 0, 0, 0);
    }
  }
  }
}
