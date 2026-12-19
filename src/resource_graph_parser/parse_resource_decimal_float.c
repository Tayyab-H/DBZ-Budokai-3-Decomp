#include "resource_graph_parser.h"
#include <stdint.h>

extern float D_0044FB70[];

float parse_resource_decimal_float(const char *text, const char **end_position)
{
    const int8_t *cursor = (const int8_t *)text;
    int8_t current = *cursor;
    int8_t fractional_index = 0;
    float value = 0.0f;
    if (((current < '0') || (current > '9')) && current != '.') {
        if (end_position != 0) *end_position = (const char *)cursor;
        return -1.0f;
    }
    for (;;) {
        if (current == '.') {
            if (fractional_index != 0) break;
            fractional_index++;
        } else {
            if (current < '0' || current > '9') break;
            if (fractional_index == 0) {
                value = value * 10.0f + (float)(current - '0');
            } else {
                value += (float)(current - '0') * D_0044FB70[fractional_index];
                fractional_index++;
            }
        }
        ++cursor;
        current = *cursor;
    }
    if (end_position != 0) *end_position = (const char *)cursor;
    return value;
}
