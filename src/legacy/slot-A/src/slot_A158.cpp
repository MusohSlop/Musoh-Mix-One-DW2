struct Vector{float x,y,z,w;void AddScaled(Vector&p,float s)const {float a=x*s,b=y*s,c=z*s;float px=p.x+a,py=p.y+b,pz=p.z+c;p.x=px;p.y=py;p.z=pz;}};
struct Entry{Vector position,velocity;float radius;int unused;unsigned char life;char pad[7];};
struct Effect{char pad[0x2600];Entry entries[400];};
extern "C" void UpdateSmoke__9CEffect3D(Effect*s){for(int i=0;i<400;i++){Entry*e=&s->entries[i];unsigned char life=e->life;if(life){e->velocity.AddScaled(e->position,0.7f); float radius=e->radius+0.02f;e->life=life-1; e->radius=radius;}}}
