typedef struct {int sector,count,extra[2];} FaceMotion;
extern FaceMotion face_mot_sec[39];
extern void *sec_read(int,int);
extern int SetSectorReadList(int,int,void *);
void *ReadFaceMotion(int face){return sec_read(face_mot_sec[face].sector,face_mot_sec[face].count);}
int ReadFaceMotionNB(int face,void *destination){return SetSectorReadList(face_mot_sec[face].sector,face_mot_sec[face].count,destination);}
