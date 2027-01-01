#include "scene_render_support.h"
#include "render_state_helpers.h"
#include "character_component_render.h"
#include "render_packet_batch.h"
#include "vu_matrix_state.h"

typedef struct { uint32_t a,b,c,d; } PayloadQuad;
typedef struct RenderParams { int32_t unk0; int16_t x,y,z,w; uint32_t a,b; } RenderParams;
extern RenderParams D_0044B790;
extern PayloadQuad D_0044B7B0, D_0044B7C0;
extern uint32_t D_0046FD5C, D_00470238;
extern float D_0046FD44;
extern uint32_t D_00470634;
extern float *D_00470638;
extern void *D_00470640;
extern void FUN_001303e0(RenderParams *, const float *);
extern void fill_default_view_projection_parameters(float *);
extern void *FUN_00132610(float,float,float *);
extern void FUN_00136e80(uint32_t, const void *, int, unsigned long long, unsigned long long);
extern void prepare_dual_context_records(uint32_t);
extern void queue_gs_scissor_rect(const float *,uint32_t);
extern void process_transform_matrix_context(void *,const void *,const uint32_t *,int);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern int32_t process_resource_transform_object(const void *);
extern void set_global_float_quad(float,float,float,float);
extern uint32_t FUN_001308a0(uint32_t,uint32_t,uint32_t,const void *);
extern void configure_view_projection_state(void *,float,float);

void render_scene_resource_payload(void *render_state)
{
  SceneRenderStateRecord *record = render_state;
  RenderParams setup __attribute__((aligned(16)));
  uint32_t scale;
  float projection[24] __attribute__((aligned(16)));


  unsigned char *state_bytes;

  uint32_t saved;
  setup = D_0044B790;
  scale = D_0046FD5C >> 5;
  setup.a = scale;
  setup.b = scale;
  FUN_001303e0(&setup, 0);
  fill_default_view_projection_parameters(projection);
  FUN_00132610(0.0f, 0.0f, projection);
  queue_gs_scissor_rect(0, 0);
  saved = update_render_state_token_pair(0, 0x20002);
  { PayloadQuad viewport __attribute__((aligned(16)))=D_0044B7B0; PayloadQuad clear __attribute__((aligned(16)))={0}; PayloadQuad scissor __attribute__((aligned(16)));
  FUN_00136e80(0x100, &clear, -1, 0, 0);
  append_vu_transform_packet((float *) (&viewport));
  viewport.a = 0x43800000;
  viewport.b = 0x43800000;
  append_vu_transform_packet((float *) (&viewport));
  flush_render_packet_batch();
  scissor = D_0044B7C0;
  queue_gs_scissor_rect((float *) (&scissor), 1);
  prepare_dual_context_records(0);
  D_00470238 = 0;
  push_vu_register_state(record);
  {
    const float *source = get_render_source_vector();
    D_0046FD44 = 4.0f;
    state_bytes = (unsigned char *) record;
    process_transform_matrix_context(state_bytes + 0x40, source, (const uint32_t *) record->source_word_4c_f0, 0);
  }
  D_0046FD44 = 0.0f;
  transform_four_vectors_with_two_global_matrices(state_bytes + 0x40);
  update_render_state_words(0x13c00728, 0, 0, 0x10800200, 0);
  set_global_float_quad(0.0f, 0.0f, 0.0f, 1.0f);
  process_resource_transform_object((void *) record->source_word_4c_f0);
  draw_character_component_set((void *) record->source_word_58_f4);
  update_render_state_words(0, 0x13c00728, 0, 0, 0);
  set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
  pop_vu_register_states(1);
  update_render_state_token_pair(0, saved);
  *((uint32_t *) (state_bytes + 0xf8)) = FUN_001308a0(0, D_00470634, 0, 0);
  FUN_001303e0(0, 0);
  configure_view_projection_state(D_00470638, 0.0f, 0.0f);
  transform_four_vectors_with_two_global_matrices(D_00470640);
  queue_gs_scissor_rect(0, 0);
  }
}
