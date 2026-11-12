float get_value(float *coefficients, float t)
{
    return coefficients[0]*t*t*t + coefficients[1]*t*t + coefficients[2]*t + coefficients[3];
}

float getValue(float *coefficients, float t)
{
    return coefficients[0]*t*t*t + coefficients[1]*t*t + coefficients[2]*t + coefficients[3];
}

typedef struct RadiusBox {
    unsigned char reserved_00[0x40];
    float min_x, min_y, min_z, min_w;
    float max_x, max_y, max_z, max_w;
} RadiusBox;

float GetRadius(RadiusBox *box)
{
    float x = box->max_x - box->min_x;
    float z = box->max_z - box->min_z;
    return x < z ? x : z;
}
