#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the line at 0xeb8 on x86-64 (EnidingInit's view there; the kingdom at 0xec8, include/053_ending.h) */
typedef struct {unsigned char pad[__SIZEOF_POINTER__ == 8 ? 3768 : 3720];int line,page;unsigned char pad2[8];int kingdom;} Ending;
#else
typedef struct {unsigned char pad[3720];int line,page;unsigned char pad2[8];int kingdom;} Ending;
#endif
extern Ending *ecp;
extern unsigned int pline[3][8][2];
void EcArgControl(int tick) {
    int line=tick/28;
    if(line<51) {
        ecp->line=line;
        if(line>=pline[ecp->kingdom][0][1] && line<pline[ecp->kingdom][1][1])ecp->page=0;
        else if(line<pline[ecp->kingdom][2][1])ecp->page=1;
        else if(line<pline[ecp->kingdom][3][1])ecp->page=2;
        else if(line<pline[ecp->kingdom][4][1])ecp->page=3;
        else if(line<pline[ecp->kingdom][5][1])ecp->page=4;
        else if(line<pline[ecp->kingdom][6][1])ecp->page=5;
        else if(line<pline[ecp->kingdom][7][1])ecp->page=6;
        else ecp->page=7;
    } else {ecp->line=51;ecp->page=8;}
}
