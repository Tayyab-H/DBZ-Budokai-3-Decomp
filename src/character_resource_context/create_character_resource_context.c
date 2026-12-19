#include "character_resource_context.h"
#include "character_resource_cache.h"
#include "character_model_resource.h"
#include "motion_object.h"
#include "resource_mapping.h"
#include "character_light_transform.h"
#include <string.h>
extern void *allocate_pool_block(uint32_t size, int allocation_class, const char *source_file, uint32_t line);
extern unsigned char D_00447440[];

CharacterResourceContext *create_character_resource_context(int32_t source_row, int32_t source_mode_entry, int32_t configuration_value, int32_t selector_index, int32_t create_light_owner)
{
  CharacterResourceContext *context;
  void *view;
  set_character_resource_file_mode(1);
  context = (CharacterResourceContext *)allocate_pool_block(0x28u, 1, "character.c", 0xb7u);
  memset(context, 0, sizeof(*context));
  *(uint32_t *)((uint8_t *)context + 0x24) = 0;
  context->character_table_entry = D_00447440 + source_row * 0x60;
  context->source_row = source_row;
  context->source_mode_entry = source_mode_entry;
  context->unknown_14 = configuration_value;
  context->selector_index = selector_index;
  context->resource_a = get_or_allocate_character_model_resource(source_row, source_mode_entry, configuration_value, selector_index);
  context->resource_b = get_or_allocate_character_resource(source_row, source_mode_entry, configuration_value, selector_index);
  context->selected_resource_view = 0;
  if (context->resource_b != 0) {
    view = *(void **)((uint8_t *)context->resource_b + 0x94);
    if (view != 0) {
      context->selected_resource_view = view;
      goto selected;
    }
  }
  if (context->resource_a != 0) {
    view = *(void **)((uint8_t *)context->resource_a + 0x70);
    if (view != 0) context->selected_resource_view = view;
  }
selected:
  set_character_resource_file_mode(0);
  if (create_light_owner) {
    context->owner_out = initialize_character_light_transform((CharacterLightSourceContext *)context);
  }
  return context;
}
