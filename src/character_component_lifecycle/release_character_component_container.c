#include "m2c_prelude.h"

void release_character_cloth_component_allocation(void *);
void release_character_component_allocation(void *);
void release_character_file_resource_record(void *);
void release_pool_block(void *);

typedef struct CharacterComponentContainer {
    void *components[8];
    void *files[2];
    void *cloth[1];
    s8 component_count;
    s8 file_count;
    s8 cloth_count;
} CharacterComponentContainer;

void release_character_component_container(CharacterComponentContainer *arg0)
{
    s32 i;
    if (arg0 != 0) {
        for (i = 0; i < arg0->cloth_count; i++) {
            release_character_cloth_component_allocation(arg0->cloth[i]);
        }
        for (i = 0; i < arg0->file_count; i++) {
            release_character_file_resource_record(arg0->files[i]);
        }
        for (i = 0; i < arg0->component_count; i++) {
            release_character_component_allocation(arg0->components[i]);
        }
        release_pool_block(arg0);
    }
}
