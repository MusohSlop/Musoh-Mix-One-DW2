int _xuspr(unsigned char **out, unsigned long long value)
{
    int n;
    unsigned int character;

    if (value < 16) {
        if (value < 10) {
            character = (int)value + 0x824f;
            *(*out)++ = character >> 8;
            *(*out)++ = character;
        } else {
            character = (int)value + 0x8260;
            *(*out)++ = character >> 8;
            *(*out)++ = character;
        }
        return 2;
    }
    n = _xuspr(out, value >> 4);
    _xuspr(out, value & 15);
    return n + 2;
}
