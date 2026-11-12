extern void change_army_morale(int,int,int);
void change_total_morale(int side,int amount){int i;for(i=0;i<12;i++)change_army_morale(side,i,amount);}
