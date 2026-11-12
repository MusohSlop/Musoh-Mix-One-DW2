void g_GetZeroMatrix__FG7CMatrix(float matrix[4][4]) {
    int i,j;
    for (i=0;i<4;i++)
        for (j=0;j<4;j++) matrix[i][j]=0.0f;
}
int g_CheckClip__FPf(float *v) {
    if (v[0]>=v[3]) return 1;
    if (v[0]<=-v[3]) return 1;
    if (v[1]>=v[3]) return 1;
    if (v[1]<=-v[3]) return 1;
    if (v[2]>=v[3]) return 1;
    if (v[2]<=-v[3]) return 1;
    return 0;
}
