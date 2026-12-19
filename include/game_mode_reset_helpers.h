#ifndef DBZ3_GAME_MODE_RESET_HELPERS_H
#define DBZ3_GAME_MODE_RESET_HELPERS_H

#include <stdint.h>

extern volatile uint32_t g_mode_reset_word_0047010c;
extern volatile uint32_t g_mode_reset_word_004707d4;
extern volatile uint32_t g_mode_reset_word_004707d8;
extern volatile uint32_t g_mode_reset_word_004707dc;
extern volatile uint32_t g_mode_reset_word_00470810;
extern volatile uint32_t g_mode_reset_word_0047081c;
extern volatile uint32_t g_mode_reset_word_00470820;
extern volatile uint32_t g_mode_reset_word_00470824;
extern volatile uint32_t g_mode_reset_word_00470828;
extern volatile uint32_t g_mode_reset_word_004708a4;
extern volatile uint32_t g_mode_reset_word_004708b4;
extern volatile uint32_t g_mode_reset_word_004708bc;
extern volatile uint32_t g_mode_reset_word_00470900;
extern volatile uint32_t g_mode_reset_word_00470904;
extern volatile uint32_t g_mode_reset_word_00470908;
extern volatile uint32_t g_mode_reset_word_0047090c;
extern volatile uint32_t g_mode_reset_word_00470910;
extern volatile uint32_t g_mode_reset_word_00470914;
extern volatile uint32_t g_mode_reset_word_00470934;
extern volatile uint32_t g_mode_reset_word_0047093c;
extern volatile uint32_t g_mode_reset_word_00470940;
extern volatile uint32_t g_mode_reset_word_00470944;
extern volatile uint32_t g_mode_reset_word_0047094c;
extern volatile uint32_t g_mode_reset_word_00470950;
extern volatile uint32_t g_mode_reset_word_0047095c;
extern volatile uint32_t g_mode_reset_word_0047097c;
extern volatile uint32_t g_mode_reset_word_00470980;
extern volatile uint32_t g_mode_reset_word_00470984;
extern volatile uint32_t g_mode_reset_word_00470998;
extern volatile uint32_t g_mode_reset_word_0047099c;
extern volatile uint8_t g_mode_reset_byte_004b4b62;

void clear_mode_runtime_word_00470950(void);
void clear_mode_runtime_word_0047094c(void);
void clear_mode_runtime_word_00470908(void);
void clear_mode_runtime_word_004707d4(void);
void clear_mode_runtime_word_004707d8_and_byte_004b4b62(void);
void clear_mode_runtime_word_004707dc(void);
void set_mode_runtime_word_0047010c_minus_one_and_clear_0047090c(void);
void clear_mode_runtime_word_00470984(void);
void empty_mode_runtime_hook_003107c0(void);
void initialize_mode_runtime_and_clear_word_0047095c(void);
void clear_mode_runtime_word_004708bc(void);
void clear_mode_runtime_word_004708b4(void);
void clear_mode_runtime_word_004708a4(void);
void clear_mode_runtime_word_00470910(void);
void clear_mode_runtime_word_00470998(void);
void clear_mode_runtime_word_00470934(void);
void clear_mode_runtime_word_00470914(void);
void clear_mode_runtime_word_0047093c(void);
void clear_mode_runtime_pair_and_scene_task(void);
void reset_additional_mode_runtime_state(void);
void clear_mode_runtime_word_0047081c(void);
void clear_mode_runtime_word_00470940(void);
void clear_mode_runtime_word_0047099c(void);
void clear_mode_runtime_word_00470820(void);
void clear_mode_runtime_pair_00470824_00470828(void);
void clear_mode_runtime_word_00470944(void);
void clear_mode_runtime_pair_0047097c_00470980(void);

#endif
