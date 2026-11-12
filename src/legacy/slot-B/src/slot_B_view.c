typedef struct GameViewState {
    unsigned char reserved_00[0x28];
    float z_angle;
    unsigned char reserved_2c[0x68];
    float vertical_angle;
    unsigned char reserved_98[0x10];
    int emergency;
    unsigned char reserved_ac[0x14];
} GameViewState;
extern GameViewState GameView;
void SetCameraVsAng(float angle) { GameView.vertical_angle = angle; }
void SetCameraZAng(float angle) { GameView.z_angle = angle; }
int CheckOfViewEmergency(void) { return GameView.emergency == 0; }
