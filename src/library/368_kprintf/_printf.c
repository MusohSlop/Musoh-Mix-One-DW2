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
    char *p, *pad;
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
        next_spec:
                fmt++;
                switch (*fmt) {
                case '0': {
                    int first;
                    char digit;
                    first = fmt[1] - '0';
                    digit = fmt[2];
                    if ((unsigned char)first < 10) {
                        if ((unsigned int)(digit - '0') < 10) {
                            int tens = 10 * first - '0';
                            n = tens + digit;
                            fmt += 2;
                            if (n > 31)
                                n = 31;
                        } else {
                            n = first;
                            fmt++;
                        }
                        pad = &buf[31 - n];
                        if (n > 0) {
                            char *fill = pad;
                            do
                                *fill++ = '0';
                            while (--n > 0);
                        }
                    }
                    goto next_spec; }
                case 'l':
                    size = 'l';
                    goto next_spec;
                case 'h':
                    size = 'h';
                    goto next_spec;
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
                            unsigned long low = v & 0xf;
                            if (low >= 10)
                                *--p = low + 'a' - 10;
                            else
                                *--p = low + '0';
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
                    if (f == 0)
                        _putchar('0');
                    else
                        printfloat(f);
                    break;
                case 's': {
                    char *text = va_arg(ap, char *);
                    if (*text == 0) {
                        _putchar('(');
                        _putchar('n');
                        _putchar('u');
                        _putchar('l');
                        _putchar('l');
                        _putchar(')');
                    } else {
                        p = text;
                        do
                            _putchar(*p++);
                        while (*p);
                    }
                    break;
                }
                case 'c':
                    v = va_arg(ap, char);
                    _putchar(v);
                    break;
                }
        } else
            _putchar(c);
        fmt++;
    }
}
