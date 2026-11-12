extern "C" int rand();
struct Opening339{int v0;int v1;int v2;int v3;int v4;int v5;int v6;int v7;int v8;int v9;int v10;int v11;int v12;int v13;int v14;int v15;int v16;int v17;int v18;int v19;int v20;int v21;int v22;int v23;int v24;int a[7];int v32;int v33;int b[3];int v37;int v38;int v39;int c[3];int v43;int v44;int v45;int d[3];int v49;int v50;int v51;int v52;int v53;};
extern "C" void MakeRandomStageInfo__FP13_SOpeningInfo(Opening339*);
extern "C" void MakeRandomOpeningInfo(Opening339*s){
 s->v52=0;s->v53=1;MakeRandomStageInfo__FP13_SOpeningInfo(s);
 s->v0=rand()%28;s->v2=rand()%4;s->v3=(rand()%3)==0;
 s->v4=rand()%28;s->v7=rand()%4;s->v8=(rand()%3)==0;
 do{s->v5=rand()%28;}while(s->v5==s->v4);
 s->v9=rand()%28;s->v11=0;s->v12=0;
 s->v14=rand()%28;do{s->v13=rand()%28;}while(s->v13==s->v14);
 s->v16=rand()%4;s->v17=(rand()%3)==0;
 s->v18=rand()%28;s->v20=rand()%4;s->v21=(rand()%3)==0;s->v22=rand()%28;
 for(int i=0;i<7;i++){bool duplicate;do{duplicate=false;s->a[i]=rand()%28;for(int j=0;j<i;j++)if(s->a[i]==s->a[j])duplicate=true;}while(duplicate);}for(int i=0;i<3;i++){bool duplicate;do{duplicate=false;s->b[i]=rand()%28;for(int j=0;j<i;j++)if(s->b[i]==s->b[j])duplicate=true;}while(duplicate);}
 s->v38=rand()%4;s->v39=(rand()%3)==0;
 switch(rand()%7){case 0:s->c[0]=24;break;case 1:s->c[0]=6;break;case 2:s->c[0]=27;break;case 3:s->c[0]=18;break;case 4:s->c[0]=22;break;case 5:s->c[0]=23;break;case 6:s->c[0]=2;break;}
 for(int i=1;i<3;i++){bool duplicate;do{duplicate=false;s->c[i]=rand()%28;for(int j=0;j<i;j++)if(s->c[i]==s->c[j])duplicate=true;}while(duplicate);}for(int i=0;i<3;i++){bool duplicate;do{duplicate=false;s->d[i]=rand()%28;for(int j=0;j<i;j++)if(s->d[i]==s->d[j])duplicate=true;}while(duplicate);}
 s->v50=rand()%4;s->v51=(rand()%3)==0;
}
