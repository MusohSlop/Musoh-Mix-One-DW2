int g_get_smallmap_dir(float x,float z){int direction=0;
 if(z==0.0f){if(x>0.0f)direction=2;else if(x<0.0f)direction=6;else direction=-1;}
 else if(z>0.0f){x*=800.0f/z;if(x<-1931.370849609375f)direction=6;else if(x<-331.370849609375f)direction=7;else if(x<331.370849609375f)direction=0;else if(x<1931.370849609375f)direction=1;else direction=2;}
 else{x*=800.0f/z;if(x<-1931.370849609375f)direction=2;else if(x<-331.370849609375f)direction=3;else if(x<331.370849609375f)direction=4;else if(x<1931.370849609375f)direction=5;else direction=6;}
 return direction;
}
