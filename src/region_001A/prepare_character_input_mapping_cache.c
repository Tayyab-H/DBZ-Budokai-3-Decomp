#include "common.h"

typedef struct {
    u8 reserved[0x44];
    volatile s16 device_index;
    u8 cache_alignment[2];
    volatile s32 cached_mapping[4];
} CharacterInputMappingCache;

/* Views anchored at each signed mapping word in the controller records. */
typedef struct {
    s32 mapping;
    u8 next_record[0xB4];
} ControllerMappingWordView;

extern ControllerMappingWordView D_00493018[];
extern ControllerMappingWordView D_0049301C[];
extern ControllerMappingWordView D_00493020[];
extern ControllerMappingWordView D_00493024[];

void prepare_character_input_mapping_cache(CharacterInputMappingCache *input)
{
    s32 mapped;
    s32 cached;

    if (input->device_index < 0) {
        return;
    }

    input->cached_mapping[0] = (-2147483647 - 1);
    input->cached_mapping[1] = (-2147483647 - 1);
    input->cached_mapping[2] = (-2147483647 - 1);
    input->cached_mapping[3] = (-2147483647 - 1);

    mapped = D_00493024[input->device_index].mapping;
    if (mapped <= 0) {
        cached = input->cached_mapping[0];
        input->cached_mapping[0] = mapped < cached ? cached : mapped;
    } else {
        input->cached_mapping[0] = mapped;
    }

    mapped = D_00493018[input->device_index].mapping;
    if (mapped <= 0) {
        cached = input->cached_mapping[1];
        input->cached_mapping[1] = mapped < cached ? cached : mapped;
    } else {
        input->cached_mapping[1] = mapped;
    }

    mapped = D_00493020[input->device_index].mapping;
    if (mapped <= 0) {
        cached = input->cached_mapping[2];
        input->cached_mapping[2] = mapped < cached ? cached : mapped;
    } else {
        input->cached_mapping[2] = mapped;
    }

    mapped = D_0049301C[input->device_index].mapping;
    if (mapped <= 0) {
        cached = input->cached_mapping[3];
        input->cached_mapping[3] = mapped < cached ? cached : mapped;
    } else {
        input->cached_mapping[3] = mapped;
    }
}
