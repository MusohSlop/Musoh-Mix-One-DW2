void g_IntMinMaxClip(int *value, int minimum, int maximum) {
    if (*value > maximum) *value = maximum;
    if (*value < minimum) *value = minimum;
}
