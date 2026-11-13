#include "020_stage.h"
extern void AngMovOfView(float);
extern void MoveOfView(float);
extern void SetView(void);

void debug_view(void)
{
    float speed = 50.25f;

    if (pad_data & 0x2000000)
        speed = 10.0f;
    if (pad_data & 0x8000000)
        AngMovOfView(speed);
    else
        MoveOfView(speed);
    SetView();
}
