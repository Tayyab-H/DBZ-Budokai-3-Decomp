#include <stdint.h>
extern int strings_match_at_underscore_boundary(const char *, const char *);
void populate_object_resource_match_indices(void *object, uint32_t member_index, void *member_record)
{
    int16_t *matches;
    char *source;
    int i, j;
    int found;
    ((void **)((char *)object + 0x46c))[member_index] = member_record;
    matches = (int16_t *)((char *)object + member_index * 512 + 0x4b0);
    source = *(char **)((char *)object + 4);
    for (i = 0; i < *(int *)(source + 0x10); i++) {
        found = 0;
        j = 0;
        while (j < *(int *)((char *)member_record + 0x18) && !found) {
            found = strings_match_at_underscore_boundary(
                *(char **)(source + 0x1c) + i * 32,
                *(char **)((char *)member_record + 0x1c) + j * 32);
            j++;
        }
        matches[i] = found ? j - 1 : -1;
    }
}
