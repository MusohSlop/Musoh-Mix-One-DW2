#include "368_kprintf.h"

extern void printfloat(double);

/* digits are built backwards in buf; a "%0N" field width points pad at N '0's before them */
#define PUTS(p)                     \
    if (pad && pad < p)             \
        p = pad;                    \
    while (*p)                      \
        _putchar(*p++)

int _printf(const char *fmt, va_list ap)
{
    char buf[32];
    char *p, *pad, *q;
    unsigned long v;
    long sv;
    int size, n;
    char c;
    float f;

    while (*fmt) {
        c = *fmt;
        pad = 0;
        size = 0;
        if (c == '%') {
            for (;;) {
                fmt++;
                switch (*fmt) {
                case '0':
                    n = fmt[1] - '0';
                    if ((unsigned char)n < 10) {
                        int digit = fmt[2] - '0';
                        if ((unsigned int)digit < 10) {
                            n = n * 10 + digit;
                            fmt += 2;
                            if (n > 31)
                                n = 31;
                        } else
                            fmt++;
                        pad = &buf[31 - n];
                        for (q = pad; n > 0; n--)
                            *q++ = '0';
                    }
                    continue;
                case 'l':
                    size = 'l';
                    continue;
                case 'h':
                    size = 'h';
                    continue;
                case 'o':
                    if (size == 'l')
                        v = va_arg(ap, unsigned long);
                    else if (size == 'h')
                        v = va_arg(ap, unsigned short);
                    else
                        v = va_arg(ap, unsigned int);
                    p = &buf[31];
                    *p = 0;
                    if (v == 0)
                        *--p = '0';
                    else {
                        while (v) {
                            *--p = (v & 7) + '0';
                            v >>= 3;
                        }
                    }
                    PUTS(p);
                    break;
                case 'x':
                    if (size == 'l')
                        v = va_arg(ap, unsigned long);
                    else if (size == 'h')
                        v = va_arg(ap, unsigned short);
                    else
                        v = va_arg(ap, unsigned int);
                    p = &buf[31];
                    *p = 0;
                    if (v == 0)
                        *--p = '0';
                    else {
                        while (v) {
                            *--p = (v & 0xf) >= 10 ? (v & 0xf) + 'a' - 10 : (v & 0xf) + '0';
                            v >>= 4;
                        }
                    }
                    PUTS(p);
                    break;
                case 'd':
                    if (size == 'l')
                        sv = va_arg(ap, long);
                    else if (size == 'h')
                        sv = va_arg(ap, short);
                    else
                        sv = va_arg(ap, int);
                    p = &buf[31];
                    *p = 0;
                    if (sv == 0)
                        *--p = '0';
                    else {
                        if (sv < 0) {
                            sv = -sv;
                            _putchar('-');
                        }
                        while (sv) {
                            *--p = sv % 10 + '0';
                            sv /= 10;
                        }
                    }
                    PUTS(p);
                    break;
                case 'u':
                    if (size == 'l')
                        v = va_arg(ap, unsigned long);
                    else if (size == 'h')
                        v = va_arg(ap, unsigned short);
                    else
                        v = va_arg(ap, unsigned int);
                    p = &buf[31];
                    *p = 0;
                    if (v == 0)
                        *--p = '0';
                    else {
                        while (v) {
                            *--p = v % 10 + '0';
                            v /= 10;
                        }
                    }
                    PUTS(p);
                    break;
                case 'e':
                case 'f':
                    f = va_arg(ap, float);
                    if (f != 0)
                        printfloat(f);
                    else
                        _putchar('0');
                    break;
                case 's':
                    p = va_arg(ap, char *);
                    if (*p == 0) {
                        _putchar('(');
                        _putchar('n');
                        _putchar('u');
                        _putchar('l');
                        _putchar('l');
                        _putchar(')');
                    } else
                        do
                            _putchar(*p++);
                        while (*p);
                    break;
                case 'c':
                    v = va_arg(ap, char);
                    _putchar(v);
                    break;
                }
                break;
            }
        } else
            _putchar(c);
        fmt++;
    }
}
