#include "003_system.h"
void SetDisplaySizeH(int height)
{
int i; Config *config; height = height / 2 * 2; config = gpDBuffPtr; for (i = 0; i < 2; i++) { config[i].dh = height * 2 - 1; config[i].dy = 266 - height; config[i].dby = (216 - height) / 2; }
}
