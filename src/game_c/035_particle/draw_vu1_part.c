#include "035_particle.h"

void draw_vu1_part(VuPart *part, int id)
{
    if (!(gGameMode & 2) || part->mode) {
        particle_matrix_send(part, id);
        send_myself_vu1(part, id);
    }
}
