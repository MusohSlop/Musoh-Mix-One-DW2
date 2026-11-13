extern float Fscene_base_ang;
extern void GetViewRot(float *rotation);

void calcOffsetFScene(float *x, float *y)
{
    float rotation[4];
    float delta;

    GetViewRot(rotation);
    delta = Fscene_base_ang - rotation[0];
    *y = delta * 1024.0f * 0.31830987334251404f;
    delta = rotation[1] + 3.1415927410125732f;
    *x = delta * 1024.0f * 0.15915493667125702f;
}
