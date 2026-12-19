#include "m2c_prelude.h"

typedef struct FileCategory {
    u32 flags;
    u32 field04;
    char active_path[0x3a];
    char configured_path[0x3a];
} FileCategory;

extern FileCategory *D_00470794;
int strncmp_00127e88(const char *, const char *, int);

int query_file_category_path_state(int category_index, const char *path)
{
    FileCategory *category = &D_00470794[category_index];
    if (path == 0) {
        path = category->configured_path;
    }
    if (strncmp_00127e88(category->active_path, path, 0x39) != 0) {
        return -2;
    } else {
        return -(s32)((category->flags & 2) != 0);
    }
}
