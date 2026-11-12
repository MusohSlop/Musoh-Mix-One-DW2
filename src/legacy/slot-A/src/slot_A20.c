extern void UpdateSpark__9CEffect3D(void *);
extern void UpdateSmokeObj__9CEffect3D(void *);
extern void UpdateSmoke__9CEffect3D(void *);
extern void UpdateDust__9CEffect3D(void *);
extern void UpdatePlane__9CEffect3D(void *);
extern void UpdateIndelible__9CEffect3D(void *);
void Update__9CEffect3D(void *self){UpdateSpark__9CEffect3D(self);UpdateSmokeObj__9CEffect3D(self);UpdateSmoke__9CEffect3D(self);UpdateDust__9CEffect3D(self);UpdatePlane__9CEffect3D(self);UpdateIndelible__9CEffect3D(self);}
extern void TITLE_CheckUrawazaPad(void),TITLE_BgDraw(void),TITLE_CrystalDraw(void),TITLE_StartDraw(void),TITLE_LoadDraw(void),TITLE_FadeDraw(void),wait_vsync(void);
extern void kSndWrapFlush(int);
void TITLE_VSync(void){TITLE_CheckUrawazaPad();TITLE_BgDraw();TITLE_CrystalDraw();TITLE_StartDraw();TITLE_LoadDraw();TITLE_FadeDraw();kSndWrapFlush(0);wait_vsync();}
extern void *g_planeData[];
extern void __builtin_vec_delete(void *);
void ClearStage__2SRv(void){if(g_planeData[0])__builtin_vec_delete(g_planeData[0]);g_planeData[0]=0;}
