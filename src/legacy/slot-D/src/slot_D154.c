float g_linePos(float start, float end, float rate) {
 if(rate>1.0f)rate=1.0f;
 if(rate<0.0f)rate=0.0f;
 return start+(end-start)*rate;
}
