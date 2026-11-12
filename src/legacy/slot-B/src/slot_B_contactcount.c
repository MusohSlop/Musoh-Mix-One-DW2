struct Unit {char prefix[0x278];int contacts;};
int get_contact_army_cnt(struct Unit*u){int bits=u->contacts;int total=0;int i;for(i=0;i<12;i++)total+=(bits>>i)&1;return total;}
