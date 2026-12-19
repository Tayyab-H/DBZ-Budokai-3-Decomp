#include <stdint.h>

extern void FUN_001a3610(int32_t controller_index);

typedef struct {
    unsigned char prefix[0x30];
    int32_t controller_index;
} VibrationTask;

void FUN_001d7280(const VibrationTask *task)
{
    FUN_001a3610(task->controller_index);
}
