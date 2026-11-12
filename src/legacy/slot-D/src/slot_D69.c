typedef float Vec69[4] __attribute__((aligned(16)));
extern float gZeroVector[4];
extern void SetCameraPos(float*),SetCameraInt(float*),SetView(void),set_light_vector(int,float*),set_light_color(int,float*),SetAmbient(float*),SetLight(void),SetFogOff(void);
void OCameraInit(void){Vec69 camera={0,0,-500,1};Vec69 interest={0};interest[3]=1;SetCameraPos(camera);SetCameraInt(interest);SetView();{Vec69 light={0,0,1,1};Vec69 color={256,256,256,0};Vec69 ambient={0};ambient[3]=1;set_light_vector(0,light);set_light_color(0,color);set_light_vector(1,gZeroVector);set_light_color(1,gZeroVector);set_light_vector(2,gZeroVector);set_light_color(2,gZeroVector);SetAmbient(ambient);SetLight();SetFogOff();}}
