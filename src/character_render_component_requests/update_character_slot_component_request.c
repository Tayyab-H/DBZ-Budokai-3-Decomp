#include <stdint.h>
extern void FUN_0012c360(void *);
extern void *FUN_001a50f0(void *, int32_t);
extern void release_file_request(void *, int);
void update_character_slot_component_request(void *character_state, int32_t slot_index)
{
    struct Request { uint8_t pad[0x40]; void *work; } *request;
    uint8_t *slot;
    int32_t index;
    uint8_t *cursor;
    slot = (uint8_t *)character_state + slot_index * 0x1c + 0x1df8;
    if (*(int32_t *)(slot + 0x18) == 0) {
        request = *(void **)(slot + 0x14);
        if (request != 0) {
            *(void **)(slot + 0x14) = request->work;
            *(void **)slot = *(void **)((uint8_t *)request->work + 0x50);
            FUN_0012c360(*(void **)slot);
            *(void **)(slot + 4) = FUN_001a50f0(*(void **)slot, 0);
            if (*(void **)(slot + 4) != 0) {
                FUN_0012c360(*(void **)(slot + 4));
            }
            for (index = 0, cursor = slot; index < 3; index++, cursor += 4) {
                *(void **)(cursor + 8) = FUN_001a50f0(*(void **)slot, index + 1);
                if (*(void **)(cursor + 8) != 0) {
                    FUN_0012c360(*(void **)(cursor + 8));
                }
            }
            request->work = 0;
            release_file_request(request, 0);
            *(int32_t *)(slot + 0x18) = 1;
        }
    }
}
