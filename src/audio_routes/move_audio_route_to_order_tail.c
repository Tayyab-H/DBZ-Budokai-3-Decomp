typedef signed char s8;
extern s8 * volatile D_00470218;
extern s8 * volatile D_00470214;
extern volatile int D_0047021C;
void move_audio_route_to_order_tail(int route_index)
{
    int position;
    s8 *order;
    int count;
    if (D_00470218[route_index] != 0) {
        order = D_00470214;
        count = D_0047021C;
        if (route_index != (count + order)[-1]) {
            position = 0;
            while (D_00470214[position] != route_index) ++position;
            while (position < D_0047021C - 1) {
                s8 value;
                s8 *source = D_00470214;
                value = (position + source)[1];
                D_00470214[position] = value;
                ++position;
            }
            order = D_00470214;
            count = D_0047021C;
            (count + order)[-1] = route_index;
        }
    }
}
