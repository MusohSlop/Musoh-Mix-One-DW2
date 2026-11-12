extern void*Stage_lightp,*Now_lightp;
extern void*sec_read(int,int);
extern void set_light_vector(int,void*);
void load_stage_light(int stage){
 int records[8][4]={{28873,1,0,0},{22195,1,0,0},{39348,1,0,0},{42503,1,0,0},{34980,1,0,0},{25639,1,0,0},{45565,1,0,0},{32119,1,0,0}};
 Now_lightp=Stage_lightp=sec_read(records[stage][0],records[stage][1]);
 set_light_vector(0,Now_lightp);
}
