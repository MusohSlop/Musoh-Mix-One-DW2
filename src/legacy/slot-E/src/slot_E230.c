typedef struct {float position[4];void *objects[2];int lifetime;} FireCommand;
extern void g_SetEffectFirePillar(FireCommand*);
void g_SetEffecrFirePillerAll(void) {
 FireCommand command;float *position=command.position;
 position[1]=-6950.0f;position[3]=1.0f;
 position[0]=71000.0f;position[2]=71000.0f;g_SetEffectFirePillar(&command);
 position[0]=71000.0f;position[2]=71500.0f;g_SetEffectFirePillar(&command);
 position[0]=71000.0f;position[2]=72000.0f;g_SetEffectFirePillar(&command);
 position[0]=71000.0f;position[2]=72500.0f;g_SetEffectFirePillar(&command);
 position[0]=71000.0f;position[2]=73000.0f;g_SetEffectFirePillar(&command);
 position[0]=71500.0f;position[2]=71000.0f;g_SetEffectFirePillar(&command);
 position[0]=72000.0f;position[2]=71000.0f;g_SetEffectFirePillar(&command);
 position[0]=72500.0f;position[2]=71000.0f;g_SetEffectFirePillar(&command);
 position[0]=73000.0f;position[2]=71000.0f;g_SetEffectFirePillar(&command);
 position[0]=73250.0f;position[2]=72250.0f;g_SetEffectFirePillar(&command);
 position[0]=73750.0f;position[2]=72250.0f;g_SetEffectFirePillar(&command);
 position[0]=73750.0f;position[2]=72750.0f;g_SetEffectFirePillar(&command);
 position[0]=73750.0f;position[2]=73250.0f;g_SetEffectFirePillar(&command);
 position[0]=73750.0f;position[2]=73750.0f;g_SetEffectFirePillar(&command);
 position[0]=73250.0f;position[2]=73750.0f;g_SetEffectFirePillar(&command);
 position[0]=72750.0f;position[2]=73750.0f;g_SetEffectFirePillar(&command);
 position[0]=72250.0f;position[2]=73750.0f;g_SetEffectFirePillar(&command);
 position[0]=72250.0f;position[2]=73250.0f;g_SetEffectFirePillar(&command);
}
