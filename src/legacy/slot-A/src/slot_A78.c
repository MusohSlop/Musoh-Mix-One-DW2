struct Color {unsigned char r,g,b,a;};
struct Effect {char pad[96];unsigned char flags[4];int counters[4],tick;struct Color color,fade;int scale,count,kind;float noise[33][17];};
extern void ClearFade__9CEffect2D(struct Effect*);extern int rand(void);
void ClearFrameBuffEffect__9CEffect2D(struct Effect *s){int i,j;for(i=0;i<4;i++){s->flags[i]=0;s->counters[i]=0;}s->tick=0;s->color.r=128;s->color.g=128;s->color.b=128;s->color.a=128;s->fade.r=255;s->fade.g=255;s->fade.b=255;s->fade.a=0;s->scale=1;ClearFade__9CEffect2D(s);for(i=0;i<33;i++)for(j=0;j<17;j++)s->noise[i][j]=(float)(rand()%8);}
