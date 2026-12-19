#include <stdint.h>

extern void FUN_0020da10(int32_t slot_index);

typedef struct {
    unsigned char prefix[0x20];
    int32_t slot_index;
} TransformTask;

void FUN_00212560(const TransformTask *task)
{
    FUN_0020da10(task->slot_index);
}
