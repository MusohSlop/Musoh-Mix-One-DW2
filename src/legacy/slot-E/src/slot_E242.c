void ClampVectorRot(float *rotation) {
 int i;
 for(i=2;i>=0;i--,rotation++) {
  if(*rotation < -3.1415927410125732f)*rotation+=6.2831854820251465f;
  else if(*rotation > 3.1415927410125732f)*rotation-=6.2831854820251465f;
 }
}
