#include "m2c_prelude.h"

typedef struct Node Node;
typedef struct {
    s32 pad[12];
    Node *nodes;
    s32 pad34;
    s32 count;
} Root;

typedef struct {
    u8 reserved[0x34];
    Root *processing_root;
} DescriptorCallbackContext;

extern void FUN_00208f70(Root *root);

void FUN_002cdb70(DescriptorCallbackContext *context)
{
    FUN_00208f70(context->processing_root);
}
