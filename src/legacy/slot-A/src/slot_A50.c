struct Effect {char p[116];int tick;char p1[7];unsigned char alpha;int p2;int count,kind;};
void Update__9CEffect2D(struct Effect *s){if(s->alpha)s->alpha-=4;if(s->count>0){switch(s->kind){case 0:case 2:s->count-=1;break;case 1:case 3:s->count-=2;break;case 4:s->count-=5;break;}}s->tick++;}
