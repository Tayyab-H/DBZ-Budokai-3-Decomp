#include "m2c_prelude.h"

void FUN_0027e070(void);
void FUN_0027e120(u8 *);
void FUN_0030d190(void);
void FUN_0030d240(void *);
typedef struct CollectRenderNode CollectRenderNode;
void collect_render_node_graph(CollectRenderNode *, s32);
typedef struct FileRequest FileRequest;
void release_file_request(FileRequest *, s32);
void release_pool_block(u8 *);
typedef struct TaskRecord TaskRecord;
void retire_tcb_record(TaskRecord *);
extern void *D_00470990;

typedef struct {
    u8 *source;
    u8 *header;
    u8 *dialog[2];
    u8 *transition[2];
    u8 flags[4];
    CollectRenderNode *node;
    f32 opacity;
    f32 remaining;
} ArenaDialogState;

typedef struct {
    u8 reserved[0x30];
    ArenaDialogState *state;
} ArenaOwner;

typedef struct {
    FileRequest *source_request;
    FileRequest *header_request;
    TaskRecord *display;
    ArenaOwner *owner;
    TaskRecord *backdrop;
} ArenaResources;

void FUN_0030ae90(void)
{
    s32 j;
    ArenaDialogState **state_slot;
    ArenaDialogState *state;
    s32 i;
    ArenaResources *resources;
    u8 *entry2;
    u8 *entry;
    resources = D_00470990;
    if (resources == NULL)
        return;

    state_slot = &resources->owner->state;
    state = *state_slot;
    for (i = 0, entry = (u8 *)state; i < 2; ++i, entry += sizeof(void *)) {
        u8 *dialog = *(u8 **)(entry + 8);
        if (dialog)
            FUN_0027e120(dialog);
    }
    for (j = 0, entry2 = (u8 *)state; j < 2; ++j, entry2 += sizeof(void *)) {
        u8 *transition = *(u8 **)(entry2 + 0x10);
        if (transition)
            FUN_0030d240(transition);
    }
    if ((*state_slot)->node)
        collect_render_node_graph((*state_slot)->node, 1);
    if (state->source)
        release_pool_block(state->source);
    if (state->header)
        release_pool_block(state->header);
    release_pool_block((u8 *)state);
    if (resources->source_request)
        release_file_request(resources->source_request, 0);
    if (resources->header_request)
        release_file_request(resources->header_request, 0);
    if (resources->display)
        retire_tcb_record(resources->display);
    if (resources->backdrop)
        retire_tcb_record(resources->backdrop);
    retire_tcb_record((TaskRecord *)resources->owner);
    release_pool_block((u8 *)resources);
    D_00470990 = NULL;
    FUN_0027e070();
    FUN_0030d190();
}
