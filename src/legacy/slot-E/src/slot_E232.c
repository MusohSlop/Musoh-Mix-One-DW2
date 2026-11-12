extern void _AddEffectSyokuFireSmoke(float*);
void g_SetEffectSyokuFire(void) {
 float position[4];
 position[1]=-2800.0f;position[3]=1.0f;
 position[0]=27500.0f;position[2]=19000.0f;_AddEffectSyokuFireSmoke(position);
 position[0]=28000.0f;position[2]=19100.0f;_AddEffectSyokuFireSmoke(position);
 position[0]=28000.0f;position[2]=20500.0f;_AddEffectSyokuFireSmoke(position);
 position[0]=28500.0f;position[2]=21000.0f;_AddEffectSyokuFireSmoke(position);
 position[0]=27500.0f;position[2]=21500.0f;_AddEffectSyokuFireSmoke(position);
 position[0]=26000.0f;position[2]=21500.0f;_AddEffectSyokuFireSmoke(position);
}
