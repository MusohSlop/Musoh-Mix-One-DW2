typedef float ReplayVector[4] __attribute__((aligned(16)));
typedef float ReplayMatrix[4][4] __attribute__((aligned(16)));

typedef struct {
    int current[2][12];
    int previous[2][12];
} ReplayFacingRows;

struct Replay {
    char pad[0x7ab0];
    ReplayMatrix matrix[54];
    ReplayVector rotation[54], position[54];
    ReplayMatrix lightMatrix[54];
    float scale[54];
    int state, x, y, time, has_player;
    int count[2];
    int replay_index[2][12], leaders[2][12], indices[2][12], ranks[2][12], opponent[2][12];
    int stars[6][12], code[4][12];
    ReplayFacingRows direction;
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
        struct Replay *view = cl0buf;
        int index = group * 12;
        float t = time;

        i = 0;
        if (view->count[group] > 0) {
            int target_offset = group * (int)sizeof(view->direction.current[0]);
            int start_offset = (group + 2) * (int)sizeof(view->direction.current[0]);

            do {
                const unsigned char *directions = (const unsigned char *)&view->direction;
                int target_facing = *(const int *)(directions + target_offset);
                int start_facing = *(const int *)(directions + start_offset);
                float target = bf_obj_dir[target_facing];
                float start = bf_obj_dir[start_facing];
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

                {
                    ReplayVector *rotation = &view->rotation[index];
                    (*rotation)[0] = 0;
                    (*rotation)[2] = 0;
                    (*rotation)[3] = 1;
                    (*rotation)[1] = d;
                    g_set_objMatrix(view->matrix[index], *rotation,
                                    view->position[index], view->lightMatrix[index],
                                    view->scale[index]);
                }
                view = cl0buf;

                index++;
                target_offset += sizeof(int);
                start_offset += sizeof(int);
            } while (++i < view->count[group]);
        }
    }
}
