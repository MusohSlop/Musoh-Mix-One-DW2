typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct Qword {int word[4];} Qword;
typedef struct LocusVertex { float st[4]; int rgba[4]; int xyz[4]; } LocusVertex;
typedef struct LocusPacket {u32 dma[4];u64 tags[10];LocusVertex vertices[34];} LocusPacket;
extern float ApproxCoeffA[4][4];
extern float ApproxCoeffB[4][8];
extern u64 gLocusTex0;
extern float powf(float,float);

void InitLocusData(void *data)
{
    int i,j,k;
    LocusPacket *packet;
    data=(char *)data+0x120;
    for(i=0;i<4;i++) {
        for(j=0;j<4;j++) {
            if(i==0&&j==0) ApproxCoeffA[0][0]=8.0f;
            else {
                ApproxCoeffA[i][j]=0.0f;
                for(k=0;k<8;k++)
                    ApproxCoeffA[i][j]+=powf(((float)k/7.0f),(float)(i+j));
            }
        }
    }
    for(i=0;i<4;i++) {
        float sum=0.0f;
        for(k=0;k<i;k++)
            sum+=ApproxCoeffA[k][i]*ApproxCoeffA[k][i]*ApproxCoeffA[k][k];
        ApproxCoeffA[i][i]-=sum;
        for(j=i+1;j<4;j++) {
            sum=0.0f;
            for(k=0;k<i;k++)
                sum+=ApproxCoeffA[k][j]*ApproxCoeffA[k][k]*ApproxCoeffA[k][i];
            ApproxCoeffA[i][j]=((ApproxCoeffA[k][j]-sum)/ApproxCoeffA[i][i]);
        }
        for(k=0;k<8;k++)
            ApproxCoeffB[i][k]=powf(((float)k/7.0f),(float)i);
    }
    packet=data;
    for(j=0;j<2;j++,packet++) {
        Qword *q=(Qword *)packet->vertices;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* (PC: the three state words' pairs, and in the strip tag's place the strip's PRIM by itself (a triangle strip,
           Gouraud, blended, the second set-up: 0x24c; set_locus_tex_on turns its texture bit on and off), which the
           trail's recorder reads by name (include/dw2_setprim_rec.h, d2s_ref_locus); no VIF quadword, no GIF tag) */
        packet->tags[2]=gLocusTex0;
        packet->tags[3]=7;
        packet->tags[4]=0x48;
        packet->tags[5]=0x43;
        packet->tags[6]=0x51ff9;
        packet->tags[7]=0x48;
        packet->tags[8]=0x24c;
#else
        packet->dma[0]=0x11000000;
        packet->dma[1]=0;
        packet->dma[2]=0;
        packet->dma[3]=0x5000006b;
        packet->tags[0]=0x1000000000000003ULL;
        packet->tags[1]=0xe;
        packet->tags[2]=gLocusTex0;
        packet->tags[3]=7;
        packet->tags[4]=0x48;
        packet->tags[5]=0x43;
        packet->tags[6]=0x51ff9;
        packet->tags[7]=0x48;
        packet->tags[8]=0x3126400000008022ULL;
        packet->tags[9]=0x512;
#endif
        for(i=0;i<17;i++) {
            unsigned alpha=(16-i)*2;
            for(k=0;k<2;k++) {
                float *st=(float *)q;
                int *rgba;
                st[3]=0.0f;
                st[0]=(float)i*0.0625f;
                st[2]=1.0f;
                st[1]=(float)k;
                q++;
                rgba=q->word;
                rgba[3]=alpha;
                rgba[0]=0;
                rgba[1]=0;
                rgba[2]=0;
                if(k==0) rgba[3]=alpha>>2;
                q++;
                q->word[0]=0;
                q->word[1]=0;
                q->word[2]=0;
                q->word[3]=0;
                q++;
            }
        }
    }
}
