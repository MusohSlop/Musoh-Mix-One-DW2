/* port/include/dw2_native.h: what the game's builders hand the natives (port/src/native_stage.c) under the PC guard,
   in place of the VIF codes they wrote for VU1 (docs/pc_port/NATIVE_PLAN.md, Step 6).

   The C++ scenes of the attract opening (docs/pc_port/native/lanes/native-scenes.md). Every call adds to this
   frame's scene jobs and returns the packet pointer after it: a job is announced in the packet by one DMA tag (cnt,
   no data) whose upper words are the two VIF MARKs naming it; calls that follow each other with nothing else written
   in between join the same job, so a run of batches costs one tag. Data the PS2 copied into the packet is copied
   now; data it referenced (matrices, the models' batches, the vertices a frame computes) is read when the stream
   reaches the MARK, as the DMA read it. The scenes are always drawn so (the PC branches have no packet path). */
#ifndef DW2_NATIVE_H
#define DW2_NATIVE_H
#ifdef __cplusplus
extern "C" {
#endif

enum { DW2_NO_LIGHT_ENGINE = 1, DW2_FIX_ENGINE, DW2_SHADOW_ENGINE, DW2_PARALLEL_ENGINE, DW2_POINT_ENGINE };

/* The stage's drawing program a stage set-up starts (init_env_packet's mode, the briefing map's), named in the word
   of the set-up's last quadword where the PS2 had its MSCAL (and the MSCNT after it): read by port/src/native_stage.c
   (env_mark). Stage_base_code (the briefing map: MSCAL 0x380), Stage_base_code2 (SECOND, mode 1: 0x500), THIRD (mode
   0: 0x700), FIRST (mode 3: 0x448), FOURTH (mode 2: 0x770); 0 none. */
enum { DW2_STAGE_NONE, DW2_STAGE_BASE, DW2_STAGE_SECOND, DW2_STAGE_THIRD, DW2_STAGE_FIRST, DW2_STAGE_FOURTH };

/* A run: what the game's data for the natives holds, under its PC guard, in a quadword where the PS2's held a GIF tag
   the vector unit's program copied into what it drew (the arrows' model, the stage's cells and set-ups): `count`
   drawing-state pairs (value, address) or `count` vertices after it, the vertices' primitive (the PRIM register's
   value) when the run gives one, and its flags: whether the program's output ends with it (DW2_RUN_LAST), and for a
   set of the stage's file whether its vertices are a triangle list rather than a strip (DW2_RUN_LIST: the bit SECOND
   and FIRST test). A vertex is three quadwords: S, T, Q; the colour; the position (x, y in sixteenths of a pixel, the
   depth and fog four bits up, the ADC bit 15 of the fourth word); a coloured vertex two (the colour, the position).
   The program reads `count` from the run's first word as it read the tag's loop count; port/src/native_stage.c
   draws the runs by these names. */
typedef struct dw2_run { unsigned int count, kind, prim, flags; } dw2_run;
enum { DW2_RUN_PAIRS = 1, DW2_RUN_VERTICES, DW2_RUN_VERTICES_PRIM,
       DW2_RUN_QUADS,     /* (`count` quads of the primitive `prim`: a colour, then four corners of two quadwords each, S, T, Q and the
                             position: the particles') */
       DW2_RUN_COLOURED, DW2_RUN_COLOURED_PRIM };    /* (vertices without texture coordinates: the briefing map's) */
enum { DW2_RUN_LAST = 1, DW2_RUN_LIST = 2 };
/* the run as two 64-bit words, for data kept as such (the arrows' model) */
#define DW2_RUN_LO(count, kind) ((unsigned long long)(kind) << 32 | (unsigned long long)(count))
#define DW2_RUN_HI(prim, flags) ((unsigned long long)(flags) << 32 | (unsigned long long)(prim))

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
/* a batch: a model's prim packet (decoded at load) or a cloth's texture packet (the file's, or a flag's strip whose
   stream is named, dw2_stream), laid out at TOP, then run when it ends with the program's continue */
unsigned int *dw2_scene_batch(unsigned int *p, const void *packet, unsigned int qwc);
/* A stream of vectors to the program's input, named: `count` vectors of the form `form` read from where they lie
   when the stream reaches the MARK, to TOP + `at`, then (cont) the program continued. A frame's vertices (an
   envelope's, a cloth's: n positions then n normals, three floats each, to TOP + 2n + 1) are given by
   dw2_scene_stream; a flag's strip (CClothData::CreateFlagData) holds one in its first quadword, where the PS2 had
   the strip's UNPACK, and its data after it (its run, texture coordinates and colours). `cont` is 0 there: the
   word a cloth's vertex count is first looked for in (SClothTex::VertexCount, include/141_ClothObj.h). */
typedef struct dw2_stream { unsigned int form, cont, at, count; } dw2_stream;
enum { DW2_STREAM_V4 = 1, DW2_STREAM_V3, DW2_STREAM_V2, DW2_STREAM_V4_U8, DW2_STREAM_S };   /* (four floats, three,
                                                                    two (x y x y), four unsigned bytes, one in all four) */
unsigned int *dw2_scene_stream(unsigned int *p, const void *data, unsigned int at, unsigned int count, int form,
                               int cont);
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
