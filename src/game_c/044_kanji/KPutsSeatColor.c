#include "044_kanji.h"

void KPutsSeatColor(unsigned int seat, int color)
{
    u64 *packet, rgb, rgb_alpha;
    int i;

    if (seat < 4 && kc.seat[seat].used) {
        packet = (u64 *)SeatspSelect(1, seat) + 4;
        kc.seat[seat].color = color;
        rgb = (u64)seat_rgb[color].r | (u64)seat_rgb[color].g << 8 | (u64)seat_rgb[color].b << 16 | 0x100000000ULL;
        rgb_alpha = rgb | 0x30000000;
        for (i = 0; i < 3; i++, packet += 14) {
            switch (i) {
            case 0:
                packet[1] = rgb;
                packet[3] = rgb;
                packet[5] = rgb_alpha;
                packet[7] = rgb_alpha;
                break;
            case 1:
                packet[1] = rgb_alpha;
                packet[3] = rgb_alpha;
                packet[5] = rgb_alpha;
                packet[7] = rgb_alpha;
                break;
            case 2:
                packet[1] = rgb_alpha;
                packet[3] = rgb_alpha;
                packet[5] = rgb;
                packet[7] = rgb;
                break;
            }
        }
    }
}
