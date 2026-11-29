#include "newlib.h"
#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: the variable arguments are the host compiler's (4 bytes each on the stack, 8 for a 64-bit one), not the
   EE's 8-byte slots that newlib.h's va_start and va_arg walk. */
#undef va_start
#undef va_arg
#undef va_end
#define va_list __builtin_va_list
#define va_start(ap,last) __builtin_va_start(ap,last)
#define va_arg(ap,T) __builtin_va_arg(ap,T)
#define va_end(ap) __builtin_va_end(ap)
#endif

extern unsigned char _ctype_[];
extern void write_char(int, int);
extern void write_pre_space(int, int, int, int);
extern int sprintf(char *, const char *, ...);

static __inline__ int upper(int c)
{
    return ((_ctype_ + 1)[c] & 2) ? c - 32 : c;
}

static __inline__ int make_buff_from_num(char *buf, int used,
                                       unsigned long long number, unsigned long long radix)
{
    int count = 0;

    do {
        int digit = number % radix;
        number /= radix;
        if (digit >= 10)
            digit += 55;
        else
            digit += '0';
        *buf-- = digit;
        used++;
        count++;
    } while (used < 128 && number);
    return count;
}

static __inline__ void write_buff_double(char *p, int length, int channel,
                                        int flags, int precision)
{
    if (flags & 0x100) {
        length--;
        p++;
    }
    do {
        write_char(*p, channel);
        p++;
        length--;
    } while (*p != '.' && *p);
    if (precision > 0) {
        write_char(*p, channel);
        length--;
        p++;
        do {
            if (length > 0)
                write_char(*p, channel);
            else
                write_char('0', channel);
            length--;
            precision--;
            p++;
        } while (precision > 0);
    }
}

void dprint(const char *format, ...)
{
    char buffer[128];
    int width = 0, precision = -1, flags = 0, state = 0, channel = 2;
    int length = 0;
    signed char c;
    va_list args;

    va_start(args, format);
    buffer[127] = 0;
    while ((c = *format++)) {
        if (state == 1) {
            int code = upper(c);

            if ((_ctype_ + 1)[code] & 4) {
                if (precision != -1) {
                    int digit = 10 * precision - '0';
                    digit += c;
                    precision = digit;
                } else {
                    int digit = 10 * width - '0';
                    digit += c;
                    width = digit;
                }
                continue;
            }
            if (code == '.') {
                precision = 0;
                continue;
            }
            if (code == 'L') {
                flags |= 16;
                continue;
            }
            if (code == 'D' || code == 'X') {
                long value;
                int base;
                unsigned long long magnitude;

                if (flags & 16)
                    value = va_arg(args, long);
                else
                    value = va_arg(args, int);
                base = 10;
                if (code == 'X') {
                    base = 16;
                    flags |= 0x1000;
                }
                if (value < 0) {
                    magnitude = (unsigned long long)value * -1ULL;
                    flags |= 0x100;
                } else {
                    magnitude = (unsigned long long)value;
                }
                length = make_buff_from_num(buffer + 126, 1, magnitude, base);
            } else if (code == 'F') {
                double value = va_arg(args, double);

                buffer[0] = 0;
                length = sprintf(buffer, "%f\n", value);
                flags = value < 0 ? flags | 0x100 : flags;
                flags |= 0x400;
            } else if (code == 'S') {
                char *p = va_arg(args, char *);

                while (*p)
                    write_char(*p++, channel);
            } else if (code == 'Z') {
                channel = width > 2 ? channel : width;
            } else if (code == '%') {
                write_char('%', channel);
            }
            if (length) {
                write_pre_space(width, length, channel, flags);
                if (flags & 0x400) {
                    int decimals = precision;

                    if (decimals <= -1)
                        decimals = 6;
                    write_buff_double(buffer, length, channel, flags, decimals);
                } else {
                    int n = length;
                    char *p = &buffer[127 - length];
                    while (n > 0) {
                        n--;
                        write_char(*p, channel);
                        p++;
                    }
                }
            }
            state = 0;
            precision = -1;
        } else if (state == 0) {
            if (c == '%') {
                length = 0;
                flags = 0;
                state = 1;
                width = 0;
                precision = -1;
            } else {
                write_char(c, channel);
            }
        }
    }
    va_end(args);
}
