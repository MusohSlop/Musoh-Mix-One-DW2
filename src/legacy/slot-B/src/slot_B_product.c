int GetOuterProductValue(int *a, int *b, int *c)
{
    return (a[0]*b[1] + b[0]*c[1] + c[0]*a[1])
         - (a[0]*c[1] + b[0]*a[1] + c[0]*b[1]);
}
