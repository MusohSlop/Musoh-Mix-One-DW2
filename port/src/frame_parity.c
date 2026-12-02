/* port/src/frame_parity.c: the frame parity word (include/frame_parity.h), which the PS2 keeps in the scratchpad at
   0x70003ffc; on the PC a variable, read and written by the game through DW2_FRAME_PARITY and read by the natives.

   One reader is a matched unit outside this repository (artifacts/sdk_assisted .../slot-B/check_hit_part_frame.c,
   the link's source for check_hit_part in every release): its definition here overrides it (pc_link.py weakens a
   game copy of a function the port defines), the same code reading the variable. */
typedef union __attribute__((aligned(16))) { float v[4]; } Vector;
typedef struct { float v[4][4]; } Matrix;
typedef struct { unsigned char prefix[128]; Matrix *matrix[2]; unsigned char tail[8]; } Part;
typedef struct { float endpoint[2][3]; float extra[2]; } Hit;
void sceVu0ApplyMatrix(float *, float (*)[4], float *);
int chk_column_plane(Vector *, Vector *, float, float);

int dw2_frame_parity;

/* check_hit_part (the weapon's two end points through the part's matrices of the previous and this frame, against a
   column at `position`): as the matched source, the word read where it read it */
int check_hit_part(Part *part, Hit *hit, Vector *position, float height)
{
    Vector point, plane[5];
    int frame;
    if (!hit)
        return 0;
    frame = *(volatile int *)&dw2_frame_parity;
    point.v[0] = hit->endpoint[0][0]; point.v[1] = hit->endpoint[0][1]; point.v[2] = hit->endpoint[0][2]; point.v[3] = 1.0f;
    sceVu0ApplyMatrix(plane[0].v, part->matrix[frame ^ 1]->v, point.v);
    __builtin_memcpy(&plane[4], &plane[0], 16);
    sceVu0ApplyMatrix(plane[1].v, part->matrix[*(volatile int *)&dw2_frame_parity]->v, point.v);
    frame = *(volatile int *)&dw2_frame_parity;
    point.v[0] = hit->endpoint[1][0]; point.v[1] = hit->endpoint[1][1]; point.v[2] = hit->endpoint[1][2];
    sceVu0ApplyMatrix(plane[2].v, part->matrix[frame ^ 1]->v, point.v);
    sceVu0ApplyMatrix(plane[3].v, part->matrix[*(volatile int *)&dw2_frame_parity]->v, point.v);
    __builtin_memcpy(&point, position, 16);
    point.v[1] -= height;
    return chk_column_plane(plane, &point, height, 50.0f);
}
