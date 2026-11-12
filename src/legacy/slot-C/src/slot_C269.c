int CheckPosInBox(float *bounds, float *position)
{
    int i;
    bounds += 12;
    for (i = 0; i < 3; i++, bounds++, position++) {
        if (bounds[-4] > *position || *bounds < *position)
            return 0;
    }
    return 1;
}
