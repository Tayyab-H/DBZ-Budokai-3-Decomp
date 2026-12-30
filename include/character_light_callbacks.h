#ifndef DBZ3_CHARACTER_LIGHT_CALLBACKS_H
#define DBZ3_CHARACTER_LIGHT_CALLBACKS_H

#include "character_light_transform.h"

typedef struct CharacterLightCallbackConfig {
    uint32_t unknown_00[4];
    uint32_t vector_words[4]; /* +0x10; consumed by initialization modes 0-5 */
    uint32_t unknown_20;
} CharacterLightCallbackConfig;

void character_light_init_mode_0(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);
void character_light_init_mode_1(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);
void character_light_init_mode_2(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);
void character_light_init_mode_3(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);
void character_light_init_mode_4(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);
void character_light_init_mode_5(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);
void character_light_update_mode_5(CharacterLightTransformOwner *owner,
                                   const CharacterLightCallbackConfig *config);
void character_light_update_mode_0(CharacterLightTransformOwner *owner);
void character_light_update_mode_1(CharacterLightTransformOwner *owner);
void character_light_update_mode_2(CharacterLightTransformOwner *owner);
void character_light_update_mode_3(CharacterLightTransformOwner *owner);
void character_light_update_mode_4(CharacterLightTransformOwner *owner);
int32_t read_character_light_mode_entry(
    const CharacterLightSourceContext *source);
void dispatch_character_light_initializer(
    CharacterLightTransformOwner *owner,
    const CharacterLightCallbackConfig *config);
void set_character_light_selector(CharacterLightTransformOwner *owner,
                                  int32_t selector);
void dispatch_character_light_update(CharacterLightTransformOwner *owner);

#endif
