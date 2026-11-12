extern struct {char prefix[0x94];float fov;} GameView;
float GetViewFov(void){return GameView.fov*3.1415927410125732f/180.0f;}
