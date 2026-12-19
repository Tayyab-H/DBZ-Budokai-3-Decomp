#ifndef DBZ3_SCENE_RUNTIME_QUAD_DRAW_H
#define DBZ3_SCENE_RUNTIME_QUAD_DRAW_H

#include <stdint.h>

void emit_scene_runtime_resource_quad(const void *resource_header,
                                      int32_t selection,
                                      uint32_t translation_base,
                                      const float *position);

#endif
