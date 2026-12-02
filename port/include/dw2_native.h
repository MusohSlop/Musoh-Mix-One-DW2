/* port/include/dw2_native.h: what the game's builders hand the natives (port/src/native_stage.c) under the PC guard,
   in place of the VIF codes they wrote for VU1 (docs/pc_port/NATIVE_PLAN.md, Step 6).

   The C++ scenes of the attract opening (docs/pc_port/native/lanes/native-scenes.md). Every call adds to this
   frame's scene jobs and returns the packet pointer after it: a job is announced in the packet by one DMA tag (cnt,
   no data) whose upper words are the two VIF MARKs naming it; calls that follow each other with nothing else written
   in between join the same job, so a run of batches costs one tag. Data the PS2 copied into the packet is copied
   now; data it referenced (matrices, the models' batches, the vertices a frame computes) is read when the stream
   reaches the MARK, as the DMA read it. Call them only when dw2_scene_on() says the scenes are drawn natively;
   otherwise the builders write the PS2's words (the packet path). */
#ifndef DW2_NATIVE_H
#define DW2_NATIVE_H
#ifdef __cplusplus
extern "C" {
#endif

enum { DW2_NO_LIGHT_ENGINE = 1, DW2_FIX_ENGINE, DW2_SHADOW_ENGINE, DW2_PARALLEL_ENGINE, DW2_POINT_ENGINE };

/* 1 if the C++ scenes are drawn natively (DW2_NATIVE with models) */
int dw2_scene_on(void);
/* CModelData::Create: its prim_count batches (CModelData::SPrimData, 16 bytes each: packet, qwc, ...), decoded once */
void dw2_scene_load(const void *prims, int count);

/* CSceneManager::RenderSceneSetup: a new frame; the camera and light block (15 quadwords at data: the camera's
   world-to-clip and clip-to-screen matrices, the lights' 12 words and colours' 16), what the program reads at
   qw 0-14. Returns where the frame's packet goes on (the setup's own tag at `p`). */
unsigned int *dw2_scene_setup(unsigned int *p, const void *data);
/* the scene's program: one of the engines above (its double buffer starts again), and with start its MSCAL 0 */
unsigned int *dw2_scene_engine(unsigned int *p, int engine, int start);
/* the program at `addr` (a byte address: 0 the engine, 0x2000 the particles' program) started (MSCAL) */
unsigned int *dw2_scene_start(unsigned int *p, unsigned int addr);
/* the stage's depth range at qw 19 (.z near, .w far: FixEngine's fog), copied */
unsigned int *dw2_scene_depth(unsigned int *p, float fnear, float ffar);
/* one word in every lane of qw `at` (qw 19 a model's fog, qw 15 the shadows' alpha) */
unsigned int *dw2_scene_word(unsigned int *p, unsigned int at, unsigned int value);
/* n quadwords to qw `at`; copy: now (the PS2 copied them into the packet), else read at the MARK */
unsigned int *dw2_scene_block(unsigned int *p, unsigned int at, const void *data, unsigned int n, int copy);
/* an object's matrix at qw 15-18 and its MSCAL 0 (SR's models, CS::AddChunkFixObj) */
unsigned int *dw2_scene_object(unsigned int *p, const void *matrix);
/* a batch's own state in the double buffer: its vertex mode at TOP + 273 (1 skinned), n quadwords of matrices at
   TOP + at (274: the node's, or local and related; 282: the world's) */
unsigned int *dw2_scene_mode(unsigned int *p, unsigned int mode);
unsigned int *dw2_scene_matrix(unsigned int *p, unsigned int at, const void *data, unsigned int n, int copy);
/* a batch: a model's prim packet (decoded at load) or a frame's vertices (an envelope's or a cloth's), laid out at
   TOP, then run when it ends with the program's continue */
unsigned int *dw2_scene_batch(unsigned int *p, const void *packet, unsigned int qwc);
/* room for n quadwords in this frame's copies (0 if the frame is full), to build a batch in for dw2_scene_image */
void *dw2_scene_room(unsigned int n);
/* a batch built by the frame: its quadwords (gif tag, texture coordinates, colours, positions, normals) as the
   program reads them at TOP, copied, then the program continued */
unsigned int *dw2_scene_image(unsigned int *p, const void *image, unsigned int n);
/* g_MakeParticlePacketCNT: a particle's matrix and colour at TOP, then the program continued */
unsigned int *dw2_scene_particle(unsigned int *p, const void *matrix, const unsigned char *color);

#ifdef __cplusplus
}
#endif
#endif
