#include "character_action_callbacks.h"
#include <stdint.h>
#include <string.h>

extern void FUN_001A8770(int32_t selector, const void *parameters);
extern void FUN_001ABD30(void *record);
extern void FUN_001B05E0(float first, float second, int32_t third);
extern void FUN_001C75D0(void *character, int32_t action);
extern void FUN_001D9900(void *character, int32_t mode, int32_t enabled);
extern void FUN_001F99C0(void);
extern void FUN_00218440(int32_t dispatch_index, const void *request_record);
extern void FUN_00226030(int32_t event_code, const void *event_record);

void prepare_character_pair_action_state(const uint32_t pair[2])
{
    uint32_t script_parameters[20];
    uint32_t request_record[12];
    int32_t event_record[4];
    uint8_t *character_a = (uint8_t *)(uintptr_t)pair[0];
    uint8_t *character_b = (uint8_t *)(uintptr_t)pair[1];

    FUN_001B05E0(0.55f, 0.015f, 0);
    FUN_001F99C0();
    *(uint32_t *)(character_a + 0xB70) = 0xEA;
    *(uint16_t *)(character_a + 0xCB4) = 1;
    *(uint16_t *)(character_a + 0xCB6) = 0;
    FUN_001C75D0(character_a, 0x0F);
    FUN_001C75D0(character_b, 0x1C);
    FUN_001ABD30(character_a + 0x1360);
    FUN_001ABD30(character_b + 0x1360);
    memset(script_parameters, 0, sizeof(script_parameters));
    script_parameters[8] = 0;
    script_parameters[9] = 0;
    FUN_001A8770(1, script_parameters);
    request_record[3] = 2;
    FUN_00218440(0x0C, request_record);
    event_record[0] = -1;
    event_record[1] = 0;
    FUN_00226030(0x2E, event_record);
    FUN_001D9900(character_a, 0x0D, 1);
}
