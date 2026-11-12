struct FaceMotion { float current; float target; int reserved; float elapsed; int pad[2]; void *schedule; int tail; };
void SetMotionFace(struct FaceMotion *motion, int index, int target, int initial) {
 motion += index;
 motion->target=(float)target;
 motion->current=(float)-initial;
 motion->elapsed=0.0f;
}
