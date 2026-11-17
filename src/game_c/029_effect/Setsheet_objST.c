struct SheetObject {
 unsigned char reserved0[0x1c0];
 float st[8];
 unsigned char reserved1[0x24];
 unsigned short index;
 unsigned char reserved2[8];
 unsigned short width,height;
};
void Setsheet_objST(struct SheetObject *object) {
 unsigned int columns=256/object->width;
 unsigned int rows=256/object->height;
 unsigned short index=object->index;
 unsigned int row=(unsigned short)(index/columns);
 unsigned int column=(unsigned short)(index%columns);
 float ds,dt;
 if(row>rows-1)row=rows-1;
 ds=1.0f/columns;dt=1.0f/rows;
 object->st[0]=ds*column+0.001953125f;
 object->st[1]=dt*row+0.001953125f;
 object->st[2]=ds*column+0.001953125f;
 object->st[3]=dt*(row+1)-0.001953125f;
 object->st[4]=ds*(column+1)-0.001953125f;
 object->st[5]=dt*row+0.001953125f;
 object->st[6]=ds*(column+1)-0.001953125f;
 object->st[7]=dt*(row+1)-0.001953125f;
}
