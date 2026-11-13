typedef struct MojiSprite {
    unsigned char pad0[0x18];
    short u0, v0;
    unsigned char pad1c[4];
    short x0, y0;
    int z0;
    short u1, v1;
    unsigned char pad2c[4];
    short x1, y1;
    int z1;
} MojiSprite;

extern int Sp_cnt, Now_x, Now_y, Cbp;
extern int Wides[];

static __inline__ int get_char_index(int c, int font)
{
    int spc[11] = {'\'', '"', '#', ':', '%', '/', '.', ',', '!', '?', '-'};
    unsigned int no = c - '0';

    if (no >= 10) {
        if ((unsigned)(c - 'a') < 26) {
            no = c - 'a' + 11;
        } else if ((unsigned)(c - 'A') < 26) {
            no = c - 'A' + 11;
        } else {
            no = 10;
            if (font != 0) {
                for (no = 0; no < 11 && spc[no] != c; no++)
                    ;
                if (no == 11)
                    no = 10;
                else
                    no += 37;
            }
        }
    }
    return no;
}

void write_char(int c, int font)
{
    int ofs[3][2] = {{0, 0}, {0, 0}, {0x200, 0xa0}};
    int div[3] = {0x100, 0x100, 0x100};

    if (c == 10) {
        Now_x = 0;
        Now_y += Wides[font] / 2;
        return;
    }
    if (Sp_cnt < 200) {
        MojiSprite *s = (MojiSprite *)(Cbp + (Sp_cnt * 64 + 16));
        int x;

        c = get_char_index(c, font);
        x = Now_x;
        if (c == 10) {
            int w = Wides[font];
            Now_x = x + w;
            if (640 - Wides[0] < Now_x) {
                Now_x = 0;
                Now_y += w / 2;
            }
        } else {
            int px = x + 1744;
            int w = Wides[font];
            int y = Now_y;
            int py = y + 1948;
            int n = c * w;
            int u, v;
            s->z1 = 0xffff;
            s->z0 = 0xffff;
            s->y0 = py * 16;
            s->x1 = (px + w) * 16;
            s->y1 = (py + w / 2) * 16;
            s->x0 = px * 16;
            Sp_cnt++;
            Now_x = x + Wides[font];
            u = n % div[font] + ofs[font][0];
            s->u0 = u * 16;
            s->u1 = (u + w) * 16;
            v = n / div[font] * w + ofs[font][1];
            s->v0 = v * 16;
            s->v1 = (v + w) * 16;
            if (640 - Wides[0] < Now_x) {
                Now_x = 0;
                Now_y = y + Wides[font] / 2;
            }
        }
    }
}
