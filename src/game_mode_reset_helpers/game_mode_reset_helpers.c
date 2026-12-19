#include <stdint.h>

#include "game_mode_reset_helpers.h"
#include "scene_effect_context_update.h"


/* These wrappers clear runtime state slots; names retain addresses where field meanings are unknown. */
void clear_mode_runtime_word_00470950(void) { g_mode_reset_word_00470950 = 0; }
void clear_mode_runtime_word_0047094c(void) { g_mode_reset_word_0047094c = 0; }
void clear_mode_runtime_word_00470908(void) { g_mode_reset_word_00470908 = 0; }
void clear_mode_runtime_word_004707d4(void) { g_mode_reset_word_004707d4 = 0; }

void clear_mode_runtime_word_004707d8_and_byte_004b4b62(void);


void clear_mode_runtime_word_004707dc(void) { g_mode_reset_word_004707dc = 0; }

void set_mode_runtime_word_0047010c_minus_one_and_clear_0047090c(void)
{
    g_mode_reset_word_0047090c = 0;
    g_mode_reset_word_0047010c = 0xffffffffu;
}

void clear_mode_runtime_word_00470984(void) { g_mode_reset_word_00470984 = 0; }
void empty_mode_runtime_hook_003107c0(void) { }

void initialize_mode_runtime_and_clear_word_0047095c(void)
{
    g_mode_reset_word_0047095c = 0;
    reset_additional_mode_runtime_state();
}

void clear_mode_runtime_word_004708bc(void) { g_mode_reset_word_004708bc = 0; }
void clear_mode_runtime_word_004708b4(void) { g_mode_reset_word_004708b4 = 0; }
void clear_mode_runtime_word_004708a4(void) { g_mode_reset_word_004708a4 = 0; }
void clear_mode_runtime_word_00470910(void) { g_mode_reset_word_00470910 = 0; }
void clear_mode_runtime_word_00470998(void) { g_mode_reset_word_00470998 = 0; }
void clear_mode_runtime_word_00470934(void) { g_mode_reset_word_00470934 = 0; }
void clear_mode_runtime_word_00470914(void) { g_mode_reset_word_00470914 = 0; }
void clear_mode_runtime_word_0047093c(void) { g_mode_reset_word_0047093c = 0; }

void clear_mode_runtime_pair_and_scene_task(void)
{
    g_mode_reset_word_00470900 = 0;
    g_mode_reset_word_00470904 = 0;
    clear_mode_runtime_word_00470820();
    clear_scene_runtime_mode_task();
}

void clear_mode_runtime_word_00470820(void) { g_mode_reset_word_00470820 = 0; }

void clear_mode_runtime_pair_00470824_00470828(void)
{
    g_mode_reset_word_00470824 = 0;
    g_mode_reset_word_00470828 = 0;
}

void clear_mode_runtime_word_00470944(void) { g_mode_reset_word_00470944 = 0; }

void clear_mode_runtime_pair_0047097c_00470980(void)
{
    g_mode_reset_word_0047097c = 0;
    g_mode_reset_word_00470980 = 0;
}

void clear_mode_runtime_word_0047081c(void) { g_mode_reset_word_0047081c = 0; }
void clear_mode_runtime_word_00470940(void) { g_mode_reset_word_00470940 = 0; }
void clear_mode_runtime_word_0047099c(void) { g_mode_reset_word_0047099c = 0; }

void reset_additional_mode_runtime_state(void)
{
    g_mode_reset_word_00470810 = 0;
    clear_mode_runtime_word_0047081c();
    clear_mode_runtime_word_00470940();
    clear_mode_runtime_word_0047099c();
}
