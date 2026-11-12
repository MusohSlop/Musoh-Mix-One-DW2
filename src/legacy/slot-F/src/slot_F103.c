typedef unsigned long long u64;
extern char CrystalCubePkt[2][3][6][432];
extern int CrystalSortTable[3][6],CrystalSortPlate[3],CrystalPlateZ[3];

void CRYSTAL_ZSort(int index){
int depth[6],used[6],i,j,best,bestDepth=0;
char*packet=CrystalCubePkt[0][index][0];
for(i=0;
i<6;
i++){
char*p=packet+*(int*)0x70003ffc*7776+i*432;
depth[i]=(int)(((*(u64*)(p+216)&0x0ffffff0ULL)>>4)+((*(u64*)(p+280)&0x0ffffff0ULL)>>4)+(((*(u64*)(p+312)&0x0ffffff0ULL)>>4)+((*(u64*)(p+248)&0x0ffffff0ULL)>>4)));
used[i]=0;
}
for(i=0;
i<6;
i++){
best=6;
for(j=0;
j<6;
j++){
if(!used[j]){
if(best==6){
best=j;
bestDepth=depth[j];
}
else if(depth[j]<bestDepth){
bestDepth=depth[j];
best=j;
}
}
}
CrystalSortTable[index][i]=best;
used[best]=1;
}
{
int z=CrystalPlateZ[index]*4;
CrystalSortPlate[index]=5;
for(i=0;
i<6;
i++){
if(z<depth[CrystalSortTable[index][i]]){
CrystalSortPlate[index]=i;
break;
}
}
}
}

