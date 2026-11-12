extern unsigned int gGameMode;
extern int gOriginalWeaponID[28];
void GetOriginalWeaponID(int id,int *left,int *right) {
    int weapon;
    if((gGameMode&4) && id==27) { *left=31;*right=31;return; }
    if(id<28) weapon=gOriginalWeaponID[id];
    else weapon=16;
    switch(id) {
    case 3:case 5:*left=31;*right=weapon;break;
    case 7:case 8:case 9:case 13:*left=weapon;*right=weapon;break;
    default:*left=weapon;*right=31;break;
    }
}
