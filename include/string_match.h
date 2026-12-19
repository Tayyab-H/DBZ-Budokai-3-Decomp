#ifndef DBZ3_STRING_MATCH_H
#define DBZ3_STRING_MATCH_H

/* Target entry 0x0013CAE0; compares strings backward with underscore stops. */
int strings_match_at_underscore_boundary(const char *left, const char *right);

#endif
