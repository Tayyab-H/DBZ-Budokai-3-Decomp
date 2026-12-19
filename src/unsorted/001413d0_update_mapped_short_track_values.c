#include <stdint.h>
typedef struct { int16_t key; int16_t pad; } Key;
typedef struct { uint8_t pad[8]; volatile int32_t count; Key keys[1]; } Motion;
int32_t find_signed16_motion_key(Motion *track, float frame);

void update_mapped_short_track_values(const void *context, uint32_t selector, float frame)
{
  uint32_t ctx = (uintptr_t) context;
  uint32_t low = selector & 0xffff;
  int index = (((int32_t) selector) >> 16) - 1;
  int16_t *mapping = (int16_t *) ((ctx + ((uint32_t)index << 9)) + 0x44);
  uint32_t resource = *((uint32_t *) ctx);
  uint32_t mapped = *((uint32_t *) ((((uint32_t)index << 2) + ctx) + 4));
  int i;
  for (i = 0; i < (*((int *) (resource + 4))); ++i)
  {
    int element = mapping[i];
    if (element >= 0)
    {
      uint32_t addr = ((0, (uint32_t (*)[4]) ((long long) (*((uint32_t *) (mapped + 0x14))))))[low][3];
      uint32_t base = *((uint32_t *) (addr + (element * 4)));
      int key = find_signed16_motion_key((Motion *)(uintptr_t)base, frame);
      *((int32_t *) ((((uint32_t)i << 3) + resource) + 8)) = *(const int16_t *)(uintptr_t)(((uint32_t)key << 2) + base + 0xeu);
    }
  }

}
