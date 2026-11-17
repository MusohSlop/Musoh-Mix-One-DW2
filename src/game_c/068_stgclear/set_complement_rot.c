typedef float ReplayVector[4] __attribute__((aligned(16)));
typedef float ReplayMatrix[4][4] __attribute__((aligned(16)));

struct Replay {
    char pad[0x7ab0];
    ReplayMatrix matrix[54];
    ReplayVector rotation[54], position[54];
    ReplayMatrix lightMatrix[54];
    float scale[54];
    int state, x, y, time, has_player;
    int count[2];
    int replay_index[2][12], leaders[2][12], indices[2][12], ranks[2][12], opponent[2][12];
    int stars[6][12], code[4][12], direction[4][12];
};

extern struct Replay *cl0buf;
extern void g_IntMinMaxClip(int *, int, int);
extern void g_set_objMatrix(float [4][4], float *, float *, float [4][4], float);
extern float bf_obj_dir[8];

void set_complement_rot(int time)
{
    int group, i;

    g_IntMinMaxClip(&time, 1, 29);
    for (group = 0; group < 2; group++) {
        int index = group * 12;
        float t = time;

        i = 0;
        if (cl0buf->count[group] > 0) {
            int target_offset = group * (int)sizeof(cl0buf->direction[0]);
            int start_offset = (group + 2) * (int)sizeof(cl0buf->direction[0]);

            do {
                const unsigned char *directions = (const unsigned char *)&cl0buf->direction;
                float target = bf_obj_dir[*(const int *)(directions + target_offset)];
                float start = bf_obj_dir[*(const int *)(directions + start_offset)];
                float d = target - start;

                if (d < -3.1415927410125732f)
                    d += 6.2831854820251465f;
                if (d > 3.1415927410125732f)
                    d -= 6.2831854820251465f;
                d = start + d * t / 30.0f;
                if (d < -3.1415927410125732f)
                    d += 6.2831854820251465f;
                if (d > 3.1415927410125732f)
                    d -= 6.2831854820251465f;

                cl0buf->rotation[index][0] = 0;
                cl0buf->rotation[index][1] = d;
                cl0buf->rotation[index][2] = 0;
                cl0buf->rotation[index][3] = 1;
                g_set_objMatrix(cl0buf->matrix[index], cl0buf->rotation[index],
                                cl0buf->position[index], cl0buf->lightMatrix[index],
                                cl0buf->scale[index]);

                index++;
                target_offset += sizeof(int);
                start_offset += sizeof(int);
            } while (++i < cl0buf->count[group]);
        }
    }
}
