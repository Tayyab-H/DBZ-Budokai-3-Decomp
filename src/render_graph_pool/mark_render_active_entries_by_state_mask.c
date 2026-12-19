#include "render_graph_pool.h"

#include "render_node_graph.h"
#include "render_runtime_controls.h"
#include "render_state_stack.h"

extern RenderActiveListEntry *D_0058BB64[];
extern RenderActiveListEntry D_0058BB70;

void mark_render_active_entry(RenderActiveListEntry *entry, uint32_t request_prepare);

void mark_render_active_entries_by_state_mask(uint32_t entry_mask, uint32_t state_mask, int32_t selection_mode, uint32_t request_prepare)
{
  RenderActiveListEntry *entry = D_0058BB64[0];
  switch (selection_mode)
  {
  case 0:
    while (entry != &D_0058BB70)
    {
      if ((entry->argument_04 & entry_mask) && (entry->argument_08 & state_mask))
        mark_render_active_entry(entry, request_prepare);
      entry = (RenderActiveListEntry *) ((uintptr_t) entry->next_14_address);
    }
    break;
  case 1:
    while (entry != &D_0058BB70)
    {
      if ((entry->argument_04 & entry_mask) && (entry->argument_08 == (entry->argument_08 & state_mask)))
        mark_render_active_entry(entry, request_prepare);
      entry = (RenderActiveListEntry *) ((uintptr_t) entry->next_14_address);
    }
    break;
  }
}
