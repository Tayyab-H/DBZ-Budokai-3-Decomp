#include "m2c_prelude.h"
void copy_masked_effect_rows_from_block(u8 *);
s32 exchange_render_packed_color_word(s32);
u8 *get_current_collision_scene_record(void);
void *memcpy_00125740(void *, const void *, s32);
void prepare_resource_transform_matrix(const void *);
s32 process_resource_transform_object(const void *);
void process_transform_matrix_descriptor(const void *);
void set_render_alpha_factor(f32);
void set_resource_translation_context(u8 *, s32);
void store_effect_template_block_index(s32);
void update_render_state_words(s32,s32,s32,s32,s32);
extern s32 D_00470238;
extern u8 *D_00470570;
extern u8 *D_0047064C;
extern u8 D_00495718[], D_00495758[];
extern union { u128 quad; f32 lanes[4]; } D_0051CCD0;
extern u8 *D_0051CD00[];
typedef struct { s32 enabled; u8 reserved[10]; s16 template_index; } EffectBlock;
void FUN_001f2570(u8 *arg0)
{
  void **obj;
  u8 *ctx;
  u8 *descriptor;
  u8 *src;
  u8 *dst;
  descriptor = arg0 + 0x30;
  if (*((s32 *) (arg0 + 0x30)))
  {
    memcpy_00125740(D_00495718, descriptor + 0x10, 0x10);
    memcpy_00125740(D_00495758, descriptor + 0x20, 0x10);
  }
  ctx = *((u8 **) ((*D_0051CD00) + 0x1C));
  if (ctx)
  {
    D_00470238 = 0;
    set_resource_translation_context(ctx, 0x02001000);
  }
  {
  EffectBlock *block = *((EffectBlock **) ((*((u8 **) (arg0 + 0x10))) + 0x10));
  if (block->enabled)
  {
    store_effect_template_block_index(block->template_index);
    copy_masked_effect_rows_from_block(0);
    store_effect_template_block_index(0);
  }
  }
  obj = *((void ***) ((*((u8 **) (arg0 + 0x10))) + 8));
  {
    u32 active_flags = *((u32 *) (arg0 + 0x20));
    if ((active_flags & 0x800) || (active_flags & 0x8000))
    {
      if (*((s32 *) (arg0 + 0x30)))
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
      if (!((*((f32 *) (D_00470570 + 0x892C))) <= 0.0f))
      {
        exchange_render_packed_color_word(*((s32 *) (D_00470570 + 0x8928)));
        set_render_alpha_factor(*((f32 *) (D_00470570 + 0x892C)));
        update_render_state_words(0x8000, 0, 0, 0x8000, 0);
      }
    }
  }
  if (obj)
  {
    prepare_resource_transform_matrix(*obj);
    process_resource_transform_object(*obj);
  }
  else
  {
    process_transform_matrix_descriptor(*((void **) ((*((u8 **) (arg0 + 0x10))) + 4)));
  }
  {
    u32 post_flags = *((u32 *) (arg0 + 0x20));
    if ((post_flags & 0x800) || (post_flags & 0x8000))
    {
      D_0047064C = 0;
      if (!((*((f32 *) (D_00470570 + 0x892C))) <= 0.0f))
      {
        update_render_state_words(0, 0x8000, 0, 0, 0);
      }
    }
  }
}
