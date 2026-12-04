#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a motion keeps its header as the file has it: each frame word (count of them from 0x20) keeps the
   frame's offset from the word itself (include/dw2_fileptr.h, DW2_REL32_IN; CMotionData::Create and Read store
   them so) and reads and converts like the pointer; 0 stays a null pointer */
#include "dw2_fileptr.h"
struct Header{char pad[32];DW2_REL32_IN(void, 0) frames[1];};struct Motion{Header*header;};
#else
struct Header{char pad[32];void*frames[1];};struct Motion{Header*header;};
#endif
extern "C" {extern float g_fPI;extern void *_13CSceneManager$m_pCamera;void Unit__7CMatrix(void*),RotateX__7CMatrixf(void*,float),__aml__7CVectorRC7CMatrix(void*,void*),SetCamera__7CCameraR7CVectorT1f(void*,void*,void*,float),SetFov__7CCameraf(void*,float);}
struct Vector{float x,y,z,w;Vector(float a,float b,float c):x(a),y(b),z(c),w(1.0f){}};
struct Matrix{float values[16];Matrix(){Unit__7CMatrix(this);}};
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(void*s,Motion*motion,int index){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: a frame the camera path does not have. In the European opening the fifth scene's path is one frame
   shorter than its actor's motion, and the scene asks for the frame after the last, a null pointer. On the PS2
   address 0 can be read and the camera is set from whatever lies there for that one frame; on the PC it was a
   fault. The camera stays where it was. */
if(!motion->header->frames[index])return;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
float*data=(float*)((char*)(void*)motion->header->frames[index]+16);Vector position(data[0],data[1],data[2]);Vector target(data[4],data[5],data[6]);Matrix matrix;RotateX__7CMatrixf(&matrix,g_fPI);__aml__7CVectorRC7CMatrix(&position,&matrix);__aml__7CVectorRC7CMatrix(&target,&matrix);SetCamera__7CCameraR7CVectorT1f(_13CSceneManager$m_pCamera,&position,&target,data[7]);SetFov__7CCameraf(_13CSceneManager$m_pCamera,data[8]);}
#else
float*data=(float*)((char*)motion->header->frames[index]+16);Vector position(data[0],data[1],data[2]);Vector target(data[4],data[5],data[6]);Matrix matrix;RotateX__7CMatrixf(&matrix,g_fPI);__aml__7CVectorRC7CMatrix(&position,&matrix);__aml__7CVectorRC7CMatrix(&target,&matrix);SetCamera__7CCameraR7CVectorT1f(_13CSceneManager$m_pCamera,&position,&target,data[7]);SetFov__7CCameraf(_13CSceneManager$m_pCamera,data[8]);}
#endif
